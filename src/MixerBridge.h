#pragma once

#include <JuceHeader.h>
#include <array>
#include "vcvhost/VcvHost.h"

// Mixer Surge XT originale: parametri, intervalli e valori iniziali vengono dal modulo.
struct MixerBridge {
    std::unique_ptr<vcvhost::Module> module = vcvhost::createModule("SurgeXT-Mixer");

    static juce::String modulationId(int parameter, int modulator) {
        return "MIX_MOD_" + juce::String(parameter) + "_" + juce::String(modulator + 1);
    }

    // id del plugin per i parametri base del modulo, nell'ordine dell'enum originale
    static constexpr std::array<const char*, 8> baseIds{{
        "MIX_ADD_GAIN", "MIX_FMOP_GAIN", "MIX_SINE_GAIN", "MIX_NOISE_GAIN",
        "MIX_RM_1X2_GAIN", "MIX_RM_2X3_GAIN", "MIX_NOISE_COLOR", "GAIN"
    }};

    static void addParams(std::vector<std::unique_ptr<juce::RangedAudioParameter>>& params) {
        const auto m = vcvhost::createModule("SurgeXT-Mixer");
        const auto& ids = vcvhost::surgeIds();
        for (const auto& c : m->controls()) {
            juce::String id;
            if (c.paramId < ids.mixerParams) id = baseIds[(size_t) c.paramId];
            else if (c.paramId >= ids.mixerOsc1Mute && c.paramId < ids.mixerOsc1Mute + 6)
                id = "MIX_MUTE_" + juce::String(c.paramId - ids.mixerOsc1Mute + 1);
            else if (c.paramId >= ids.mixerOsc1Solo && c.paramId < ids.mixerOsc1Solo + 6)
                id = "MIX_SOLO_" + juce::String(c.paramId - ids.mixerOsc1Solo + 1);
            else if (c.paramId >= ids.mixerModParam0) {
                const int k = c.paramId - ids.mixerModParam0;
                id = modulationId(k / ids.mixerModInputs, k % ids.mixerModInputs);
            }
            if (id.isEmpty()) continue;
            const auto name = juce::String(c.name);
            const bool toggle = c.minValue == 0.0f && c.maxValue == 1.0f && id.startsWith("MIX_") &&
                                (id.startsWith("MIX_MUTE_") || id.startsWith("MIX_SOLO_"));
            if (toggle) params.push_back(std::make_unique<juce::AudioParameterBool>(id, name, c.defaultValue > 0.5f));
            else params.push_back(std::make_unique<juce::AudioParameterFloat>(id, name, c.minValue, c.maxValue, c.defaultValue));
        }
    }

    void prepare(float sampleRate) { module->setSampleRate(sampleRate); }

    void syncParameters(juce::AudioProcessorValueTreeState& apvts) {
        const auto& ids = vcvhost::surgeIds();
        if (cache.empty()) {
            for (const auto& c : module->controls()) {
                juce::String id;
                if (c.paramId < ids.mixerParams) id = baseIds[(size_t) c.paramId];
                else if (c.paramId >= ids.mixerOsc1Mute && c.paramId < ids.mixerOsc1Mute + 6)
                    id = "MIX_MUTE_" + juce::String(c.paramId - ids.mixerOsc1Mute + 1);
                else if (c.paramId >= ids.mixerOsc1Solo && c.paramId < ids.mixerOsc1Solo + 6)
                    id = "MIX_SOLO_" + juce::String(c.paramId - ids.mixerOsc1Solo + 1);
                else if (c.paramId >= ids.mixerModParam0) {
                    const int k = c.paramId - ids.mixerModParam0;
                    id = modulationId(k / ids.mixerModInputs, k % ids.mixerModInputs);
                }
                if (id.isNotEmpty()) cache.push_back({ c.paramId, apvts.getRawParameterValue(id) });
            }
        }
        for (const auto& p : cache)
            module->setParam(p.first, p.second->load());
    }

    // volt VCV in ingresso, volt VCV in uscita
    void process(float additator, float fmOp, float sine, float& outputLeft, float& outputRight) {
        const auto& ids = vcvhost::surgeIds();
        const float sources[3] = { additator, fmOp, sine };
        for (int i = 0; i < 3; ++i) {
            module->setInput(ids.mixerInL[i], sources[i], true);
            module->setInput(ids.mixerInR[i], sources[i], true);
        }
        module->process();
        outputLeft = module->output(ids.mixerOutL);
        outputRight = module->output(ids.mixerOutR);
    }

private:
    std::vector<std::pair<int, std::atomic<float>*>> cache;
};
