#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "gui/BuchlaGui.h"

class SineWaveAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit SineWaveAudioProcessorEditor(SineWaveAudioProcessor&);
    ~SineWaveAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;
    void childAdded(juce::Component* child) override; // auto-tema Buchla sui nuovi moduli

private:
    SineWaveAudioProcessor& audioProcessor;

    SynthModulePanel oscPanel{ "OSCILLATOR", 2 };
    SynthModulePanel harmonicsPanel{ "HARMONICS", 2 };
    SynthModulePanel outputPanel{ "OUTPUT", 1 };

    BuchlaKnob freqKnob{ "FREQ", BuchlaCapColor::Blue };
    BuchlaKnob partialsKnob{ "PARTIALS", BuchlaCapColor::Yellow };
    BuchlaKnob decayKnob{ "DECAY", BuchlaCapColor::Orange };
    BuchlaKnob balanceKnob{ "BALANCE", BuchlaCapColor::White };
    BuchlaKnob gainKnob{ "GAIN", BuchlaCapColor::Red };

    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<SliderAttachment> freqAttachment, partialsAttachment,
                                    decayAttachment, balanceAttachment, gainAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SineWaveAudioProcessorEditor)
};
