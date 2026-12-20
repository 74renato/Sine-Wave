#pragma once
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>

#define PORT_MAX_CHANNELS 16

typedef struct json_t json_t;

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

            float getValue() const { return param ? param->getValue() : defaultValue; }
            void setValue(float v) { if (param) param->setValue(v); }
            virtual ~ParamQuantity() = default;
            virtual float getDisplayValue() { return defaultValue; }
            virtual void setDisplayValue(float v) { defaultValue = v; }
            virtual bool isLinear() { return false; }
            virtual std::string getDisplayValueString() { return name; }
            virtual void setDisplayValueString(const std::string&) {}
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
            virtual void onAdd() {}
            virtual void onRemove() {}
            virtual ~Module() {
                for (auto* pq : paramQuantities) delete pq;
            }
        };
    }
}

using namespace rack::engine;

struct VcvEngineContext {
    static float currentSampleRate;
    static void setSampleRate(float sr) { currentSampleRate = sr; }
    static float getSampleRate() { return currentSampleRate; }
};
