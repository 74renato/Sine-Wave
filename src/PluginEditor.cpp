#include "PluginEditor.h"
#include <array>
#include <vector>

SineWaveAudioProcessorEditor::SineWaveAudioProcessorEditor(SineWaveAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    for (int i = 0; i < audioProcessor.modules.size(); ++i)
    {
        auto* gui = moduleGuis.add(new ModuleGui(audioProcessor.apvts, audioProcessor.modules, i));
        addAndMakeVisible(gui->panel);
    }
    addAndMakeVisible(vcfGui.panel);
    addAndMakeVisible(mixerGui.panel);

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
    g.drawText("BOGAUDIO + SURGE XT", 0, 8, getWidth() - 18, 28, juce::Justification::centredRight, false);
}

void SineWaveAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(14);
    area.removeFromTop(34);
    auto mixerBounds = area.removeFromBottom(270);
    area.removeFromBottom(8);
    // Additator, FM-OP, Sine, VCF, poi i moduli aggiunti
    std::vector<RackModulePanel*> modules;
    for (auto* gui : moduleGuis)
        modules.push_back(&gui->panel);
    modules.insert(modules.begin() + juce::jmin(3, (int) modules.size()), &vcfGui.panel);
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
