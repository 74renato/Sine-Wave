#pragma once
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>
#include <cstdint>
#include <jansson.h>
#include <xmmintrin.h>

#define PORT_MAX_CHANNELS 16

namespace rack { struct simd_float_4; }

namespace rack {
    namespace math {
        inline float clamp(float x, float a, float b) {
            return std::max(a, std::min(x, b));
        }
    }
    using namespace math;

    namespace engine {
        struct Module;

        struct Param {
            float value = 0.0f;
            float getValue() const { return value; }
            void setValue(float v) { value = v; }
        };

        struct ParamQuantity {
            Module* module = nullptr;
            int paramId = -1;
            Param* param = nullptr;
            std::string name;
            std::string unit;
            float minValue = 0.0f;
            float maxValue = 1.0f;
            float defaultValue = 0.0f;
            float displayBase = 0.0f;
            float displayMultiplier = 1.0f;
            float displayOffset = 0.0f;
            bool snapEnabled = false;
            bool randomizeEnabled = true;

            float getValue() const { return param ? param->getValue() : defaultValue; }
            void setValue(float v) { if (param) param->setValue(v); }
            virtual ~ParamQuantity() = default;
            virtual float getDisplayValue() { return getValue() * displayMultiplier + displayOffset; }
            virtual void setDisplayValue(float v) {
                if (param && displayMultiplier != 0.0f)
                    setValue((v - displayOffset) / displayMultiplier);
            }
            virtual bool isLinear() { return true; }
            virtual std::string getDisplayValueString() { return name; }
            virtual void setDisplayValueString(std::string) {}
            virtual std::string getLabel() { return name; }
            virtual void setLabel(const std::string& l) { name = l; }
        };

        struct Input {
            float voltages[PORT_MAX_CHANNELS] = {0.0f};
            int channels = 0;
            float getVoltage(int channel = 0) const { return voltages[channel]; }
            float getPolyVoltage(int channel = 0) const { return channels > 1 ? voltages[channel] : voltages[0]; }
            float getNormalVoltage(float normalVoltage, int channel = 0) const { return isConnected() ? getVoltage(channel) : normalVoltage; }
            float getNormalPolyVoltage(float normalVoltage, int channel = 0) const { return isConnected() ? getPolyVoltage(channel) : normalVoltage; }
            int getChannels() const { return channels; }
            bool isConnected() const { return channels > 0; }
            float* getVoltages(int channel = 0) { return voltages + channel; }
            const float* getVoltages(int channel = 0) const { return voltages + channel; }
            void setVoltage(float v, int channel = 0) { voltages[channel] = v; if (channels == 0) channels = 1; }
            void setChannels(int c) { channels = c; }
        };

        struct Output {
            float voltages[PORT_MAX_CHANNELS] = {0.0f};
            int channels = 1;
            bool connected = true;
            void setVoltage(float v, int channel = 0) { voltages[channel] = v; }
            float getVoltage(int channel = 0) const { return voltages[channel]; }
            void setChannels(int c) { channels = c; }
            int getChannels() const { return channels; }
            bool isConnected() const { return connected; }
            float* getVoltages(int channel = 0) { return voltages + channel; }
            const float* getVoltages(int channel = 0) const { return voltages + channel; }
            void setVoltageSimd(const simd_float_4&, int = 0);
        };

        struct Light {
            float value = 0.0f;
            void setBrightness(float b) { value = b; }
        };

        struct Module {
            struct ProcessArgs {
                float sampleRate = 44100.0f;
                float sampleTime = 1.0f / 44100.0f;
                int64_t frame = 0;
            };

            std::vector<Param> params;
            std::vector<ParamQuantity*> paramQuantities;
            std::vector<Input> inputs;
            std::vector<Output> outputs;
            std::vector<Light> lights;

            void config(int numParams, int numInputs, int numOutputs, int numLights = 0) {
                params.resize(numParams);
                paramQuantities.resize(numParams, nullptr);
                inputs.resize(numInputs);
                outputs.resize(numOutputs);
                lights.resize(numLights);
                for (int i = 0; i < numParams; ++i) {
                    paramQuantities[i] = new ParamQuantity();
                }
            }

            template <typename TParamQuantity = ParamQuantity>
            TParamQuantity* configParam(int paramId, float minValue, float maxValue, float defaultValue, std::string name = "", std::string unit = "", float displayBase = 0.f, float displayMultiplier = 1.f, float displayOffset = 0.f) {
                if (paramId >= 0 && paramId < (int)params.size()) {
                    params[paramId].setValue(defaultValue);
                    delete paramQuantities[paramId];
                    auto* pq = new TParamQuantity();
                    pq->minValue = minValue;
                    pq->maxValue = maxValue;
                    pq->defaultValue = defaultValue;
                    pq->name = name;
                    pq->unit = unit;
                    pq->displayBase = displayBase;
                    pq->displayMultiplier = displayMultiplier;
                    pq->displayOffset = displayOffset;
                    pq->module = this;
                    pq->paramId = paramId;
                    pq->param = &params[paramId];
                    paramQuantities[paramId] = pq;
                    return pq;
                }
                return nullptr;
            }

            void configSwitch(int paramId, float minValue, float maxValue, float defaultValue, std::string name = "", std::vector<std::string> labels = {}) {
                configParam(paramId, minValue, maxValue, defaultValue, name);
            }

            void configButton(int paramId, std::string name = "") {
                configParam(paramId, 0.0f, 1.0f, 0.0f, name);
            }
            void configInput(int, std::string = "") {}
            void configOutput(int, std::string = "") {}
            void configLight(int, std::string = "") {}

            virtual void process(const ProcessArgs&) {}
            virtual void onSampleRateChange() {}
            virtual void onReset() {}
            virtual json_t* saveToJson(json_t* root) { return root; }
            virtual void loadFromJson(json_t*) {}
            virtual json_t* dataToJson() { return saveToJson(json_object()); }
            virtual void dataFromJson(json_t* root) { loadFromJson(root); }
            virtual void onAdd() {}
            virtual void onRemove() {}
            virtual void onBypass() {}
            virtual ~Module() {
                for (auto* pq : paramQuantities) delete pq;
            }
        };
    }

    struct simd_float_4 {
        float values[4]{};
        simd_float_4() = default;
        simd_float_4(float value) {
            for (float& element : values)
                element = value;
        }
        explicit simd_float_4(const float* source) { std::copy_n(source, 4, values); }
        static simd_float_4 load(const float* source) { return simd_float_4(source); }
        void store(float* destination) const { std::copy_n(values, 4, destination); }
        float& operator[](int index) { return values[index]; }
        float operator[](int index) const { return values[index]; }
        simd_float_4& operator+=(const simd_float_4& other) {
            for (int i = 0; i < 4; ++i) values[i] += other.values[i];
            return *this;
        }
        simd_float_4& operator*=(const simd_float_4& other) {
            for (int i = 0; i < 4; ++i) values[i] *= other.values[i];
            return *this;
        }
        simd_float_4& operator*=(__m128 other) {
            _mm_storeu_ps(values, _mm_mul_ps(_mm_loadu_ps(values), other));
            return *this;
        }
    };

    inline simd_float_4 operator+(simd_float_4 lhs, const simd_float_4& rhs) { return lhs += rhs; }
    inline simd_float_4 operator*(simd_float_4 lhs, const simd_float_4& rhs) { return lhs *= rhs; }
    inline simd_float_4 operator*(simd_float_4 lhs, __m128 rhs) { return lhs *= rhs; }
    inline simd_float_4 operator*(__m128 lhs, simd_float_4 rhs) {
        _mm_storeu_ps(rhs.values, _mm_mul_ps(lhs, _mm_loadu_ps(rhs.values)));
        return rhs;
    }
    inline simd_float_4 operator*(simd_float_4 lhs, float rhs) {
        return lhs *= simd_float_4(rhs);
    }
    inline simd_float_4 operator*(float lhs, simd_float_4 rhs) {
        return rhs *= simd_float_4(lhs);
    }

    namespace simd {
        using float_4 = simd_float_4;
    }

    using Module = engine::Module;
    using ParamQuantity = engine::ParamQuantity;
    using SwitchQuantity = engine::ParamQuantity;
    struct Plugin {};

    namespace engine {
        inline void Output::setVoltageSimd(const simd_float_4& voltage, int firstChannel) {
            for (int i = 0; i < 4 && firstChannel + i < PORT_MAX_CHANNELS; ++i)
                setVoltage(voltage[i], firstChannel + i);
        }
    }
}

using namespace rack::engine;

struct VcvEngineContext {
    static float currentSampleRate;
    static void setSampleRate(float sr) { currentSampleRate = sr; }
    static float getSampleRate() { return currentSampleRate; }
};

struct AppContext {
    struct Engine {
        float getSampleRate() const { return VcvEngineContext::getSampleRate(); }
    };
    Engine engineInstance;
    Engine* engine = &engineInstance;
};

inline AppContext* APP = new AppContext();
