#pragma once
#include "rack.hpp"

namespace bogaudio {
    struct BGModule : rack::engine::Module {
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
        virtual void channelsChanged(int before, int after) {}
        virtual void addChannel(int c) {}
        virtual void removeChannel(int c) {}
        virtual void modulate() {}
        virtual void modulateChannel(int c) {}
        virtual void processAll(const ProcessArgs& args) {}
        virtual void processChannel(const ProcessArgs& args, int c) {}
        virtual void postProcess(const ProcessArgs& args) {}
        virtual void postProcessAlways(const ProcessArgs& args) {}

        void process(const ProcessArgs& args) override {
            if (!_initialized) {
                _initialized = true;
                sampleRateChange();
            }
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
