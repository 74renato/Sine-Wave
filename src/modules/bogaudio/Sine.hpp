#pragma once

#include "bogaudio.hpp"
#include "dsp/oscillator.hpp"
#include "dsp/pitch.hpp"
#include "dsp/signal.hpp"

using namespace bogaudio::dsp;

namespace bogaudio {

struct Sine : BGModule {
    enum ParamsIds {
        FREQUENCY_PARAM,
        SLOW_PARAM,
        FM_DEPTH_PARAM,
        PHASE_PARAM,
        WAVE_PARAM,
        LINEAR_FREQUENCY_PARAM,
        LINEAR_FM_PARAM,
        NUM_PARAMS
    };

    enum InputsIds {
        PITCH_INPUT,
        FM_INPUT,
        PHASE_INPUT,
        SYNC_INPUT,
        NUM_INPUTS
    };

    enum OutputsIds {
        OUT_OUTPUT,
        NUM_OUTPUTS
    };

    enum Wave {
        SINE_WAVE,
        TRIANGLE_WAVE,
        SAW_WAVE,
        RAMP_WAVE,
        SQUARE_WAVE,
        PULSE_25_WAVE,
        PULSE_10_WAVE,
        NUM_WAVES
    };

    static constexpr float amplitude = 5.0f;
    static constexpr float slowModeOffset = -7.0f;

    struct Engine {
        Phasor phasor;
        SineTableOscillator sine;
        TriangleOscillator triangle;
        BandLimitedSawOscillator saw;
        BandLimitedSquareOscillator square;
        PositiveZeroCrossing syncTrigger;
        Phasor::phase_delta_t phaseOffset = 0;

        Engine()
        {
            saw.setQuality(12);
            square.setQuality(12);
            square.setPulseWidth(0.5f);
        }

        void setSampleRate(float sampleRate);
        void setFrequency(float frequency);
        void reset();
    };

    Engine* _engines[maxChannels] {};
    int _wave = SINE_WAVE;
    float _fmDepth = 0.0f;
    bool _slowMode = false;
    bool _linearFrequencyMode = false;
    bool _linearFmMode = false;

    Sine()
    {
        config(NUM_PARAMS, NUM_INPUTS, NUM_OUTPUTS);
        configParam(FREQUENCY_PARAM, -3.0f, 6.0f, 0.0f, "Frequency", " Hz");
        configButton(SLOW_PARAM, "Slow mode");
        configParam(FM_DEPTH_PARAM, 0.0f, 1.0f, 0.0f, "FM depth", "%", 0.0f, 100.0f);
        configParam(PHASE_PARAM, -1.0f, 1.0f, 0.0f, "Phase offset", " degrees", 0.0f, 180.0f);
        configParam(WAVE_PARAM, 0.0f, static_cast<float>(NUM_WAVES - 1), 0.0f, "Waveform");
        configButton(LINEAR_FREQUENCY_PARAM, "Linear frequency mode");
        configButton(LINEAR_FM_PARAM, "Linear FM mode");

        configInput(PITCH_INPUT, "Pitch (1V/octave)");
        configInput(FM_INPUT, "Frequency modulation");
        configInput(PHASE_INPUT, "Phase CV");
        configInput(SYNC_INPUT, "Sync");
        configOutput(OUT_OUTPUT, "Signal");
    }

    ~Sine() override;

    void reset() override;
    void sampleRateChange() override;
    int channels() override;
    void addChannel(int c) override;
    void removeChannel(int c) override;
    void modulate() override;
    void modulateChannel(int c) override;
    void processChannel(const ProcessArgs& args, int c) override;
};

} // namespace bogaudio
