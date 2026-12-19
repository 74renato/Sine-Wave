#pragma once
#include "rack.hpp"

namespace bogaudio {
    struct BGModule : rack::engine::Module {
        static constexpr int maxChannels = PORT_MAX_CHANNELS;
        int _channels = 1;
        bool _initialized = false;

        BGModule() {}
        virtual ~BGModule() {}

        void onReset() override { reset(); }
        void onSampleRateChange() override { sampleRateChange(); }

        virtual void reset() {}
        virtual void sampleRateChange() {}
        virtual bool active() { return true; }
        virtual int channels() { return 1; }
        virtual void channelsChanged(int before, int after) override {
            if (after > before) {
                for (int c = before; c < after; ++c) {
                    addChannel(c);
                }
            } else if (after < before) {
                for (int c = before - 1; c >= after; --c) {
                    removeChannel(c);
                }
            }
        }
        virtual void addChannel(int) {}
        virtual void removeChannel(int) {}
        virtual void modulate() {}
        virtual void modulateChannel(int) {}
        virtual void processAlways(const ProcessArgs&) {}
        virtual void processAll(const ProcessArgs&) {}
        virtual void processChannel(const ProcessArgs&, int) {}
        virtual void postProcess(const ProcessArgs&) {}
        virtual void postProcessAlways(const ProcessArgs&) {}

        void process(const ProcessArgs& args) override {
            if (!_initialized) {
                _initialized = true;
                sampleRateChange();
            }
            processAlways(args);
            int ch = channels();
            if (ch != _channels) {
                int before = _channels;
                _channels = ch;
                channelsChanged(before, ch);
            }
            modulate();
            for (int c = 0; c < _channels; ++c) {
                modulateChannel(c);
            }
            processAll(args);
            for (int c = 0; c < _channels; ++c) {
                processChannel(args, c);
            }
            postProcess(args);
            postProcessAlways(args);
        }
    };
}
