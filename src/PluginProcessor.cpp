#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <array>

SineWaveAudioProcessor::SineWaveAudioProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "Parameters", createParameterLayout()) {}

SineWaveAudioProcessor::~SineWaveAudioProcessor()
{
    mixer.module.onRemove();
    vcf.module.onRemove();
}

juce::AudioProcessorValueTreeState::ParameterLayout SineWaveAudioProcessor::createParameterLayout() {
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    ModuleRack::addParams(params);
    MixerBridge::addParams(params);
    VcfBridge::addParams(params);
    return { params.begin(), params.end() };
}

void SineWaveAudioProcessor::prepareToPlay(double sampleRate, int) {
    VcvEngineContext::setSampleRate((float)sampleRate);
    modules.setSampleRate((float)sampleRate);
    mixer.module.onSampleRateChange();
    vcf.prepare();
}

void SineWaveAudioProcessor::releaseResources() {}

void SineWaveAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages) {
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();

    // 1. Leggi note MIDI e converti in standard VCV Rack 1V/Oct (C4 = MIDI 60 = 0V)
    for (const auto metadata : midiMessages) {
        auto msg = metadata.getMessage();
        if (msg.isNoteOn()) {
            currentPitchVoltage = (msg.getNoteNumber() - 60) / 12.0f;
            gateOpen = true;
        } else if (msg.isNoteOff()) {
            gateOpen = false;
        }
    }

    // 2. Parametri
    mixer.syncParameters(apvts);
    vcf.sync(apvts);
    modules.sync(apvts, currentPitchVoltage, gateOpen);

    Module::ProcessArgs args;
    args.sampleRate = (float)getSampleRate();
    args.sampleTime = 1.0f / args.sampleRate;

    auto* leftChannel = buffer.getWritePointer(0);
    auto* rightChannel = buffer.getNumChannels() > 1 ? buffer.getWritePointer(1) : nullptr;

    // 3. Processa campione per campione chiamando il motore DSP di Additator
    for (int i = 0; i < buffer.getNumSamples(); ++i) {
        args.frame = sampleFrame++;

        // volt VCV: canali 1-3 al mixer, moduli aggiunti sommati alla sua uscita
        const auto v = modules.process();

        float mixedLeft = 0.0f;
        float mixedRight = 0.0f;
        mixer.process(args, v.channel[0], v.channel[1], v.channel[2], mixedLeft, mixedRight);
        mixedLeft += v.extra;
        mixedRight += v.extra;
        float filteredLeft = 0.0f;
        float filteredRight = 0.0f;
        vcf.processSample(args, mixedLeft, mixedRight, filteredLeft, filteredRight);
        leftChannel[i] = filteredLeft;
        if (rightChannel)
            rightChannel[i] = filteredRight;
    }
}

juce::AudioProcessorEditor* SineWaveAudioProcessor::createEditor() {
    return new SineWaveAudioProcessorEditor(*this);
}

void SineWaveAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    if (auto state = apvts.copyState(); state.isValid())
    {
        modules.saveData(state);
        if (auto xml = state.createXml())
            copyXmlToBinary(*xml, destData);
    }
}

void SineWaveAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary(data, sizeInBytes))
        if (xml->hasTagName(apvts.state.getType()))
        {
            auto state = juce::ValueTree::fromXml(*xml);
            if (!state.getChildWithProperty("id", "MIX_NOISE_GAIN").isValid())
            {
                auto masterGain = state.getChildWithProperty("id", "GAIN");
                if (masterGain.isValid())
                {
                    const float oldValue = masterGain.getProperty("value", 0.7f);
                    masterGain.setProperty(
                        "value", std::cbrt(juce::jlimit(0.0f, 1.0f, oldValue)), nullptr);
                }
            }
            modules.loadData(state);
            apvts.replaceState(state);
        }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new SineWaveAudioProcessor();
}
