#pragma once

#include <JuceHeader.h>
#include "modules/bogaudio/Sine.hpp"

struct SineBridge {
    bogaudio::Sine mod;

    static void addParams(std::vector<std::unique_ptr<juce::RangedAudioParameter>>& params)
    {
        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            "SINE_FREQUENCY", "SINE Frequency", -3.0f, 6.0f, 0.0f));
        params.push_back(std::make_unique<juce::AudioParameterBool>(
            "SINE_SLOW", "SINE Slow mode", false));
        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            "SINE_FM_DEPTH", "SINE FM depth", 0.0f, 1.0f, 0.0f));
        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            "SINE_PHASE", "SINE Phase", -1.0f, 1.0f, 0.0f));
        params.push_back(std::make_unique<juce::AudioParameterChoice>(
            "SINE_WAVE", "SINE Waveform",
            juce::StringArray{ "Sine", "Triangle", "Saw", "Ramp", "Square", "Pulse 25%", "Pulse 10%" }, 0));
        params.push_back(std::make_unique<juce::AudioParameterBool>(
            "SINE_LINEAR_FREQUENCY", "SINE Linear frequency mode", false));
        params.push_back(std::make_unique<juce::AudioParameterBool>(
            "SINE_LINEAR_FM", "SINE Linear FM mode", false));
        params.push_back(std::make_unique<juce::AudioParameterChoice>(
            "SINE_POLY_INPUT", "SINE Polyphony source",
            juce::StringArray{ "Pitch input", "FM input" }, 0));
        params.push_back(std::make_unique<juce::AudioParameterBool>(
            "SINE_DC_CORRECTION", "SINE DC correction", true));
    }

    void sync(juce::AudioProcessorValueTreeState& apvts, float pitchVoltage, bool sync)
    {
        mod.params[bogaudio::Sine::FREQUENCY_PARAM].setValue(*apvts.getRawParameterValue("SINE_FREQUENCY"));
        mod.params[bogaudio::Sine::SLOW_PARAM].setValue(*apvts.getRawParameterValue("SINE_SLOW"));
        mod.params[bogaudio::Sine::FM_DEPTH_PARAM].setValue(*apvts.getRawParameterValue("SINE_FM_DEPTH"));
        mod.params[bogaudio::Sine::PHASE_PARAM].setValue(*apvts.getRawParameterValue("SINE_PHASE"));
        const auto waveIndex = juce::jlimit(
            0, static_cast<int>(bogaudio::Sine::PULSE_10_WAVE),
            juce::roundToInt(apvts.getRawParameterValue("SINE_WAVE")->load()));
        mod._wave = static_cast<bogaudio::Sine::Wave>(waveIndex);
        mod._linearMode = *apvts.getRawParameterValue("SINE_LINEAR_FREQUENCY") >= 0.5f;
        mod._fmLinearMode = *apvts.getRawParameterValue("SINE_LINEAR_FM") >= 0.5f;
        mod._polyInputID = *apvts.getRawParameterValue("SINE_POLY_INPUT") >= 0.5f
            ? bogaudio::Sine::FM_INPUT
            : bogaudio::Sine::PITCH_INPUT;
        mod._dcCorrection = *apvts.getRawParameterValue("SINE_DC_CORRECTION") >= 0.5f;
        mod.inputs[bogaudio::Sine::PITCH_INPUT].setVoltage(pitchVoltage);
        mod.inputs[bogaudio::Sine::SYNC_INPUT].setVoltage(sync ? 10.0f : 0.0f);
    }

    float addOutput(const rack::engine::Module::ProcessArgs& args, float fmVoltage)
    {
        mod.inputs[bogaudio::Sine::FM_INPUT].setVoltage(fmVoltage);
        mod.process(args);
        return mod.outputs[bogaudio::Sine::OUT_OUTPUT].getVoltage() / 5.0f;
    }
};
