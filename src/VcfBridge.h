#pragma once

#include <JuceHeader.h>
#include "wrapper/RackHelpersCompatibility.hpp"
#include "modules/surge/VCF.h"

struct VcfBridge {
    using Module = sst::surgext_rack::vcf::VCF;
    enum class Mode { Bypass, Lowpass, Highpass, Bandpass, Notch };

    Module module;

    static const juce::StringArray& filterModels() {
        static const juce::StringArray names = [] {
            juce::StringArray result;
            for (int i = 0; i < sst::filters::num_filter_types; ++i)
                result.add(sst::filters::filter_type_names[i]);
            return result;
        }();
        return names;
    }

    static std::vector<juce::String> subtypeNames(int model) {
        const auto selectedModel = juce::jlimit(0, sst::filters::num_filter_types - 1, model);
        std::vector<juce::String> names;
        for (int subtype = 0; subtype < sst::filters::fut_subcount[selectedModel]; ++subtype)
            names.emplace_back(Module::subtypeLabel(selectedModel, subtype));
        return names;
    }

    static int defaultSubtypeForModel(int model) {
        if (model == sst::filters::fut_obxd_4pole || model == sst::filters::fut_lpmoog)
            return 3;
        if (model == sst::filters::fut_comb_pos || model == sst::filters::fut_comb_neg)
            return 1;
        return 0;
    }

    static void addParams(std::vector<std::unique_ptr<juce::RangedAudioParameter>>& params) {
        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            "VCF_FREQUENCY", "Frequency", -4.0f, 6.0f, 0.0f));
        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            "VCF_RESONANCE", "Resonance", 0.0f, 1.0f, std::sqrt(2.0f) * 0.5f));
        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            "VCF_IN_GAIN", "Pre-Filter Gain", 0.0f, 2.0f, 1.0f));
        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            "VCF_MIX", "Mix", 0.0f, 1.0f, 1.0f));
        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            "VCF_OUT_GAIN", "Gain", 0.0f, 2.0f, 1.0f));

        constexpr std::array<const char*, 5> targets{{
            "Frequency", "Resonance", "Pre-Filter Gain", "Mix", "Gain"
        }};
        for (int parameter = 0; parameter < Module::n_vcf_params; ++parameter) {
            for (int modulator = 0; modulator < Module::n_mod_inputs; ++modulator) {
                params.push_back(std::make_unique<juce::AudioParameterFloat>(
                    modulationId(parameter, modulator),
                    juce::String("Mod ") + juce::String(modulator + 1) + " to " +
                        targets[static_cast<size_t>(parameter)],
                    -1.0f, 1.0f, 0.0f));
            }
        }

        params.push_back(std::make_unique<juce::AudioParameterChoice>(
            "VCF_MODEL", "Filter Model", filterModels(), sst::filters::fut_obxd_4pole));
        int maxSubtype = 0;
        for (const auto count : sst::filters::fut_subcount)
            maxSubtype = std::max(maxSubtype, count);
        params.push_back(std::make_unique<juce::AudioParameterInt>(
            "VCF_SUBTYPE", "Filter Subtype", 0, maxSubtype, 3));
        params.push_back(std::make_unique<juce::AudioParameterInt>(
            "VCF_DISPLAY_CHANNEL", "VCF display channel", 0, MAX_POLY - 1, 0));
    }

    static juce::String modulationId(int parameter, int modulator) {
        return "VCF_MOD_" + juce::String(parameter) + "_" + juce::String(modulator + 1);
    }

    void prepare() {
        module.onSampleRateChange();
    }

    void sync(juce::AudioProcessorValueTreeState& apvts) {
        constexpr std::array<const char*, 5> baseIds{{
            "VCF_FREQUENCY", "VCF_RESONANCE", "VCF_IN_GAIN", "VCF_MIX", "VCF_OUT_GAIN"
        }};
        for (int parameter = 0; parameter < Module::n_vcf_params; ++parameter)
            module.params[static_cast<std::size_t>(parameter)].setValue(
                apvts.getRawParameterValue(baseIds[static_cast<size_t>(parameter)])->load());

        for (int parameter = 0; parameter < Module::n_vcf_params; ++parameter) {
            for (int modulator = 0; modulator < Module::n_mod_inputs; ++modulator) {
                const auto paramId = Module::VCF_MOD_PARAM_0 +
                                     parameter * Module::n_mod_inputs + modulator;
                module.params[static_cast<std::size_t>(paramId)].setValue(
                    apvts.getRawParameterValue(modulationId(parameter, modulator))->load());
            }
        }

        module.params[static_cast<std::size_t>(Module::VCF_TYPE)].setValue(
            apvts.getRawParameterValue("VCF_MODEL")->load());
        module.params[static_cast<std::size_t>(Module::VCF_SUBTYPE)].setValue(
            apvts.getRawParameterValue("VCF_SUBTYPE")->load());
        module.displayPolyChannel.store(
            juce::roundToInt(apvts.getRawParameterValue("VCF_DISPLAY_CHANNEL")->load()));
    }

    void processSample(const rack::engine::Module::ProcessArgs& args,
                       float inputLeft, float inputRight,
                       float& outputLeft, float& outputRight) {
        module.inputs[Module::INPUT_L].setVoltage(inputLeft);
        module.inputs[Module::INPUT_R].setVoltage(inputRight);
        module.process(args);
        outputLeft = module.outputs[Module::OUTPUT_L].getVoltage() / 5.0f;
        outputRight = module.outputs[Module::OUTPUT_R].getVoltage() / 5.0f;
    }

    static juce::String modelName(int model) {
        return filterModels()[juce::jlimit(0, filterModels().size() - 1, model)];
    }
};
