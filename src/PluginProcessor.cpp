#include "PluginProcessor.h"
#include "PluginEditor.h"

SineWaveAudioProcessor::SineWaveAudioProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "Parameters", createParameterLayout()) {
    // Inizializza il canale 0 del motore VCV per evitare crash da puntatore nullo (_engines[0])
    additator.addChannel(0);
}

SineWaveAudioProcessor::~SineWaveAudioProcessor() {}

juce::AudioProcessorValueTreeState::ParameterLayout SineWaveAudioProcessor::createParameterLayout() {
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;
    
    // Parametri principali esposti al VST (collegheremo qui la tua grafica)
    params.push_back(std::make_unique<juce::AudioParameterFloat>("FREQ", "Frequency", -3.0f, 3.0f, 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterInt>("PARTIALS", "Partials", 1, 16, 8));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("DECAY", "Decay", -1.0f, 1.0f, 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("BALANCE", "Odd/Even Balance", -1.0f, 1.0f, 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("GAIN", "Master Gain", 0.0f, 1.0f, 0.7f));

    return { params.begin(), params.end() };
}

void SineWaveAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock) {
    VcvEngineContext::setSampleRate((float)sampleRate);
    additator.onSampleRateChange();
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
    float partials = *apvts.getRawParameterValue("PARTIALS");
    float decay = *apvts.getRawParameterValue("DECAY");
    float balance = *apvts.getRawParameterValue("BALANCE");
    float masterGain = *apvts.getRawParameterValue("GAIN");

    additator.params[bogaudio::Additator::FREQUENCY_PARAM].setValue(freqOffset);
    additator.params[bogaudio::Additator::PARTIALS_PARAM].setValue(partials);
    additator.params[bogaudio::Additator::DECAY_PARAM].setValue(decay);
    additator.params[bogaudio::Additator::BALANCE_PARAM].setValue(balance);

    // Invia il voltaggio 1V/Oct all'ingresso PITCH di Additator
    additator.inputs[bogaudio::Additator::PITCH_INPUT].setVoltage(currentPitchVoltage, true);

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
        float outSample = (additator.outputs[bogaudio::Additator::AUDIO_OUTPUT].getVoltage() / 5.0f);
        outSample *= (gateOpen ? masterGain : 0.0f);

        leftChannel[i] = outSample;
        if (rightChannel) rightChannel[i] = outSample;
    }
}

juce::AudioProcessorEditor* SineWaveAudioProcessor::createEditor() {
    return new SineWaveAudioProcessorEditor(*this);
}

void SineWaveAudioProcessor::getStateInformation(juce::MemoryBlock& destData) {}
void SineWaveAudioProcessor::setStateInformation(const void* data, int sizeInBytes) {}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new SineWaveAudioProcessor();
}
