#include "module.hpp"

#include <algorithm>

namespace bogaudio {

void BGModule::onRemove() {
    while (_channels >= 1) {
        removeChannel(_channels - 1);
        --_channels;
    }
}

void BGModule::onReset() {
    _steps = _modulationSteps;
    reset();
}

void BGModule::onSampleRateChange() {
    _modulationSteps = static_cast<int>(APP->engine->getSampleRate() * (2.5f / 1000.0f));
    _steps = _modulationSteps;
    sampleRateChange();
}

json_t* BGModule::dataToJson() {
    return saveToJson(json_object());
}

void BGModule::dataFromJson(json_t* root) {
    loadFromJson(root);
}

void BGModule::process(const ProcessArgs& args) {
    if (!_initialized) {
        _initialized = true;
        onReset();
        onSampleRateChange();
    }

    bool modulateNow = false;
    ++_steps;
    if (_steps >= _modulationSteps) {
        _steps = 0;
        modulateNow = true;
        modulateAlways();
    }

    processAlways(args);
    if (active()) {
        if (modulateNow) {
            int channelsBefore = _channels;
            int channelsNow = std::max(1, channels());
            if (channelsBefore != channelsNow) {
                _channels = channelsNow;
                _inverseChannels = 1.0f / static_cast<float>(_channels);
                channelsChanged(channelsBefore, channelsNow);
                if (channelsBefore < channelsNow) {
                    while (channelsBefore < channelsNow) {
                        addChannel(channelsBefore);
                        ++channelsBefore;
                    }
                } else {
                    while (channelsNow < channelsBefore) {
                        removeChannel(channelsBefore - 1);
                        --channelsBefore;
                    }
                }
            }

            modulate();
            for (int channel = 0; channel < _channels; ++channel)
                modulateChannel(channel);
        }

        processAll(args);
        for (int channel = 0; channel < _channels; ++channel)
            processChannel(args, channel);
        postProcess(args);
    }
    postProcessAlways(args);
}

} // namespace bogaudio
