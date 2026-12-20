#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "gui/BuchlaGui.h"
#include "FmOpGui.h"
#include "SineGui.h"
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

    RackModulePanel addPanel{ "ADDITATOR", 15 };

    BuchlaKnob freqKnob{ "FREQ", BuchlaKnobRole::Frequency };
    BuchlaKnob partialsKnob{ "PARTIALS", BuchlaKnobRole::HarmonicShape };
    BuchlaKnob fineKnob{ "FINE", BuchlaKnobRole::Frequency };
    BuchlaKnob widthKnob{ "WIDTH", BuchlaKnobRole::HarmonicShape };
    BuchlaKnob oskKnob{ "O-SKEW", BuchlaKnobRole::HarmonicShape };
    BuchlaKnob eskKnob{ "E-SKEW", BuchlaKnobRole::HarmonicShape };
    BuchlaKnob ampKnob{ "AMP", BuchlaKnobRole::Level };
    BuchlaKnob decayKnob{ "DECAY", BuchlaKnobRole::HarmonicShape };
    BuchlaKnob balanceKnob{ "BALANCE", BuchlaKnobRole::Balance };
    BuchlaKnob filterKnob{ "FILTER", BuchlaKnobRole::Filter };
    SynthOnOffButton phaseSwitch{ "", "", SynthOnOffButton::ButtonSize::Small,
                                  SynthTheme::Buchla, BuchlaSwitchColor::Blue };
    MoogLed sinLed{ MoogLed::LedColor::Green, "SIN", MoogLed::LedSize::Small, true,  SynthTheme::Buchla };
    MoogLed cosLed{ MoogLed::LedColor::Green, "COS", MoogLed::LedSize::Small, false, SynthTheme::Buchla };


    FmOpGui fmGui{ audioProcessor.apvts };
    SineGui sineGui{ audioProcessor.apvts };
    VcfGui vcfGui{ audioProcessor.apvts };
    MixerGui mixerGui{ audioProcessor.apvts };

    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<SliderAttachment> freqAttachment, partialsAttachment, fineAttachment,
        widthAttachment, oskAttachment, eskAttachment, ampAttachment, decayAttachment,
        balanceAttachment, filterAttachment;
    std::unique_ptr<juce::ParameterAttachment> phaseAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SineWaveAudioProcessorEditor)
};
