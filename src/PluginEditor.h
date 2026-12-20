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
    void childrenChanged() override;

private:
    SineWaveAudioProcessor& audioProcessor;

    SynthModulePanel oscPanel{ "OSCILLATOR", 2 };
    SynthModulePanel skewPanel{ "SKEW", 4 };
    SynthModulePanel mixPanel{ "MIX", 4 };
    SynthModulePanel outPanel{ "OUTPUT", 4 };

    BuchlaKnob freqKnob{ "FREQ", BuchlaCapColor::Blue };
    BuchlaKnob partialsKnob{ "PARTIALS", BuchlaCapColor::Yellow };
    BuchlaKnob fineKnob{ "FINE", BuchlaCapColor::Charcoal };
    BuchlaKnob widthKnob{ "WIDTH", BuchlaCapColor::White };
    BuchlaKnob oskKnob{ "O-SKEW", BuchlaCapColor::White };
    BuchlaKnob eskKnob{ "E-SKEW", BuchlaCapColor::White };
    BuchlaKnob ampKnob{ "AMP", BuchlaCapColor::Orange };
    BuchlaKnob decayKnob{ "DECAY", BuchlaCapColor::Orange };
    BuchlaKnob balanceKnob{ "BALANCE", BuchlaCapColor::White };
    BuchlaKnob filterKnob{ "FILTER", BuchlaCapColor::Charcoal };
    BuchlaKnob gainKnob{ "GAIN", BuchlaCapColor::Red };

    MoogToggleSwitch phaseSwitch{ MoogToggleSwitch::SwitchMode::TwoWay, "SIN", "COS", "",
                                  MoogToggleSwitch::SwitchSize::Small, SynthTheme::Buchla };
    MoogLed sinLed{ MoogLed::LedColor::Green, "SIN", MoogLed::LedSize::Small, true,  SynthTheme::Buchla };
    MoogLed cosLed{ MoogLed::LedColor::Green, "COS", MoogLed::LedSize::Small, false, SynthTheme::Buchla };

    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<SliderAttachment> freqAttachment, partialsAttachment, fineAttachment,
        widthAttachment, oskAttachment, eskAttachment, ampAttachment, decayAttachment,
        balanceAttachment, filterAttachment, gainAttachment;
    std::unique_ptr<juce::ParameterAttachment> phaseAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SineWaveAudioProcessorEditor)
};
