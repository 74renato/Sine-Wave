#include "PluginEditor.h"

SineWaveAudioProcessorEditor::SineWaveAudioProcessorEditor(SineWaveAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    addAndMakeVisible(oscPanel);
    addAndMakeVisible(harmonicsPanel);
    addAndMakeVisible(outputPanel);

    freqKnob.getSlider().setRange(-3.0, 3.0, 0.01);
    partialsKnob.getSlider().setRange(1.0, 16.0, 1.0);
    decayKnob.getSlider().setRange(-1.0, 1.0, 0.001);
    balanceKnob.getSlider().setRange(-1.0, 1.0, 0.001);
    gainKnob.getSlider().setRange(0.0, 1.0, 0.001);

    oscPanel.addControl(freqKnob);
    oscPanel.addControl(partialsKnob);
    harmonicsPanel.addControl(decayKnob);
    harmonicsPanel.addControl(balanceKnob);
    outputPanel.addControl(gainKnob);

    freqAttachment     = std::make_unique<SliderAttachment>(audioProcessor.apvts, "FREQ", freqKnob.getSlider());
    partialsAttachment = std::make_unique<SliderAttachment>(audioProcessor.apvts, "PARTIALS", partialsKnob.getSlider());
    decayAttachment    = std::make_unique<SliderAttachment>(audioProcessor.apvts, "DECAY", decayKnob.getSlider());
    balanceAttachment  = std::make_unique<SliderAttachment>(audioProcessor.apvts, "BALANCE", balanceKnob.getSlider());
    gainAttachment     = std::make_unique<SliderAttachment>(audioProcessor.apvts, "GAIN", gainKnob.getSlider());

    applyBuchlaTheme(*this); // sweep finale: tutto Buchla, nessuno switch tema
    setSize(1000, 420);
}

SineWaveAudioProcessorEditor::~SineWaveAudioProcessorEditor() {}

void SineWaveAudioProcessorEditor::childAdded(juce::Component* child)
{
    if (child != nullptr)
        applyBuchlaTheme(*child); // ogni nuovo modulo inserito eredita il tema Buchla
}

void SineWaveAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff191817));
    g.setColour(juce::Colour(0xffe6e1d6));
    g.setFont(juce::FontOptions(22.0f, juce::Font::bold));
    g.drawText("SINE-WAVE", 18, 8, 300, 28, juce::Justification::centredLeft, false);
    g.setColour(juce::Colour(0xff8a857c));
    g.setFont(juce::FontOptions(12.0f));
    g.drawText("BOGAUDIO ADDITATOR ENGINE", 0, 8, getWidth() - 18, 28, juce::Justification::centredRight, false);
}

void SineWaveAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(14);
    area.removeFromTop(34);
    int panelW = area.getWidth() / 3;
    oscPanel.setBounds(area.removeFromLeft(panelW).reduced(4));
    harmonicsPanel.setBounds(area.removeFromLeft(panelW).reduced(4));
    outputPanel.setBounds(area.reduced(4));
}
