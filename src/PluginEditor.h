#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"

class SineWaveAudioProcessorEditor : public juce::AudioProcessorEditor {
public:
    SineWaveAudioProcessorEditor(SineWaveAudioProcessor&);
    ~SineWaveAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    SineWaveAudioProcessor& audioProcessor;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SineWaveAudioProcessorEditor)
};
