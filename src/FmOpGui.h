#pragma once
#include <JuceHeader.h>
#include "gui/BuchlaGui.h"
#include "gui/RackModulePanel.h"
#include "SynthOnOffButton.h"

struct FmOpGui {
    RackModulePanel panel{ "FM-OP", 10 };
    std::vector<std::unique_ptr<BuchlaKnob>> knobs;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> atts;
    std::vector<std::unique_ptr<SynthOnOffButton>> switches;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>> switchAtts;

    explicit FmOpGui(juce::AudioProcessorValueTreeState& apvts) {
        knobs.push_back(std::make_unique<BuchlaKnob>("RATIO", BuchlaCapColor::Blue));
        knobs.back()->getSlider().setRange(0.0, 1.0, 0.001);
        panel.addKnobAt(*knobs.back(), 30.0f, 45.0f, 38.0f);
        atts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "FM_RATIO", knobs.back()->getSlider()));
        knobs.push_back(std::make_unique<BuchlaKnob>("FINE", BuchlaCapColor::Yellow));
        knobs.back()->getSlider().setRange(0.0, 1.0, 0.001);
        panel.addKnobAt(*knobs.back(), 112.0f, 57.0f, 16.0f);
        atts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "FM_FINE", knobs.back()->getSlider()));
        knobs.push_back(std::make_unique<BuchlaKnob>("ATTACK", BuchlaCapColor::Orange));
        knobs.back()->getSlider().setRange(0.0, 1.0, 0.001);
        panel.addKnobAt(*knobs.back(), 107.0f, 94.0f, 26.0f);
        atts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "FM_ATTACK", knobs.back()->getSlider()));
        knobs.push_back(std::make_unique<BuchlaKnob>("DECAY", BuchlaCapColor::White));
        knobs.back()->getSlider().setRange(0.0, 1.0, 0.001);
        panel.addKnobAt(*knobs.back(), 107.0f, 139.0f, 26.0f);
        atts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "FM_DECAY", knobs.back()->getSlider()));
        knobs.push_back(std::make_unique<BuchlaKnob>("SUSTAIN", BuchlaCapColor::Charcoal));
        knobs.back()->getSlider().setRange(0.0, 1.0, 0.001);
        panel.addKnobAt(*knobs.back(), 107.0f, 184.0f, 26.0f);
        atts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "FM_SUSTAIN", knobs.back()->getSlider()));
        knobs.push_back(std::make_unique<BuchlaKnob>("RELEASE", BuchlaCapColor::Red));
        knobs.back()->getSlider().setRange(0.0, 1.0, 0.001);
        panel.addKnobAt(*knobs.back(), 107.0f, 229.0f, 26.0f);
        atts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "FM_RELEASE", knobs.back()->getSlider()));
        knobs.push_back(std::make_unique<BuchlaKnob>("DEPTH", BuchlaCapColor::Blue));
        knobs.back()->getSlider().setRange(0.0, 1.0, 0.001);
        panel.addKnobAt(*knobs.back(), 36.0f, 106.0f, 26.0f);
        atts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "FM_DEPTH", knobs.back()->getSlider()));
        knobs.push_back(std::make_unique<BuchlaKnob>("FEEDBACK", BuchlaCapColor::Yellow));
        knobs.back()->getSlider().setRange(0.0, 1.0, 0.001);
        panel.addKnobAt(*knobs.back(), 36.0f, 162.0f, 26.0f);
        atts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "FM_FEEDBACK", knobs.back()->getSlider()));
        knobs.push_back(std::make_unique<BuchlaKnob>("LEVEL", BuchlaCapColor::Orange));
        knobs.back()->getSlider().setRange(0.0, 1.0, 0.001);
        panel.addKnobAt(*knobs.back(), 36.0f, 218.0f, 26.0f);
        atts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "FM_LEVEL", knobs.back()->getSlider()));

        switches.push_back(std::make_unique<SynthOnOffButton>(
            "", "", SynthOnOffButton::ButtonSize::Small,
            SynthTheme::Buchla, BuchlaSwitchColor::Orange));
        panel.addControlAt(*switches.back(), 54.5f, 251.7f, 9.0f, 9.0f);
        switchAtts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
            apvts, "FM_ENV_TO_LEVEL", *switches.back()));

        switches.push_back(std::make_unique<SynthOnOffButton>(
            "", "", SynthOnOffButton::ButtonSize::Small,
            SynthTheme::Buchla, BuchlaSwitchColor::Charcoal));
        panel.addControlAt(*switches.back(), 54.5f, 195.7f, 9.0f, 9.0f);
        switchAtts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
            apvts, "FM_ENV_TO_FEEDBACK", *switches.back()));

        switches.push_back(std::make_unique<SynthOnOffButton>(
            "", "", SynthOnOffButton::ButtonSize::Small,
            SynthTheme::Buchla, BuchlaSwitchColor::Red));
        panel.addControlAt(*switches.back(), 54.5f, 139.7f, 9.0f, 9.0f);
        switchAtts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
            apvts, "FM_ENV_TO_DEPTH", *switches.back()));

        applyBuchlaTheme(panel);
    }
};
