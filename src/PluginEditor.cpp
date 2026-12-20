#include "PluginEditor.h"

SineWaveAudioProcessorEditor::SineWaveAudioProcessorEditor(SineWaveAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    addAndMakeVisible(addPanel);
    addAndMakeVisible(fmGui.panel);
    addAndMakeVisible(sineGui.panel);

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

    addPanel.addKnobAt(freqKnob, 40.0f, 45.0f, 68.0f);
    addPanel.addKnobAt(partialsKnob, 165.0f, 60.0f, 38.0f);
    addPanel.addKnobAt(fineKnob, 30.0f, 160.0f, 16.0f);
    addPanel.addKnobAt(widthKnob, 79.0f, 155.0f, 26.0f);
    addPanel.addKnobAt(oskKnob, 132.0f, 155.0f, 26.0f);
    addPanel.addKnobAt(eskKnob, 184.0f, 155.0f, 26.0f);
    addPanel.addKnobAt(ampKnob, 25.0f, 218.0f, 26.0f);
    addPanel.addKnobAt(decayKnob, 79.0f, 218.0f, 26.0f);
    addPanel.addKnobAt(balanceKnob, 132.0f, 218.0f, 26.0f);
    addPanel.addKnobAt(filterKnob, 184.0f, 218.0f, 26.0f);
    addPanel.addControlAt(phaseSwitch, 194.0f, 299.0f, 9.0f, 9.0f);
    addPanel.addControlAt(sinLed, 185.0f, 272.0f, 16.0f, 16.0f);
    addPanel.addControlAt(cosLed, 185.0f, 287.0f, 16.0f, 16.0f);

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
            phaseSwitch.setToggleState(cosine, juce::dontSendNotification);
            sinLed.setLit(!cosine);
            cosLed.setLit(cosine);
        },
        nullptr);
    phaseAttachment->sendInitialUpdate();
    phaseSwitch.onClick = [this]
    {
        if (phaseAttachment != nullptr)
            phaseAttachment->setValueAsCompleteGesture(phaseSwitch.getToggleState() ? 1.0f : 0.0f);
    };

    applyBuchlaTheme(*this);
    setSize(700, 620);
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
    g.drawText("BOGAUDIO ADDITATOR + FM-OP + SINE", 0, 8, getWidth() - 18, 28, juce::Justification::centredRight, false);
}

void SineWaveAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(14);
    area.removeFromTop(34);
    const float scale = area.getHeight() / RackModulePanel::rackModuleHeight;
    const int gap = juce::roundToInt(4.0f * scale);
    const int addWidth = juce::roundToInt(addPanel.getWidthHp() * RackModulePanel::rackWidthPerHp * scale);
    const int fmWidth = juce::roundToInt(fmGui.panel.getWidthHp() * RackModulePanel::rackWidthPerHp * scale);
    const int sineWidth = juce::roundToInt(sineGui.panel.getWidthHp() * RackModulePanel::rackWidthPerHp * scale);
    const int totalWidth = addWidth + fmWidth + sineWidth + gap * 2;
    int x = area.getX() + (area.getWidth() - totalWidth) / 2;
    addPanel.setBounds(x, area.getY(), addWidth, area.getHeight());
    x += addWidth + gap;
    fmGui.panel.setBounds(x, area.getY(), fmWidth, area.getHeight());
    x += fmWidth + gap;
    sineGui.panel.setBounds(x, area.getY(), sineWidth, area.getHeight());
}
