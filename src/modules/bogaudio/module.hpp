#pragma once

#include "rack.hpp"
#include <string>

namespace bogaudio {

struct BGModule : Module {
    int _modulationSteps = 100;
    int _steps = -1;
    bool _initialized = false;
    static constexpr int maxChannels = PORT_MAX_CHANNELS;
    int _channels = 0;
    float _inverseChannels = 0.0f;

    void onRemove() override;
    void onReset() override;
    void onSampleRateChange() override;
    json_t* dataToJson() override;
    void dataFromJson(json_t* root) override;
    void process(const ProcessArgs& args) override;

    virtual void reset() {}
    virtual void sampleRateChange() {}
    virtual json_t* saveToJson(json_t* root) { return root; }
    virtual void loadFromJson(json_t*) {}
    virtual bool active() { return true; }
    virtual int channels() { return 1; }
    virtual void channelsChanged(int, int) {}
    virtual void addChannel(int) {}
    virtual void removeChannel(int) {}
    virtual void modulateAlways() {}
    virtual void processAlways(const ProcessArgs&) {}
    virtual void modulate() {}
    virtual void modulateChannel(int) {}
    virtual void processAll(const ProcessArgs&) {}
    virtual void processChannel(const ProcessArgs&, int) {}
    virtual void postProcess(const ProcessArgs&) {}
    virtual void postProcessAlways(const ProcessArgs&) {}
};

} // namespace bogaudio
