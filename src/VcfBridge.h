#pragma once

#include <JuceHeader.h>
#include <sst/filters/FilterConfiguration.h>
#include "vcvhost/VcvHost.h"

struct VcfBridge {
    enum class Mode { Bypass, Lowpass, Highpass, Bandpass, Notch };
    static constexpr int MAX_POLY = 16;

    std::unique_ptr<vcvhost::Module> module = vcvhost::createModule("SurgeXT-VCF");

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
            names.emplace_back(vcvhost::vcfSubtypeLabel(selectedModel, subtype));
        return names;
    }

    static int defaultSubtypeForModel(int model) {
        if (model == sst::filters::fut_obxd_4pole || model == sst::filters::fut_lpmoog)
            return 3;
        if (model == sst::filters::fut_comb_pos || model == sst::filters::fut_comb_neg)
            return 1;
        return 0;
    }

    static constexpr std::array<const char*, 5> baseIds{{
        "VCF_FREQUENCY", "VCF_RESONANCE", "VCF_IN_GAIN", "VCF_MIX", "VCF_OUT_GAIN"
    }};

    static juce::String modulationId(int parameter, int modulator) {
        return "VCF_MOD_" + juce::String(parameter) + "_" + juce::String(modulator + 1);
    }

    // Parametri, intervalli e valori iniziali del filtro originale
    static void addParams(std::vector<std::unique_ptr<juce::RangedAudioParameter>>& params) {
        const auto m = vcvhost::createModule("SurgeXT-VCF");
        const auto& ids = vcvhost::surgeIds();
        for (const auto& c : m->controls()) {
            const auto name = juce::String(c.name);
            if (c.paramId < ids.vcfParams)
                params.push_back(std::make_unique<juce::AudioParameterFloat>(
                    baseIds[(size_t) c.paramId], name, c.minValue, c.maxValue, c.defaultValue));
            else if (c.paramId >= ids.vcfModParam0 && c.paramId < ids.vcfType) {
                const int k = c.paramId - ids.vcfModParam0;
                params.push_back(std::make_unique<juce::AudioParameterFloat>(
                    modulationId(k / ids.vcfModInputs, k % ids.vcfModInputs), name,
                    c.minValue, c.maxValue, c.defaultValue));
            }
            else if (c.paramId == ids.vcfType)
                params.push_back(std::make_unique<juce::AudioParameterChoice>(
                    "VCF_MODEL", "Filter Model", filterModels(), (int) c.defaultValue));
            else if (c.paramId == ids.vcfSubtype)
                params.push_back(std::make_unique<juce::AudioParameterInt>(
                    "VCF_SUBTYPE", "Filter Subtype", (int) c.minValue, (int) c.maxValue, (int) c.defaultValue));
        }
        params.push_back(std::make_unique<juce::AudioParameterInt>(
            "VCF_DISPLAY_CHANNEL", "VCF display channel", 0, MAX_POLY - 1, 0));
    }

    void prepare(float sampleRate) { module->setSampleRate(sampleRate); }

    void sync(juce::AudioProcessorValueTreeState& apvts) {
        const auto& ids = vcvhost::surgeIds();
        if (cache.empty()) {
            for (const auto& c : module->controls()) {
                juce::String id;
                if (c.paramId < ids.vcfParams) id = baseIds[(size_t) c.paramId];
                else if (c.paramId >= ids.vcfModParam0 && c.paramId < ids.vcfType) {
                    const int k = c.paramId - ids.vcfModParam0;
                    id = modulationId(k / ids.vcfModInputs, k % ids.vcfModInputs);
                }
                else if (c.paramId == ids.vcfType) id = "VCF_MODEL";
                else if (c.paramId == ids.vcfSubtype) id = "VCF_SUBTYPE";
                if (id.isNotEmpty()) cache.push_back({ c.paramId, apvts.getRawParameterValue(id) });
            }
            displayChannel = apvts.getRawParameterValue("VCF_DISPLAY_CHANNEL");
        }
        for (const auto& p : cache)
            module->setParam(p.first, p.second->load());
        module->setDisplayChannel(juce::roundToInt(displayChannel->load()));
    }

    // volt VCV in ingresso; uscita in valori del plugin (5 V = 0 dBFS)
    void processSample(float inputLeft, float inputRight, float& outputLeft, float& outputRight) {
        const auto& ids = vcvhost::surgeIds();
        module->setInput(ids.vcfInL, inputLeft, true);
        module->setInput(ids.vcfInR, inputRight, true);
        module->process();
        outputLeft = module->output(ids.vcfOutL) / 5.0f;
        outputRight = module->output(ids.vcfOutR) / 5.0f;
    }

    static juce::String modelName(int model) {
        return filterModels()[juce::jlimit(0, filterModels().size() - 1, model)];
    }

private:
    std::vector<std::pair<int, std::atomic<float>*>> cache;
    std::atomic<float>* displayChannel = nullptr;
};
