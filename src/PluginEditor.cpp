#include "PluginEditor.h"

SineWaveAudioProcessorEditor::SineWaveAudioProcessorEditor(SineWaveAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    addAndMakeVisible(oscPanel);
    addAndMakeVisible(skewPanel);
    addAndMakeVisible(mixPanel);
    addAndMakeVisible(outPanel);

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

    oscPanel.addControl(freqKnob);
    oscPanel.addControl(partialsKnob);
    skewPanel.addControl(fineKnob);
    skewPanel.addControl(widthKnob);
    skewPanel.addControl(oskKnob);
    skewPanel.addControl(eskKnob);
    mixPanel.addControl(ampKnob);
    mixPanel.addControl(decayKnob);
    mixPanel.addControl(balanceKnob);
    mixPanel.addControl(filterKnob);
    outPanel.addControl(gainKnob);
    outPanel.addControl(phaseSwitch);
    outPanel.addControl(sinLed);
    outPanel.addControl(cosLed);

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
    setSize(1340, 430);
}

SineWaveAudioProcessorEditor::~SineWaveAudioProcessorEditor() {}

void SineWaveAudioProcessorEditor::childrenChanged()
{
    applyBuchlaTheme(*this);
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
    int panelW = area.getWidth() / 4;
    oscPanel.setBounds(area.removeFromLeft(panelW).reduced(4));
    skewPanel.setBounds(area.removeFromLeft(panelW).reduced(4));
    mixPanel.setBounds(area.removeFromLeft(panelW).reduced(4));
    outPanel.setBounds(area.reduced(4));
}
