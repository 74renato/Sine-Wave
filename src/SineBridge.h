#pragma once

#include <JuceHeader.h>
#include "modules/bogaudio/Sine.hpp"

struct SineBridge {
    bogaudio::Sine mod;

    void init()
    {
        mod.addChannel(0);
    }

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
    }

    void sync(juce::AudioProcessorValueTreeState& apvts, float pitchVoltage, bool sync)
    {
        mod.params[bogaudio::Sine::FREQUENCY_PARAM].setValue(*apvts.getRawParameterValue("SINE_FREQUENCY"));
        mod.params[bogaudio::Sine::SLOW_PARAM].setValue(*apvts.getRawParameterValue("SINE_SLOW"));
        mod.params[bogaudio::Sine::FM_DEPTH_PARAM].setValue(*apvts.getRawParameterValue("SINE_FM_DEPTH"));
        mod.params[bogaudio::Sine::PHASE_PARAM].setValue(*apvts.getRawParameterValue("SINE_PHASE"));
        mod.params[bogaudio::Sine::WAVE_PARAM].setValue(*apvts.getRawParameterValue("SINE_WAVE"));
        mod.params[bogaudio::Sine::LINEAR_FREQUENCY_PARAM].setValue(
            *apvts.getRawParameterValue("SINE_LINEAR_FREQUENCY"));
        mod.params[bogaudio::Sine::LINEAR_FM_PARAM].setValue(*apvts.getRawParameterValue("SINE_LINEAR_FM"));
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
