#pragma once
#include <JuceHeader.h>
#include "SynthTheme.h"
#include "SynthModulePanel.h"
#include "MinimoogControl.h"
#include "MinimoogRockerSwitch.h"
#include "MoogToggleSwitch.h"
#include "MoogLed.h"
#include "MoogRotarySelector.h"
#include "SynthFader.h"

class MainComponent : public juce::Component
{
public:
    MainComponent();
    ~MainComponent() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void applyTheme(SynthTheme newTheme);

    juce::Label themeLabel;
    juce::ComboBox themeSelector;

    SynthModulePanel oscPanel{ "OSCILLATOR", 2 };
    SynthModulePanel filterPanel{ "FILTER", 2 };
    SynthModulePanel faderPanel{ "ENVELOPE", 2 };
    SynthModulePanel controlsPanel{ "CONTROLS", 3 };

    MoogRotarySelector rangeSelector{ "RANGE",{ "LO", "32'", "16'", "8'", "4'", "2'" } };
    MoogRotarySelector waveSelector{ "WAVEFORM", MoogRotarySelector::SelectorMode::WaveformIcons };

    MinimoogControl cutoffKnob{ "CUTOFF",   MinimoogControl::ScaleType::BipolarFour };
    MinimoogControl emphasisKnob{ "EMPHASIS", MinimoogControl::ScaleType::ZeroToTen };

    SynthFader attackFader{ "ATTACK", SynthFader::ScaleType::ZeroToTen,   SynthFader::FaderSize::Medium, SynthTheme::Moog, BuchlaCapColor::Orange, MoogLed::LedColor::Amber };
    SynthFader decayFader{ "DECAY",  SynthFader::ScaleType::BipolarFour, SynthFader::FaderSize::Medium, SynthTheme::Moog, BuchlaCapColor::Red,    MoogLed::LedColor::Red };

    MoogToggleSwitch     onOffSwitch{ MoogToggleSwitch::SwitchMode::TwoWay,   "ON", "OFF" };
    MoogToggleSwitch     octaveSwitch{ MoogToggleSwitch::SwitchMode::ThreeWay, "+1", "-1", "0" };
    MinimoogRockerSwitch orangeButton{ MinimoogRockerSwitch::SwitchColor::Orange, "ON" };

    MoogLed amberLed{ MoogLed::LedColor::Amber, "LFO" };
    MoogLed redLed{ MoogLed::LedColor::Red,   "SYNC" };
    MoogLed greenLed{ MoogLed::LedColor::Green, "GATE" };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};
