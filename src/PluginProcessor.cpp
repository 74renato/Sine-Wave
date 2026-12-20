#include "PluginProcessor.h"
#include "PluginEditor.h"

SineWaveAudioProcessor::SineWaveAudioProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "Parameters", createParameterLayout()) {
    // Inizializza il canale 0 del motore VCV per evitare crash da puntatore nullo (_engines[0])
    additator.addChannel(0);
    sine.init();
}

SineWaveAudioProcessor::~SineWaveAudioProcessor() {}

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
    params.push_back(std::make_unique<juce::AudioParameterFloat>("GAIN", "Master Gain", 0.0f, 1.0f, 0.7f));

    FmOpBridge::addParams(params);
    SineBridge::addParams(params);
    params.push_back(std::make_unique<juce::AudioParameterFloat>("MIX_ADD_GAIN", "Mixer channel 1 Additator", 0.0f, 1.0f, 1.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("MIX_FMOP_GAIN", "Mixer channel 2 FM-OP", 0.0f, 1.0f, 1.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("MIX_SINE_GAIN", "Mixer channel 3 Sine", 0.0f, 1.0f, 1.0f));
    return { params.begin(), params.end() };
}

void SineWaveAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock) {
    VcvEngineContext::setSampleRate((float)sampleRate);
    additator.onSampleRateChange();
    fmop.init();
    fmop.mod.onSampleRateChange();
    sine.mod.onSampleRateChange();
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
    float additatorGain = *apvts.getRawParameterValue("MIX_ADD_GAIN");
    float fmopGain = *apvts.getRawParameterValue("MIX_FMOP_GAIN");
    float sineGain = *apvts.getRawParameterValue("MIX_SINE_GAIN");
    float masterGain = *apvts.getRawParameterValue("GAIN");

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
    fmop.sync(apvts, currentPitchVoltage);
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
        float outSample = (additatorVoltage / 5.0f) * additatorGain;
        outSample += sine.addOutput(args, additatorVoltage) * sineGain;
        fmop.addOutput(args, outSample, fmopGain);
        outSample *= (gateOpen ? masterGain : 0.0f);

        leftChannel[i] = outSample;
        if (rightChannel) rightChannel[i] = outSample;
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
            apvts.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new SineWaveAudioProcessor();
}
