// Moduli Surge XT originali (Mixer, Filter) dietro l'interfaccia vcvhost::Module.
#include "VcvHost.h"
#include "Mixer.h"
#include "VCF.h"
#include <cstdlib>
#include <type_traits>

namespace vcvhost {
namespace {
template <typename T>
class SurgeHost : public Module {
public:
    SurgeHost() : module(new T) {
        for (size_t i = 0; i < module->paramQuantities.size(); ++i) {
            auto* q = module->paramQuantities[i];
            if (q) list.push_back({ (int) i, 0.f, 0.f, 0.f, 0.f, false, q->minValue, q->maxValue, q->defaultValue, q->name });
        }
    }
    ~SurgeHost() override { module->onRemove(); }
    int widthHp() const override { return 12; }
    const std::vector<Control>& controls() const override { return list; }
    const std::vector<Lamp>& lamps() const override { return noLamps; }
    float light(int) const override { return 0.f; }
    std::vector<std::string> inputNames() const override { return {}; }
    std::vector<std::string> outputNames() const override { return {}; }
    void setSampleRate(float sr) override {
        APP->engine->sampleRate = sr;
        args.sampleRate = sr;
        args.sampleTime = 1.f / sr;
        module->onSampleRateChange();
    }
    void setParam(int id, float v) override { module->params[id].setValue(v); }
    void setInput(int id, float volts, bool connected) override {
        module->inputs[id].channels = connected ? 1 : 0;
        module->inputs[id].voltages[0] = connected ? volts : 0.f;
    }
    void process() override {
        for (auto& out : module->outputs)
            if (out.channels == 0) out.channels = 1;
        module->process(args);
        ++args.frame;
    }
    float output(int id) const override { return module->outputs[id].getVoltage(); }
    std::vector<MenuEntry> menu() override { return {}; }
    std::string saveData() const override {
        json_t* root = module->dataToJson();
        char* text = json_dumps(root, JSON_COMPACT);
        std::string result = text ? text : "";
        std::free(text);
        json_decref(root);
        return result;
    }
    void loadData(const std::string& data) override {
        if (json_t* root = json_loads(data.c_str(), 0, nullptr)) {
            module->dataFromJson(root);
            json_decref(root);
        }
    }
    void setDisplayChannel(int channel) override {
        if constexpr (std::is_same_v<T, sst::surgext_rack::vcf::VCF>) module->displayPolyChannel = channel;
        else (void) channel;
    }

private:
    std::unique_ptr<T> module;
    std::vector<Control> list;
    std::vector<Lamp> noLamps;
    rack::engine::Module::ProcessArgs args;
};
}

const SurgeIds& surgeIds() {
    using M = sst::surgext_rack::mixer::Mixer;
    using V = sst::surgext_rack::vcf::VCF;
    static const SurgeIds ids = {
        M::n_mixer_params, M::n_mod_inputs, M::OSC1_MUTE, M::OSC1_SOLO, M::MIXER_MOD_PARAM_0,
        { M::INPUT_OSC1_L, M::INPUT_OSC2_L, M::INPUT_OSC3_L }, { M::INPUT_OSC1_R, M::INPUT_OSC2_R, M::INPUT_OSC3_R },
        M::OUTPUT_L, M::OUTPUT_R,
        V::n_vcf_params, V::n_mod_inputs, V::VCF_MOD_PARAM_0, V::VCF_TYPE, V::VCF_SUBTYPE,
        V::INPUT_L, V::INPUT_R, V::OUTPUT_L, V::OUTPUT_R
    };
    return ids;
}

std::string vcfSubtypeLabel(int model, int subtype) {
    return sst::surgext_rack::vcf::VCF::subtypeLabel(model, subtype);
}

std::unique_ptr<Module> createSurgeModule(const std::string& slug) {
    if (slug == "SurgeXT-Mixer") return std::make_unique<SurgeHost<sst::surgext_rack::mixer::Mixer>>();
    if (slug == "SurgeXT-VCF") return std::make_unique<SurgeHost<sst::surgext_rack::vcf::VCF>>();
    return nullptr;
}
}
