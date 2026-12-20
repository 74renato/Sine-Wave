#pragma once

#include <JuceHeader.h>
#include <array>
#include "wrapper/RackHelpersCompatibility.hpp"
#include "modules/surge/Mixer.h"

struct MixerBridge {
    using Module = sst::surgext_rack::mixer::Mixer;

    Module module;

    static juce::String modulationId(int parameter, int modulator) {
        return "MIX_MOD_" + juce::String(parameter) + "_" + juce::String(modulator + 1);
    }

    static void addParams(std::vector<std::unique_ptr<juce::RangedAudioParameter>>& params) {
        constexpr std::array<const char*, 6> ids{{
            "MIX_ADD_GAIN", "MIX_FMOP_GAIN", "MIX_SINE_GAIN", "MIX_NOISE_GAIN",
            "MIX_RM_1X2_GAIN", "MIX_RM_2X3_GAIN"
        }};
        constexpr std::array<const char*, 6> names{{
            "Input 1 Level", "Input 2 Level", "Input 3 Level", "Noise Level",
            "RingMod 1x2 Level", "RingMod 2x3 Level"
        }};
        for (size_t i = 0; i < ids.size(); ++i) {
            const float defaultValue = i == 0 ? 1.0f : 0.0f;
            params.push_back(std::make_unique<juce::AudioParameterFloat>(
                ids[i], names[i], 0.0f, 1.0f, defaultValue));
        }

        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            "MIX_NOISE_COLOR", "Noise Color", -1.0f, 1.0f, 0.0f));
        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            "GAIN", "Master Gain", 0.0f, 1.0f, 1.0f));

        for (int channel = 0; channel < 6; ++channel) {
            const auto suffix = juce::String(channel + 1);
            params.push_back(std::make_unique<juce::AudioParameterBool>(
                "MIX_MUTE_" + suffix, "Input " + suffix + " Mute", channel >= 3));
            params.push_back(std::make_unique<juce::AudioParameterBool>(
                "MIX_SOLO_" + suffix, "Input " + suffix + " Solo", false));
        }

        constexpr std::array<const char*, 8> targets{{
            "Input 1 Level", "Input 2 Level", "Input 3 Level", "Noise Level",
            "RingMod 1x2 Level", "RingMod 2x3 Level", "Noise Color", "Master Gain"
        }};
        for (int parameter = 0; parameter < Module::n_mixer_params; ++parameter) {
            for (int modulator = 0; modulator < Module::n_mod_inputs; ++modulator) {
                params.push_back(std::make_unique<juce::AudioParameterFloat>(
                    modulationId(parameter, modulator),
                    juce::String("Mod ") + juce::String(modulator + 1) + " to " +
                        targets[static_cast<size_t>(parameter)],
                    -1.0f, 1.0f, 0.0f));
            }
        }
    }

    void syncParameters(juce::AudioProcessorValueTreeState& apvts) {
        constexpr std::array<const char*, 8> baseIds{{
            "MIX_ADD_GAIN", "MIX_FMOP_GAIN", "MIX_SINE_GAIN", "MIX_NOISE_GAIN",
            "MIX_RM_1X2_GAIN", "MIX_RM_2X3_GAIN", "MIX_NOISE_COLOR", "GAIN"
        }};
        for (int parameter = 0; parameter < Module::n_mixer_params; ++parameter)
            module.params[static_cast<std::size_t>(parameter)].setValue(
                apvts.getRawParameterValue(baseIds[static_cast<size_t>(parameter)])->load());

        for (int channel = 0; channel < 6; ++channel) {
            const auto suffix = juce::String(channel + 1);
            module.params[static_cast<std::size_t>(Module::OSC1_MUTE + channel)].setValue(
                apvts.getRawParameterValue("MIX_MUTE_" + suffix)->load());
            module.params[static_cast<std::size_t>(Module::OSC1_SOLO + channel)].setValue(
                apvts.getRawParameterValue("MIX_SOLO_" + suffix)->load());
        }

        for (int parameter = 0; parameter < Module::n_mixer_params; ++parameter) {
            for (int modulator = 0; modulator < Module::n_mod_inputs; ++modulator) {
                const auto paramId = Module::MIXER_MOD_PARAM_0 +
                                     parameter * Module::n_mod_inputs + modulator;
                module.params[static_cast<std::size_t>(paramId)].setValue(
                    apvts.getRawParameterValue(modulationId(parameter, modulator))->load());
            }
        }
    }

    void process(const rack::engine::Module::ProcessArgs& args,
                 float additator, float fmOp, float sine,
                 float& outputLeft, float& outputRight) {
        constexpr std::array<int, 3> leftInputs{{
            Module::INPUT_OSC1_L, Module::INPUT_OSC2_L, Module::INPUT_OSC3_L
        }};
        constexpr std::array<int, 3> rightInputs{{
            Module::INPUT_OSC1_R, Module::INPUT_OSC2_R, Module::INPUT_OSC3_R
        }};
        const std::array<float, 3> sources{{additator, fmOp, sine}};
        for (size_t i = 0; i < sources.size(); ++i) {
            module.inputs[static_cast<std::size_t>(leftInputs[i])].setVoltage(sources[i]);
            module.inputs[static_cast<std::size_t>(rightInputs[i])].setVoltage(sources[i]);
        }

        module.process(args);
        outputLeft = module.outputs[static_cast<std::size_t>(Module::OUTPUT_L)].getVoltage();
        outputRight = module.outputs[static_cast<std::size_t>(Module::OUTPUT_R)].getVoltage();
    }
};
