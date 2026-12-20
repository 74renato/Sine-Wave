#pragma once
#include "rack.hpp"
#include "module.hpp"

#ifndef debug
#define debug(...) do {} while (0)
#endif

namespace bogaudio {
    struct FrequencyParamQuantity : rack::engine::ParamQuantity {};
    struct AmplifierParamQuantity : rack::engine::ParamQuantity {
        bool isLinear() override { return false; }
    };
    struct EnvelopeSegmentParamQuantity : rack::engine::ParamQuantity {};
    struct SwitchParamQuantity : rack::engine::ParamQuantity {};

    static constexpr float SQUARE_ROOT_ONE_TENTH = 0.316227766016838f;
    static constexpr float SQUARE_ROOT_ONE_HALF  = 0.707106781186548f;

    namespace dsp {
        // Schmitt trigger minimale (soglie VCV Rack standard)
        struct Trigger {
            bool _high = false;
            void reset() { _high = false; }
            bool next(float in) {
                if (in >= 2.0f) { if (!_high) { _high = true; return true; } }
                else if (in <= 0.1f) { _high = false; }
                return false;
            }
            bool process(float in) { return next(in); }
            bool isHigh() const { return _high; }
        };
    }
}
