#include "VcvHost.h"
#include "RegistryIncludes.inc"
#include <cstdlib>

rack::Plugin* pluginInstance = nullptr;

// Le skin di Bogaudio riguardano solo gli SVG: qui non servono.
Skins& Skins::skins() { static Skins s; return s; }
bool Skins::validKey(const std::string&) const { return false; }
const char* Skins::skinCssValue(const std::string&, const std::string&) const { return nullptr; }
NVGcolor Skins::cssColorToNVGColor(const char*, const NVGcolor& c) { return c; }
void Skins::setDefaultSkin(std::string) {}
void Skins::registerDefaultSkinChangeListener(DefaultSkinChangeListener*) {}
void Skins::deregisterDefaultSkinChangeListener(DefaultSkinChangeListener*) {}

namespace vcvhost {
namespace {

std::vector<MenuEntry> readMenu(rack::ui::Menu& menu) {
    std::vector<MenuEntry> result;
    for (auto* child : menu.children) {
        auto* item = dynamic_cast<rack::ui::MenuItem*>(child);
        if (!item) continue;
        item->step();
        MenuEntry entry;
        entry.label = item->text;
        std::shared_ptr<rack::ui::Menu> sub(item->createChildMenu());
        if (sub) {
            entry.children = readMenu(*sub);
        } else {
            entry.checked = !item->rightText.empty();
            auto set = dynamic_cast<bogaudio::OptionMenuItem*>(item);
            if (set) entry.action = set->_set;
        }
        result.push_back(std::move(entry));
    }
    return result;
}

class Host : public Module {
public:
    explicit Host(rack::Model* model)
        : module(model->createModule()), widget(model->createModuleWidget(module.get())) {
        for (auto* w : widget->paramWidgets) {
            auto* q = w->getParamQuantity();
            const bool button = dynamic_cast<rack::app::SvgKnob*>(w) == nullptr;
            list.push_back({ w->paramId, w->box.pos.x, w->box.pos.y, w->box.size.x, w->box.size.y,
                             button, q->minValue, q->maxValue, q->defaultValue, q->name });
        }
        for (auto* child : widget->children)
            if (auto* l = dynamic_cast<rack::app::ModuleLightWidget*>(child))
                lampList.push_back({ l->firstLightId, l->box.pos.x, l->box.pos.y, l->box.size.x });
        module->onReset();
    }
    ~Host() override { module->onRemove(); }

    int widthHp() const override { return (int) (widget->box.size.x / RACK_GRID_WIDTH); }
    const std::vector<Control>& controls() const override { return list; }
    const std::vector<Lamp>& lamps() const override { return lampList; }
    std::vector<std::string> outputNames() const override {
        auto names = module->outputNames;
        names.resize(module->outputs.size());
        return names;
    }
    float light(int id) const override { return module->lights[id].value; }
    std::vector<std::string> inputNames() const override {
        auto names = module->inputNames;
        names.resize(module->inputs.size());
        return names;
    }
    void setSampleRate(float sr) override {
        APP->engine->sampleRate = sr;
        args.sampleRate = sr;
        args.sampleTime = 1.f / sr;
        module->onSampleRateChange();
    }
    void setParam(int id, float v) override { module->params[id].value = v; }
    void setInput(int id, float volts, bool connected) override {
        module->inputs[id].channels = connected ? 1 : 0;
        module->inputs[id].voltages[0] = connected ? volts : 0.f;
    }
    void process() override {
        for (auto& out : module->outputs)
            if (out.channels == 0) out.channels = 1; // uscite sempre collegate
        module->process(args);
        ++args.frame;
    }
    float output(int id) const override { return module->outputs[id].getVoltage(); }
    std::vector<MenuEntry> menu() override {
        rack::ui::Menu root;
        static_cast<bogaudio::BGModuleWidget*>(widget.get())->contextMenu(&root);
        return readMenu(root);
    }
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

private:
    std::unique_ptr<rack::engine::Module> module;
    std::unique_ptr<rack::app::ModuleWidget> widget;
    std::vector<Control> list;
    std::vector<Lamp> lampList;
    rack::engine::Module::ProcessArgs args;
};
}

std::unique_ptr<Module> createModule(const std::string& slug) {
    if (slug.rfind("SurgeXT-", 0) == 0) return createSurgeModule(slug);
#include "RegistryEntries.inc"
    return nullptr;
}
}
