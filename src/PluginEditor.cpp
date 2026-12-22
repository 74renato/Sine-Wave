#include "PluginEditor.h"

SineWaveAudioProcessorEditor::SineWaveAudioProcessorEditor(SineWaveAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    for (int i = 0; i < audioProcessor.modules.size(); ++i)
    {
        auto* gui = moduleGuis.add(new ModuleGui(audioProcessor.apvts, audioProcessor.modules, i));
        addAndMakeVisible(gui);
        rows[0].push_back(gui);
    }
    addAndMakeVisible(mixer);
    addAndMakeVisible(filter);
    rows[1] = { &mixer, &filter };

    const float width = juce::jmax(rowWidth(0), rowWidth(1));
    setResizable(true, true);
    getConstrainer()->setFixedAspectRatio(width / 760.0);
    setResizeLimits(juce::roundToInt(width * 0.8f), 608, juce::roundToInt(width * 2.5f), 1900);
    setSize(juce::roundToInt(width * 1.2f), 912);
}

float SineWaveAudioProcessorEditor::rowWidth(int row) const
{
    float w = 0.0f;
    for (auto* view : rows[(size_t) row])
        w += view->widthUnits;
    return w;
}

void SineWaveAudioProcessorEditor::paint(juce::Graphics& g) { g.fillAll(juce::Colour(0xff151515)); }

void SineWaveAudioProcessorEditor::resized()
{
    const float width = juce::jmax(rowWidth(0), rowWidth(1));
    const float scale = juce::jmin((float) getWidth() / width, (float) getHeight() / 760.0f);
    for (int row = 0; row < 2; ++row)
    {
        float x = (width - rowWidth(row)) * 0.5f;
        for (auto* view : rows[(size_t) row])
        {
            view->setTransform(juce::AffineTransform::translation(x, 380.0f * (float) row).scaled(scale));
            x += view->widthUnits;
        }
    }
}
