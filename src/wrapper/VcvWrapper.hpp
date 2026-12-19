#pragma once
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>

#define PORT_MAX_CHANNELS 16

namespace rack {
    namespace engine {
        struct Param {
            float value = 0.0f;
            float getValue() const { return value; }
            void setValue(float v) { value = v; }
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
            std::vector<Input> inputs;
            std::vector<Output> outputs;
            std::vector<Light> lights;

            void config(int numParams, int numInputs, int numOutputs, int numLights = 0) {
                params.resize(numParams);
                inputs.resize(numInputs);
                outputs.resize(numOutputs);
                lights.resize(numLights);
            }

            void configParam(int, float, float defaultValue, float, std::string = "", std::string = "", float = 0.f, float = 1.f, float = 0.f) {
            }
            void configInput(int, std::string = "") {}
            void configOutput(int, std::string = "") {}
            void configLight(int, std::string = "") {}

            virtual void process(const ProcessArgs&) {}
            virtual void onSampleRateChange() {}
            virtual void onReset() {}
            virtual ~Module() = default;
        };
    }
}

using namespace rack::engine;

struct VcvEngineContext {
    static float currentSampleRate;
    static void setSampleRate(float sr) { currentSampleRate = sr; }
    static float getSampleRate() { return currentSampleRate; }
};
