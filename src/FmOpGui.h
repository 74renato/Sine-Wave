#pragma once
#include <JuceHeader.h>
#include "gui/BuchlaGui.h"
#include "SynthOnOffButton.h"

struct FmOpGui {
    SynthModulePanel panel{ "FM-OP", 6 };
    std::vector<std::unique_ptr<BuchlaKnob>> knobs;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> atts;
    std::vector<std::unique_ptr<SynthOnOffButton>> switches;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>> switchAtts;

    explicit FmOpGui(juce::AudioProcessorValueTreeState& apvts) {
        knobs.push_back(std::make_unique<BuchlaKnob>("RATIO", BuchlaCapColor::Blue));
        knobs.back()->getSlider().setRange(0.0, 1.0, 0.001);
        panel.addControl(*knobs.back());
        atts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "FM_RATIO", knobs.back()->getSlider()));
        knobs.push_back(std::make_unique<BuchlaKnob>("FINE", BuchlaCapColor::Yellow));
        knobs.back()->getSlider().setRange(0.0, 1.0, 0.001);
        panel.addControl(*knobs.back());
        atts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "FM_FINE", knobs.back()->getSlider()));
        knobs.push_back(std::make_unique<BuchlaKnob>("ATTACK", BuchlaCapColor::Orange));
        knobs.back()->getSlider().setRange(0.0, 1.0, 0.001);
        panel.addControl(*knobs.back());
        atts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "FM_ATTACK", knobs.back()->getSlider()));
        knobs.push_back(std::make_unique<BuchlaKnob>("DECAY", BuchlaCapColor::White));
        knobs.back()->getSlider().setRange(0.0, 1.0, 0.001);
        panel.addControl(*knobs.back());
        atts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "FM_DECAY", knobs.back()->getSlider()));
        knobs.push_back(std::make_unique<BuchlaKnob>("SUSTAIN", BuchlaCapColor::Charcoal));
        knobs.back()->getSlider().setRange(0.0, 1.0, 0.001);
        panel.addControl(*knobs.back());
        atts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "FM_SUSTAIN", knobs.back()->getSlider()));
        knobs.push_back(std::make_unique<BuchlaKnob>("RELEASE", BuchlaCapColor::Red));
        knobs.back()->getSlider().setRange(0.0, 1.0, 0.001);
        panel.addControl(*knobs.back());
        atts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "FM_RELEASE", knobs.back()->getSlider()));
        knobs.push_back(std::make_unique<BuchlaKnob>("DEPTH", BuchlaCapColor::Blue));
        knobs.back()->getSlider().setRange(0.0, 1.0, 0.001);
        panel.addControl(*knobs.back());
        atts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "FM_DEPTH", knobs.back()->getSlider()));
        knobs.push_back(std::make_unique<BuchlaKnob>("FEEDBACK", BuchlaCapColor::Yellow));
        knobs.back()->getSlider().setRange(0.0, 1.0, 0.001);
        panel.addControl(*knobs.back());
        atts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "FM_FEEDBACK", knobs.back()->getSlider()));
        knobs.push_back(std::make_unique<BuchlaKnob>("LEVEL", BuchlaCapColor::Orange));
        knobs.back()->getSlider().setRange(0.0, 1.0, 0.001);
        panel.addControl(*knobs.back());
        atts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "FM_LEVEL", knobs.back()->getSlider()));

        switches.push_back(std::make_unique<SynthOnOffButton>(
            "LEVEL ENV", "ON", SynthOnOffButton::ButtonSize::Large,
            SynthTheme::Buchla, BuchlaSwitchColor::Orange));
        panel.addControl(*switches.back());
        switchAtts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
            apvts, "FM_ENV_TO_LEVEL", *switches.back()));

        switches.push_back(std::make_unique<SynthOnOffButton>(
            "FEEDBACK ENV", "ON", SynthOnOffButton::ButtonSize::Large,
            SynthTheme::Buchla, BuchlaSwitchColor::Charcoal));
        panel.addControl(*switches.back());
        switchAtts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
            apvts, "FM_ENV_TO_FEEDBACK", *switches.back()));

        switches.push_back(std::make_unique<SynthOnOffButton>(
            "DEPTH ENV", "ON", SynthOnOffButton::ButtonSize::Large,
            SynthTheme::Buchla, BuchlaSwitchColor::Red));
        panel.addControl(*switches.back());
        switchAtts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
            apvts, "FM_ENV_TO_DEPTH", *switches.back()));

        applyBuchlaTheme(panel);
    }
};
