#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "gui/BuchlaGui.h"
#include "ModuleGui.h"
#include "MixerGui.h"
#include "VcfGui.h"

class SineWaveAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit SineWaveAudioProcessorEditor(SineWaveAudioProcessor&);
    ~SineWaveAudioProcessorEditor() override;
    void paint(juce::Graphics&) override;
    void resized() override;
    void childrenChanged() override;

private:
    SineWaveAudioProcessor& audioProcessor;

    juce::OwnedArray<ModuleGui> moduleGuis;

    VcfGui vcfGui{ audioProcessor.apvts };
    MixerGui mixerGui{ audioProcessor.apvts };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SineWaveAudioProcessorEditor)
};
