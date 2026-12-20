#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <array>

SineWaveAudioProcessor::SineWaveAudioProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "Parameters", createParameterLayout()) {}

SineWaveAudioProcessor::~SineWaveAudioProcessor()
{
    additator.onRemove();
    fmop.mod.onRemove();
    sine.mod.onRemove();
    mixer.module.onRemove();
    vcf.module.onRemove();
}

juce::AudioProcessorValueTreeState::ParameterLayout SineWaveAudioProcessor::createParameterLayout() {
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;
    
    // Parametri principali esposti al VST (collegheremo qui la tua grafica)
        // Tutti i parametri del modulo Bogaudio Additator (range/default fedeli al modulo)
    params.push_back(std::make_unique<juce::AudioParameterFloat>("FREQ", "Frequency", -3.0f, 6.0f, 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterInt>("PARTIALS", "Partials", 1, 100, 20));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("FINE", "Fine", -1.0f, 1.0f, 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("WIDTH", "Width", 0.0f, 2.0f, 1.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("OSK", "Odd Skew", -0.99f, 0.99f, 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("ESK", "Even Skew", -0.99f, 0.99f, 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("AMP", "Amp Norm", 1.0f, 5.0f, 3.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("DECAY", "Decay", -1.0f, 3.0f, 1.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("BALANCE", "Odd/Even Balance", -1.0f, 1.0f, 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("FILTER", "Filter", 0.1f, 1.9f, 1.0f));
    params.push_back(std::make_unique<juce::AudioParameterBool>("PHASE", "Phase Cosine", false));
    FmOpBridge::addParams(params);
    SineBridge::addParams(params);
    MixerBridge::addParams(params);
    VcfBridge::addParams(params);
    return { params.begin(), params.end() };
}

void SineWaveAudioProcessor::prepareToPlay(double sampleRate, int) {
    VcvEngineContext::setSampleRate((float)sampleRate);
    additator.onSampleRateChange();
    fmop.mod.onSampleRateChange();
    sine.mod.onSampleRateChange();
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

    // 2. Aggiorna i parametri di Additator dalle manopole VST
        float freqOffset = *apvts.getRawParameterValue("FREQ");
    float partials   = *apvts.getRawParameterValue("PARTIALS");
    float fine       = *apvts.getRawParameterValue("FINE");
    float width      = *apvts.getRawParameterValue("WIDTH");
    float osk        = *apvts.getRawParameterValue("OSK");
    float esk        = *apvts.getRawParameterValue("ESK");
    float amp        = *apvts.getRawParameterValue("AMP");
    float decay      = *apvts.getRawParameterValue("DECAY");
    float balance    = *apvts.getRawParameterValue("BALANCE");
    float filter     = *apvts.getRawParameterValue("FILTER");
    bool  cosine     = *apvts.getRawParameterValue("PHASE") >= 0.5f;
    mixer.syncParameters(apvts);
    vcf.sync(apvts);

    additator.params[bogaudio::Additator::FREQUENCY_PARAM].setValue(freqOffset);
    additator.params[bogaudio::Additator::PARTIALS_PARAM].setValue(partials);
    additator.params[bogaudio::Additator::FINE_PARAM].setValue(fine);
    additator.params[bogaudio::Additator::WIDTH_PARAM].setValue(width);
    additator.params[bogaudio::Additator::ODD_SKEW_PARAM].setValue(osk);
    additator.params[bogaudio::Additator::EVEN_SKEW_PARAM].setValue(esk);
    additator.params[bogaudio::Additator::GAIN_PARAM].setValue(amp);
    additator.params[bogaudio::Additator::DECAY_PARAM].setValue(decay);
    additator.params[bogaudio::Additator::BALANCE_PARAM].setValue(balance);
    additator.params[bogaudio::Additator::FILTER_PARAM].setValue(filter);
    additator.params[bogaudio::Additator::PHASE_PARAM].setValue(cosine ? 2.0f : 1.0f);

    // Invia il voltaggio 1V/Oct all'ingresso PITCH di Additator
    additator.inputs[bogaudio::Additator::PITCH_INPUT].setVoltage(currentPitchVoltage);
    fmop.sync(apvts, currentPitchVoltage, gateOpen);
    sine.sync(apvts, currentPitchVoltage, gateOpen);

    Module::ProcessArgs args;
    args.sampleRate = (float)getSampleRate();
    args.sampleTime = 1.0f / args.sampleRate;

    auto* leftChannel = buffer.getWritePointer(0);
    auto* rightChannel = buffer.getNumChannels() > 1 ? buffer.getWritePointer(1) : nullptr;

    // 3. Processa campione per campione chiamando il motore DSP di Additator
    for (int i = 0; i < buffer.getNumSamples(); ++i) {
        args.frame = sampleFrame++;
        additator.process(args);

        // VCV Rack usa +/- 5V per l'audio; dividiamo per 5 per portarlo a +/- 1.0f VST
        const float additatorVoltage = additator.outputs[bogaudio::Additator::AUDIO_OUTPUT].getVoltage();
        float fmopSample = 0.0f;
        fmop.addOutput(args, fmopSample, 1.0f);
        const float sineSample = sine.addOutput(args, additatorVoltage);

        float mixedLeft = 0.0f;
        float mixedRight = 0.0f;
        mixer.process(args, additatorVoltage, fmopSample * 5.0f, sineSample * 5.0f,
                      mixedLeft, mixedRight);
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
        if (auto xml = state.createXml())
            copyXmlToBinary(*xml, destData);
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
            apvts.replaceState(state);
        }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new SineWaveAudioProcessor();
}
