#pragma once

#include "rack.hpp"
#include "module.hpp"
#include "param_quantities.hpp"
#include "dsp/pitch.hpp"
#include "dsp/signal.hpp"
#include <cstdlib>
#include <cstring>

#ifndef debug
#define debug(...) do {} while (0)
#endif

using namespace rack;
using namespace bogaudio;

namespace bogaudio {

struct Trigger {
    float _highThreshold;
    float _lowThreshold;
    bool _high = false;

    explicit Trigger(float highThreshold = 1.0f, float lowThreshold = 0.1f)
        : _highThreshold(highThreshold), _lowThreshold(lowThreshold) {}

    void reset() { _high = false; }

    bool process(float input) {
        if (!_high && input >= _highThreshold) {
            _high = true;
            return true;
        }
        if (_high && input <= _lowThreshold)
            _high = false;
        return false;
    }

    bool next(float input) { return process(input); }
    bool isHigh() const { return _high; }
};

} // namespace bogaudio
