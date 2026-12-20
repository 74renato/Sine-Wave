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
        knobs.push_back(std::make_unique<BuchlaKnob>("RATIO", BuchlaKnobRole::Frequency));
        knobs.back()->getSlider().setRange(0.0, 1.0, 0.001);
        panel.addKnobAt(*knobs.back(), 49.0f, 64.0f);
        atts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "FM_RATIO", knobs.back()->getSlider()));
        knobs.push_back(std::make_unique<BuchlaKnob>("FINE", BuchlaKnobRole::Frequency));
        knobs.back()->getSlider().setRange(0.0, 1.0, 0.001);
        panel.addKnobAt(*knobs.back(), 120.0f, 65.0f);
        atts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "FM_FINE", knobs.back()->getSlider()));
        knobs.push_back(std::make_unique<BuchlaKnob>("ATTACK", BuchlaKnobRole::EnvelopeTime));
        knobs.back()->getSlider().setRange(0.0, 1.0, 0.001);
        panel.addKnobAt(*knobs.back(), 120.0f, 107.0f);
        atts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "FM_ATTACK", knobs.back()->getSlider()));
        knobs.push_back(std::make_unique<BuchlaKnob>("DECAY", BuchlaKnobRole::EnvelopeTime));
        knobs.back()->getSlider().setRange(0.0, 1.0, 0.001);
        panel.addKnobAt(*knobs.back(), 120.0f, 152.0f);
        atts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "FM_DECAY", knobs.back()->getSlider()));
        knobs.push_back(std::make_unique<BuchlaKnob>("SUSTAIN", BuchlaKnobRole::EnvelopeLevel));
        knobs.back()->getSlider().setRange(0.0, 1.0, 0.001);
        panel.addKnobAt(*knobs.back(), 120.0f, 197.0f);
        atts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "FM_SUSTAIN", knobs.back()->getSlider()));
        knobs.push_back(std::make_unique<BuchlaKnob>("RELEASE", BuchlaKnobRole::EnvelopeTime));
        knobs.back()->getSlider().setRange(0.0, 1.0, 0.001);
        panel.addKnobAt(*knobs.back(), 120.0f, 242.0f);
        atts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "FM_RELEASE", knobs.back()->getSlider()));
        knobs.push_back(std::make_unique<BuchlaKnob>("DEPTH", BuchlaKnobRole::Modulation));
        knobs.back()->getSlider().setRange(0.0, 1.0, 0.001);
        panel.addKnobAt(*knobs.back(), 49.0f, 119.0f);
        atts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "FM_DEPTH", knobs.back()->getSlider()));
        knobs.push_back(std::make_unique<BuchlaKnob>("FEEDBACK", BuchlaKnobRole::Modulation));
        knobs.back()->getSlider().setRange(0.0, 1.0, 0.001);
        panel.addKnobAt(*knobs.back(), 49.0f, 175.0f);
        atts.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "FM_FEEDBACK", knobs.back()->getSlider()));
        knobs.push_back(std::make_unique<BuchlaKnob>("LEVEL", BuchlaKnobRole::Level));
        knobs.back()->getSlider().setRange(0.0, 1.0, 0.001);
        panel.addKnobAt(*knobs.back(), 49.0f, 231.0f);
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
