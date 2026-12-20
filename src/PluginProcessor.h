#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <cstdint>
#include "Additator.hpp"
#include "FmOpBridge.h"
#include "MixerBridge.h"
#include "SineBridge.h"
#include "VcfBridge.h"

class SineWaveAudioProcessor : public juce::AudioProcessor {
public:
    SineWaveAudioProcessor();
    ~SineWaveAudioProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState apvts;

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    
    // Istanza del modulo VCV Bogaudio Additator
    bogaudio::Additator additator;
    FmOpBridge fmop;
    SineBridge sine;
    MixerBridge mixer;
    VcfBridge vcf;
    float currentPitchVoltage = 0.0f;
    bool gateOpen = false;
    int64_t sampleFrame = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SineWaveAudioProcessor)
};
