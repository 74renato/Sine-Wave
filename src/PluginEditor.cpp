#include "PluginEditor.h"
#include <array>
#include <vector>

SineWaveAudioProcessorEditor::SineWaveAudioProcessorEditor(SineWaveAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    addAndMakeVisible(addPanel);
    addAndMakeVisible(fmGui.panel);
    addAndMakeVisible(sineGui.panel);
    addAndMakeVisible(vcfGui.panel);
    addAndMakeVisible(mixerGui.panel);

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

    addPanel.addKnobAt(freqKnob, 74.0f, 79.0f);
    addPanel.addKnobAt(partialsKnob, 184.0f, 79.0f);
    addPanel.addKnobAt(fineKnob, 38.0f, 168.0f);
    addPanel.addKnobAt(widthKnob, 92.0f, 168.0f);
    addPanel.addKnobAt(oskKnob, 145.0f, 168.0f);
    addPanel.addKnobAt(eskKnob, 197.0f, 168.0f);
    addPanel.addKnobAt(ampKnob, 38.0f, 231.0f);
    addPanel.addKnobAt(decayKnob, 92.0f, 231.0f);
    addPanel.addKnobAt(balanceKnob, 145.0f, 231.0f);
    addPanel.addKnobAt(filterKnob, 197.0f, 231.0f);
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
    setSize(1150, 1000);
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
    g.drawText("ADDITATOR + FM-OP + SINE + SURGE XT VCF", 0, 8, getWidth() - 18, 28, juce::Justification::centredRight, false);
}

void SineWaveAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(14);
    area.removeFromTop(34);
    auto mixerBounds = area.removeFromBottom(270);
    area.removeFromBottom(8);
    std::array<RackModulePanel*, 4> modules{{
        &addPanel, &fmGui.panel, &sineGui.panel, &vcfGui.panel
    }};
    const float baseScale = area.getHeight() / RackModulePanel::rackModuleHeight;
    constexpr float moduleGap = 4.0f;
    const float maxRowWidth = area.getWidth() / baseScale;

    std::vector<std::vector<RackModulePanel*>> rows(1);
    float rowWidth = 0.0f;
    for (auto* module : modules)
    {
        const float width = module->getWidthHp() * RackModulePanel::rackWidthPerHp;
        const float nextWidth = rowWidth + (rows.back().empty() ? 0.0f : moduleGap) + width;
        if (!rows.back().empty() && nextWidth > maxRowWidth)
        {
            rows.emplace_back();
            rowWidth = 0.0f;
        }

        rowWidth += (rows.back().empty() ? 0.0f : moduleGap) + width;
        rows.back().push_back(module);
    }

    const float rowGap = 12.0f;
    const float scale = juce::jmin(
        baseScale,
        area.getHeight() /
            (rows.size() * RackModulePanel::rackModuleHeight + (rows.size() - 1) * rowGap));
    const float rowHeight = RackModulePanel::rackModuleHeight * scale;
    float y = area.getY() + (area.getHeight() - rows.size() * rowHeight
        - (rows.size() - 1) * rowGap * scale) * 0.5f;

    for (const auto& row : rows)
    {
        float totalWidth = 0.0f;
        for (auto* module : row)
            totalWidth += module->getWidthHp() * RackModulePanel::rackWidthPerHp * scale;
        totalWidth += (row.size() - 1) * moduleGap * scale;

        float x = area.getX() + (area.getWidth() - totalWidth) * 0.5f;
        for (auto* module : row)
        {
            const int width = juce::roundToInt(
                module->getWidthHp() * RackModulePanel::rackWidthPerHp * scale);
            module->setBounds(juce::roundToInt(x), juce::roundToInt(y),
                              width, juce::roundToInt(rowHeight));
            x += width + moduleGap * scale;
        }
        y += (RackModulePanel::rackModuleHeight + rowGap) * scale;
    }

    mixerGui.panel.setBounds(mixerBounds);
}
