#include "PluginEditor.h"

SineWaveAudioProcessorEditor::SineWaveAudioProcessorEditor(SineWaveAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    addAndMakeVisible(addPanel);
    addAndMakeVisible(fmGui.panel);

    freqKnob.getSlider().setRange(-3.0, 6.0, 0.01);
    partialsKnob.getSlider().setRange(1.0, 100.0, 1.0);
    fineKnob.getSlider().setRange(-1.0, 1.0, 0.001);
    widthKnob.getSlider().setRange(0.0, 2.0, 0.001);
    oskKnob.getSlider().setRange(-0.99, 0.99, 0.001);
    eskKnob.getSlider().setRange(-0.99, 0.99, 0.001);
    ampKnob.getSlider().setRange(1.0, 5.0, 0.001);
    decayKnob.getSlider().setRange(-1.0, 3.0, 0.001);
    balanceKnob.getSlider().setRange(-1.0, 1.0, 0.001);
    filterKnob.getSlider().setRange(0.1, 1.9, 0.001);
    gainKnob.getSlider().setRange(0.0, 1.0, 0.001);

    // Tutti i controlli Additator in UN unico pannello
    addPanel.addControl(freqKnob);
    addPanel.addControl(partialsKnob);
    addPanel.addControl(fineKnob);
    addPanel.addControl(widthKnob);
    addPanel.addControl(oskKnob);
    addPanel.addControl(eskKnob);
    addPanel.addControl(ampKnob);
    addPanel.addControl(decayKnob);
    addPanel.addControl(balanceKnob);
    addPanel.addControl(filterKnob);
    addPanel.addControl(gainKnob);
    addPanel.addControl(phaseSwitch);
    addPanel.addControl(sinLed);
    addPanel.addControl(cosLed);

    sinLed.setClickToToggle(false);
    cosLed.setClickToToggle(false);

    freqAttachment     = std::make_unique<SliderAttachment>(audioProcessor.apvts, "FREQ", freqKnob.getSlider());
    partialsAttachment = std::make_unique<SliderAttachment>(audioProcessor.apvts, "PARTIALS", partialsKnob.getSlider());
    fineAttachment     = std::make_unique<SliderAttachment>(audioProcessor.apvts, "FINE", fineKnob.getSlider());
    widthAttachment    = std::make_unique<SliderAttachment>(audioProcessor.apvts, "WIDTH", widthKnob.getSlider());
    oskAttachment      = std::make_unique<SliderAttachment>(audioProcessor.apvts, "OSK", oskKnob.getSlider());
    eskAttachment      = std::make_unique<SliderAttachment>(audioProcessor.apvts, "ESK", eskKnob.getSlider());
    ampAttachment      = std::make_unique<SliderAttachment>(audioProcessor.apvts, "AMP", ampKnob.getSlider());
    decayAttachment    = std::make_unique<SliderAttachment>(audioProcessor.apvts, "DECAY", decayKnob.getSlider());
    balanceAttachment  = std::make_unique<SliderAttachment>(audioProcessor.apvts, "BALANCE", balanceKnob.getSlider());
    filterAttachment   = std::make_unique<SliderAttachment>(audioProcessor.apvts, "FILTER", filterKnob.getSlider());
    gainAttachment     = std::make_unique<SliderAttachment>(audioProcessor.apvts, "GAIN", gainKnob.getSlider());

    phaseAttachment = std::make_unique<juce::ParameterAttachment>(
        *audioProcessor.apvts.getParameter("PHASE"),
        [this](float v)
        {
            const bool cosine = v >= 0.5f;
            phaseSwitch.setPosition(cosine ? 0 : 1, juce::dontSendNotification);
            sinLed.setLit(!cosine);
            cosLed.setLit(cosine);
        },
        nullptr);
    phaseAttachment->sendInitialUpdate();
    phaseSwitch.onStateChange = [this](int pos)
    {
        if (phaseAttachment != nullptr)
            phaseAttachment->setValueAsCompleteGesture(pos == 1 ? 0.0f : 1.0f);
    };

    applyBuchlaTheme(*this);
    setSize(1340, 620);
}

SineWaveAudioProcessorEditor::~SineWaveAudioProcessorEditor() {}

void SineWaveAudioProcessorEditor::childrenChanged() { applyBuchlaTheme(*this); }

void SineWaveAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff191817));
    g.setColour(juce::Colour(0xffe6e1d6));
    g.setFont(juce::FontOptions(22.0f, juce::Font::bold));
    g.drawText("SINE-WAVE", 18, 8, 300, 28, juce::Justification::centredLeft, false);
    g.setColour(juce::Colour(0xff8a857c));
    g.setFont(juce::FontOptions(12.0f));
    g.drawText("BOGAUDIO ADDITATOR + FM-OP", 0, 8, getWidth() - 18, 28, juce::Justification::centredRight, false);
}

void SineWaveAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(14);
    area.removeFromTop(34);
    int w = area.getWidth() / 2;
    addPanel.setBounds(area.removeFromLeft(w).reduced(4));
    fmGui.panel.setBounds(area.reduced(4));
}
