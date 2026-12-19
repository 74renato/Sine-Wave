#include <string>
#pragma once
#include <vector>
#include <cmath>
#include <algorithm>

// Definizioni minime compatibili con VCV Rack SDK e Bogaudio
namespace rack {
    namespace engine {
        struct Param {
            float value = 0.0f;
            float getValue() const { return value; }
            void setValue(float v) { value = v; }
        };

        struct Input {
            float voltage = 0.0f;
            bool connected = false;
            float getVoltage(int channel = 0) const { return voltage; }
            bool isConnected() const { return connected; }
            void setVoltage(float v, bool isConn = true) { voltage = v; connected = isConn; }
        };

        struct Output {
            float voltage = 0.0f;
            bool connected = true;
            void setVoltage(float v, int channel = 0) { voltage = v; }
            float getVoltage(int channel = 0) const { return voltage; }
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
            std::vector<Input> inputs;
            std::vector<Output> outputs;
            std::vector<Light> lights;

            void config(int numParams, int numInputs, int numOutputs, int numLights = 0) {
                params.resize(numParams);
                inputs.resize(numInputs);
                outputs.resize(numOutputs);
                lights.resize(numLights);
            }

            void configParam(int paramId, float minValue, float maxValue, float defaultValue, std::string name = "", std::string unit = "", float displayBase = 0.f, float displayMultiplier = 1.f, float displayOffset = 0.f) {
                if (paramId >= 0 && paramId < (int)params.size()) {
                    params[paramId].setValue(defaultValue);
                }
            }

            void configInput(int inputId, std::string name = "") {}
            void configOutput(int outputId, std::string name = "") {}
            void configLight(int lightId, std::string name = "") {}

            virtual void process(const ProcessArgs& args) {}
            virtual void onSampleRateChange() {}
            virtual void onReset() {}
            virtual ~Module() = default;
        };
    }
}

using namespace rack::engine;

// Gestore globale del Sample Rate per i moduli VCV
struct VcvEngineContext {
    static float currentSampleRate;
    static void setSampleRate(float sr) { currentSampleRate = sr; }
    static float getSampleRate() { return currentSampleRate; }
};
