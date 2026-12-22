#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "ModuleGui.h"
#include "VcfGui.h"

// Due file di moduli verticali, senza spazi fra un modulo e l'altro.
class SineWaveAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit SineWaveAudioProcessorEditor(SineWaveAudioProcessor&);
    ~SineWaveAudioProcessorEditor() override = default;
    void paint(juce::Graphics&) override;
    void resized() override;

private:
    float rowWidth(int row) const;

    SineWaveAudioProcessor& audioProcessor;
    juce::OwnedArray<ModuleGui> moduleGuis;
    MixerView mixer{ audioProcessor.apvts };
    FilterView filter{ audioProcessor.apvts };
    std::array<std::vector<RackView*>, 2> rows;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SineWaveAudioProcessorEditor)
};
