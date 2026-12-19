#include "PluginProcessor.h"
#include "PluginEditor.h"

SineWaveAudioProcessorEditor::SineWaveAudioProcessorEditor(SineWaveAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p) {
    setSize(600, 400);
}

SineWaveAudioProcessorEditor::~SineWaveAudioProcessorEditor() {}

void SineWaveAudioProcessorEditor::paint(juce::Graphics& g) {
    g.fillAll(juce::Colours::black);
    g.setColour(juce::Colours::white);
    g.setFont(20.0f);
    g.drawFittedText("Sine-Wave VST (Bogaudio Additator Engine)", getLocalBounds(), juce::Justification::centred, 1);
}

void SineWaveAudioProcessorEditor::resized() {}
