#pragma once

#include "SurgeXT.h"
#include "rack.hpp"
#include "globals.h"

#include <sst/filters/FilterCoefficientMaker.h>
#include <sst/filters/TuningProvider.h>
#include <sst/filters.h>
#include <sst/utilities/SincTable.h>
#include <sst/plugininfra/cpufeatures.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <mutex>
#include <string>
#include <sstream>
#include <vector>

namespace fmt {
template <typename First, typename Second>
std::string format(const std::string&, const First& first, const Second& second) {
    std::ostringstream result;
    result << first << ' ' << second;
    return result.str();
}
}

class SurgeStorage : public sst::filters::detail::BasicTuningProvider {
public:
    float rand_01() { return static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX); }
    float rand_pm1() { return rand_01() * 2.0f - 1.0f; }
};

namespace sst::surgext_rack::modules {

struct DecibelParamQuantity : rack::engine::ParamQuantity {
    static float ampToLinear(float value) {
        const auto nonnegative = std::max(0.0f, value);
        return nonnegative * nonnegative * nonnegative;
    }

    static __m128 ampToLinearSSE(__m128 value) {
        const auto nonnegative = _mm_max_ps(value, _mm_setzero_ps());
        return _mm_mul_ps(nonnegative, _mm_mul_ps(nonnegative, nonnegative));
    }

    static float linearToAmp(float value) {
        return std::pow(std::max(value, 0.0f), 1.0f / 3.0f);
    }
};

template <typename M>
struct DecibelModulatorParamQuantity : rack::ParamQuantity {
    std::string getLabel() override {
        const auto baseParameter = M::paramModulatedBy(paramId);
        if (baseParameter < 0)
            return ParamQuantity::getLabel();
        return ParamQuantity::getLabel() + " to " +
               module->paramQuantities[baseParameter]->getLabel();
    }
};

template <int centerOffset>
struct VOctParamQuantity : rack::engine::ParamQuantity {
    void setDisplayValueString(std::string text) override {
        const auto frequency = std::atof(text.c_str());
        if (frequency > 0.0) {
            const auto midiNote = 12.0 * std::log2(frequency / 440.0) + 69.0;
            setValue(static_cast<float>((midiNote - centerOffset) / 12.0));
        }
    }
};

template <typename M, uint32_t parameterCount, uint32_t firstParameter,
          uint32_t inputCount, uint32_t firstInput>
struct ModulationAssistant {
    float f alignas(16)[parameterCount], fInv alignas(16)[parameterCount];
    float mu alignas(16)[parameterCount][inputCount];
    float values alignas(16)[parameterCount][MAX_POLY];
    float basevalues alignas(16)[parameterCount];
    float modvalues alignas(16)[parameterCount][MAX_POLY];
    __m128 valuesSSE alignas(16)[parameterCount][MAX_POLY >> 2];
    __m128 muSSE alignas(16)[parameterCount][inputCount];
    float animValues alignas(16)[parameterCount];
    bool connected[inputCount];
    bool connectedParameter[parameterCount];
    bool broadcast[inputCount];
    int chans{1};
    bool anyConnected{false};

    void initialize(M* module) {
        for (auto parameter = 0U; parameter < parameterCount; ++parameter) {
            const auto quantity = module->paramQuantities[parameter + firstParameter];
            f[parameter] = quantity->maxValue - quantity->minValue;
            fInv[parameter] = 1.0f / f[parameter];
        }
        setupMatrix(module);
    }

    void setupMatrix(M* module) {
        chans = std::max(1, module->polyChannelCount());
        anyConnected = false;
        for (auto input = 0U; input < inputCount; ++input) {
            connected[input] = module->inputs[input + firstInput].isConnected();
            anyConnected = anyConnected || connected[input];
            broadcast[input] = connected[input] &&
                               module->inputs[input + firstInput].getChannels() == 1 && chans != 1;
        }

        for (auto parameter = 0U; parameter < parameterCount; ++parameter) {
            auto sum = 0.0f;
            for (auto input = 0U; input < inputCount; ++input) {
                const auto index = M::modulatorIndexFor(parameter + firstParameter, input);
                mu[parameter][input] = module->params[index].getValue() * f[parameter];
                sum += std::abs(mu[parameter][input]);
                muSSE[parameter][input] = _mm_set1_ps(mu[parameter][input]);
            }
            connectedParameter[parameter] = sum > 1e-6f && anyConnected;
        }
    }

    void updateValues(M* module) {
        if (chans == 1) {
            float inputValues[inputCount];
            for (auto input = 0U; input < inputCount; ++input) {
                inputValues[input] = connected[input] *
                    module->inputs[input + firstInput].getVoltage(0) * RACK_TO_SURGE_CV_MUL;
            }

            for (auto parameter = 0U; parameter < parameterCount; ++parameter) {
                auto modulation = 0.0f;
                if (connectedParameter[parameter]) {
                    for (auto input = 0U; input < inputCount; ++input)
                        modulation += mu[parameter][input] * inputValues[input];
                }
                modvalues[parameter][0] = modulation;
                basevalues[parameter] = module->params[parameter + firstParameter].getValue();
                values[parameter][0] = modulation + basevalues[parameter];
                valuesSSE[parameter][0] = _mm_set1_ps(values[parameter][0]);
                animValues[parameter] = fInv[parameter] * modulation;
            }
            return;
        }

        const auto rackToSurge = _mm_set1_ps(RACK_TO_SURGE_CV_MUL);
        const auto polyBlocks = (chans - 1) / 4 + 1;
        __m128 inputValues[inputCount][MAX_POLY >> 2];
        for (auto input = 0U; input < inputCount; ++input) {
            if (!connected[input]) {
                for (int block = 0; block < polyBlocks; ++block)
                    inputValues[input][block] = _mm_setzero_ps();
            } else if (broadcast[input]) {
                const auto value = module->inputs[input + firstInput].getVoltage(0) *
                                   RACK_TO_SURGE_CV_MUL;
                for (int block = 0; block < polyBlocks; ++block)
                    inputValues[input][block] = _mm_set1_ps(value);
            } else {
                for (int block = 0; block < polyBlocks; ++block) {
                    inputValues[input][block] = _mm_mul_ps(
                        _mm_loadu_ps(module->inputs[input + firstInput].getVoltages(block * 4)),
                        rackToSurge);
                }
            }
        }

        for (auto parameter = 0U; parameter < parameterCount; ++parameter) {
            if (!connectedParameter[parameter]) {
                basevalues[parameter] = module->params[parameter + firstParameter].getValue();
                const auto base = _mm_set1_ps(basevalues[parameter]);
                for (int block = 0; block < polyBlocks; ++block) {
                    _mm_store_ps(&modvalues[parameter][block * 4], _mm_setzero_ps());
                    valuesSSE[parameter][block] = base;
                    _mm_store_ps(&values[parameter][block * 4], base);
                }
            } else {
                __m128 modulation[MAX_POLY >> 2];
                std::memset(modulation, 0, polyBlocks * sizeof(__m128));
                for (auto input = 0U; input < inputCount; ++input) {
                    if (!connected[input])
                        continue;
                    for (int block = 0; block < polyBlocks; ++block) {
                        modulation[block] = _mm_add_ps(
                            modulation[block],
                            _mm_mul_ps(muSSE[parameter][input], inputValues[input][block]));
                    }
                }

                basevalues[parameter] = module->params[parameter + firstParameter].getValue();
                const auto base = _mm_set1_ps(basevalues[parameter]);
                for (int block = 0; block < polyBlocks; ++block) {
                    _mm_store_ps(&modvalues[parameter][block * 4], modulation[block]);
                    valuesSSE[parameter][block] = _mm_add_ps(base, modulation[block]);
                    _mm_store_ps(&values[parameter][block * 4], valuesSSE[parameter][block]);
                }
            }
            animValues[parameter] = fInv[parameter] * modvalues[parameter][0];
        }
    }
};

struct XTModule : rack::Module {
    inline static std::mutex xtSurgeCreateMutex;
    std::unique_ptr<SurgeStorage> storage;

    virtual std::string getName() = 0;
    virtual bool isBipolar(int) { return false; }
    virtual float modulationDisplayValue(int) { return 0.0f; }
    virtual void moduleSpecificSampleRateChange() {}
    virtual json_t* makeModuleSpecificJson() { return nullptr; }
    virtual void readModuleSpecificJson(json_t*) {}

    void setupSurgeCommon(int, bool, bool) {
        storage = std::make_unique<SurgeStorage>();
        onSampleRateChange();
    }

    void onSampleRateChange() override {
        if (storage)
            moduleSpecificSampleRateChange();
    }

    json_t* dataToJson() override {
        auto* root = json_object();
        if (auto* specific = makeModuleSpecificJson())
            json_object_set_new(root, "modulespecific", specific);
        return root;
    }

    void dataFromJson(json_t* root) override {
        if (auto* specific = json_object_get(root, "modulespecific"))
            readModuleSpecificJson(specific);
    }

    template <typename T = rack::ParamQuantity, typename... Args>
    T* configParamNoRand(Args&&... args) {
        auto* quantity = configParam<T>(std::forward<Args>(args)...);
        if (quantity)
            quantity->randomizeEnabled = false;
        return quantity;
    }

    void configBypass(int, int) {}
};

} // namespace sst::surgext_rack::modules
