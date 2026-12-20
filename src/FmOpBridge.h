#pragma once
#include <JuceHeader.h>
#include "FMOp.hpp"

struct FmOpBridge {
    bogaudio::FMOp mod;
    void init() { mod.addChannel(0); }
    static void addParams(std::vector<std::unique_ptr<juce::RangedAudioParameter>>& p) {
        p.push_back(std::make_unique<juce::AudioParameterFloat>("FM_RATIO", "RATIO", 0.0f, 1.0f, 0.5f));
        p.push_back(std::make_unique<juce::AudioParameterFloat>("FM_FINE", "FINE", 0.0f, 1.0f, 0.5f));
        p.push_back(std::make_unique<juce::AudioParameterFloat>("FM_ATTACK", "ATTACK", 0.0f, 1.0f, 0.5f));
        p.push_back(std::make_unique<juce::AudioParameterFloat>("FM_DECAY", "DECAY", 0.0f, 1.0f, 0.5f));
        p.push_back(std::make_unique<juce::AudioParameterFloat>("FM_SUSTAIN", "SUSTAIN", 0.0f, 1.0f, 0.5f));
        p.push_back(std::make_unique<juce::AudioParameterFloat>("FM_RELEASE", "RELEASE", 0.0f, 1.0f, 0.5f));
        p.push_back(std::make_unique<juce::AudioParameterFloat>("FM_DEPTH", "DEPTH", 0.0f, 1.0f, 0.5f));
        p.push_back(std::make_unique<juce::AudioParameterFloat>("FM_FEEDBACK", "FEEDBACK", 0.0f, 1.0f, 0.5f));
        p.push_back(std::make_unique<juce::AudioParameterFloat>("FM_LEVEL", "LEVEL", 0.0f, 1.0f, 0.5f));
        p.push_back(std::make_unique<juce::AudioParameterBool>("FM_ENV_TO_LEVEL", "ENV_TO_LEVEL", false));
        p.push_back(std::make_unique<juce::AudioParameterBool>("FM_ENV_TO_FEEDBACK", "ENV_TO_FEEDBACK", false));
        p.push_back(std::make_unique<juce::AudioParameterBool>("FM_ENV_TO_DEPTH", "ENV_TO_DEPTH", false));
    }
    void sync(juce::AudioProcessorValueTreeState& apvts, float pitchV) {
        mod.params[bogaudio::FMOp::RATIO_PARAM].setValue(*apvts.getRawParameterValue("FM_RATIO"));
        mod.params[bogaudio::FMOp::FINE_PARAM].setValue(*apvts.getRawParameterValue("FM_FINE"));
        mod.params[bogaudio::FMOp::ATTACK_PARAM].setValue(*apvts.getRawParameterValue("FM_ATTACK"));
        mod.params[bogaudio::FMOp::DECAY_PARAM].setValue(*apvts.getRawParameterValue("FM_DECAY"));
        mod.params[bogaudio::FMOp::SUSTAIN_PARAM].setValue(*apvts.getRawParameterValue("FM_SUSTAIN"));
        mod.params[bogaudio::FMOp::RELEASE_PARAM].setValue(*apvts.getRawParameterValue("FM_RELEASE"));
        mod.params[bogaudio::FMOp::DEPTH_PARAM].setValue(*apvts.getRawParameterValue("FM_DEPTH"));
        mod.params[bogaudio::FMOp::FEEDBACK_PARAM].setValue(*apvts.getRawParameterValue("FM_FEEDBACK"));
        mod.params[bogaudio::FMOp::LEVEL_PARAM].setValue(*apvts.getRawParameterValue("FM_LEVEL"));
        mod.params[bogaudio::FMOp::ENV_TO_LEVEL_PARAM].setValue(*apvts.getRawParameterValue("FM_ENV_TO_LEVEL"));
        mod.params[bogaudio::FMOp::ENV_TO_FEEDBACK_PARAM].setValue(*apvts.getRawParameterValue("FM_ENV_TO_FEEDBACK"));
        mod.params[bogaudio::FMOp::ENV_TO_DEPTH_PARAM].setValue(*apvts.getRawParameterValue("FM_ENV_TO_DEPTH"));
        mod.inputs[bogaudio::FMOp::PITCH_INPUT].setVoltage(pitchV);
    }
    void addOutput(const rack::engine::Module::ProcessArgs& args, float& out, float gain) {
        mod.process(args);
        out += (mod.outputs[0].getVoltage() / 5.0f) * gain;
    }
};
