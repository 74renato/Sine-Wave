#include "Sine.hpp"

#include <algorithm>
#include <cmath>

namespace bogaudio {

void Sine::Engine::setSampleRate(float sampleRate)
{
    phasor.setSampleRate(sampleRate);
    sine.setSampleRate(sampleRate);
    triangle.setSampleRate(sampleRate);
    saw.setSampleRate(sampleRate);
    square.setSampleRate(sampleRate);
}

void Sine::Engine::setFrequency(float frequency)
{
    phasor.setFrequency(frequency);
    sine.setFrequency(frequency);
    triangle.setFrequency(frequency);
    saw.setFrequency(frequency);
    square.setFrequency(frequency);
}

void Sine::Engine::reset()
{
    phasor.resetPhase();
    syncTrigger.reset();
}

Sine::~Sine()
{
    for (auto* engine : _engines)
        delete engine;
}

void Sine::reset()
{
    for (int c = 0; c < _channels; ++c)
        _engines[c]->reset();
}

void Sine::sampleRateChange()
{
    const float sampleRate = APP->engine->getSampleRate();
    for (int c = 0; c < _channels; ++c)
        _engines[c]->setSampleRate(sampleRate);
}

int Sine::channels()
{
    return std::max(1, std::max(inputs[PITCH_INPUT].getChannels(), inputs[FM_INPUT].getChannels()));
}

void Sine::addChannel(int c)
{
    _engines[c] = new Engine();
    _engines[c]->setSampleRate(APP->engine->getSampleRate());
    if (c > 0)
        _engines[c]->phasor.syncPhase(_engines[0]->phasor);
}

void Sine::removeChannel(int c)
{
    delete _engines[c];
    _engines[c] = nullptr;
}

void Sine::modulate()
{
    _slowMode = params[SLOW_PARAM].getValue() > 0.5f;
    _fmDepth = params[FM_DEPTH_PARAM].getValue();
    _wave = std::clamp(static_cast<int>(std::lround(params[WAVE_PARAM].getValue())), 0, NUM_WAVES - 1);
    _linearFrequencyMode = params[LINEAR_FREQUENCY_PARAM].getValue() > 0.5f;
    _linearFmMode = params[LINEAR_FM_PARAM].getValue() > 0.5f;
}

void Sine::modulateChannel(int c)
{
    Engine& engine = *_engines[c];

    float basePitch = params[FREQUENCY_PARAM].getValue();
    if (inputs[PITCH_INPUT].isConnected())
        basePitch += clamp(inputs[PITCH_INPUT].getPolyVoltage(c), -5.0f, 5.0f);

    float frequency = 0.0f;
    const float linearScale = _slowMode ? 1.0f : 1000.0f;
    if (_linearFrequencyMode)
        frequency = linearScale * basePitch;
    else
        frequency = cvToFrequency(basePitch + (_slowMode ? slowModeOffset : 0.0f));

    Phasor::phase_delta_t phaseOffset = 0;
    if (inputs[FM_INPUT].isConnected() && _fmDepth > 0.01f)
    {
        const float fm = inputs[FM_INPUT].getPolyVoltage(c) * _fmDepth;
        if (_linearFmMode)
            phaseOffset = Phasor::radiansToPhase(2.0f * fm);
        else if (_linearFrequencyMode)
            frequency += linearScale * fm;
        else
            frequency = cvToFrequency(basePitch + fm + (_slowMode ? slowModeOffset : 0.0f));
    }

    const float maxFrequency = 0.475f * engine.phasor._sampleRate;
    frequency = clamp(frequency, -maxFrequency, maxFrequency);
    engine.setFrequency(frequency);

    float phase = params[PHASE_PARAM].getValue();
    if (inputs[PHASE_INPUT].isConnected())
        phase *= clamp(inputs[PHASE_INPUT].getPolyVoltage(c) / 5.0f, -1.0f, 1.0f);
    engine.phaseOffset = phaseOffset + Phasor::radiansToPhase(-phase * static_cast<float>(M_PI));

    if (_wave == SQUARE_WAVE)
        engine.square.setPulseWidth(0.5f);
    else if (_wave == PULSE_25_WAVE)
        engine.square.setPulseWidth(0.25f);
    else if (_wave == PULSE_10_WAVE)
        engine.square.setPulseWidth(0.1f);
}

void Sine::processChannel(const ProcessArgs&, int c)
{
    Engine& engine = *_engines[c];
    if (engine.syncTrigger.next(inputs[SYNC_INPUT].getPolyVoltage(c)))
        engine.phasor.resetPhase();

    engine.phasor.advancePhase();

    float sample = 0.0f;
    switch (_wave)
    {
        case TRIANGLE_WAVE:
            sample = engine.triangle.nextFromPhasor(engine.phasor, engine.phaseOffset);
            break;
        case SAW_WAVE:
            sample = engine.saw.nextFromPhasor(engine.phasor, engine.phaseOffset);
            break;
        case RAMP_WAVE:
            sample = -engine.saw.nextFromPhasor(engine.phasor, engine.phaseOffset);
            break;
        case SQUARE_WAVE:
            sample = engine.square.nextFromPhasor(engine.phasor, engine.phaseOffset);
            break;
        case PULSE_25_WAVE:
        case PULSE_10_WAVE:
            sample = engine.square.nextFromPhasor(engine.phasor, engine.phaseOffset);
            break;
        case SINE_WAVE:
        default:
            sample = engine.sine.nextFromPhasor(engine.phasor, engine.phaseOffset);
            break;
    }

    outputs[OUT_OUTPUT].setChannels(_channels);
    outputs[OUT_OUTPUT].setVoltage(amplitude * sample, c);
}

} // namespace bogaudio
