// Simulazione minima di VCV Rack per compilare i sorgenti originali senza modificarli.
// Compilata solo nella libreria vcv_original (namespace rinominati da CMake).
#pragma once
#include <jansson.h>
#include <algorithm>
#include <cassert>
#include <filesystem>
#include <cstdarg>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

struct NVGcontext {};
struct NVGcolor { float r = 0, g = 0, b = 0, a = 0; };
inline NVGcolor nvgRGBA(int r, int g, int b, int a) { return { r / 255.f, g / 255.f, b / 255.f, a / 255.f }; }
template <typename... A> void nvgSave(A...) {}
template <typename... A> void nvgRestore(A...) {}
template <typename... A> void nvgTranslate(A...) {}
template <typename... A> void nvgRotate(A...) {}
template <typename... A> void nvgBeginPath(A...) {}
template <typename... A> void nvgCircle(A...) {}
template <typename... A> void nvgRect(A...) {}
template <typename... A> void nvgRoundedRect(A...) {}
template <typename... A> void nvgFill(A...) {}
template <typename... A> void nvgStroke(A...) {}
template <typename... A> void nvgFillColor(A...) {}
template <typename... A> void nvgStrokeColor(A...) {}
template <typename... A> void nvgStrokeWidth(A...) {}
#define GLFW_PRESS 1
#define GLFW_MOUSE_BUTTON_RIGHT 1
#define RACK_MOD_MASK 0

#define PORT_MAX_CHANNELS 16
#define RACK_GRID_WIDTH 15.f
#define RACK_GRID_HEIGHT 380.f

#include <simd/Vector.hpp>
namespace rack {
namespace math {
inline float clamp(float x, float a = 0.f, float b = 1.f) { return std::max(a, std::min(x, b)); }
struct Vec {
    float x = 0, y = 0;
    Vec() = default;
    Vec(float x, float y) : x(x), y(y) {}
    Vec div(float s) const { return { x / s, y / s }; }
    Vec minus(Vec o) const { return { x - o.x, y - o.y }; }
    float norm() const { return std::hypot(x, y); }
};
struct Rect { Vec pos, size; };
}
using namespace math;

namespace engine {
struct Module;
struct Param {
    float value = 0.f;
    float getValue() const { return value; }
    void setValue(float v) { value = v; }
};
struct ParamQuantity {
    Module* module = nullptr;
    int paramId = 0;
    Param* param = nullptr;
    std::string name, unit;
    float minValue = 0, maxValue = 1, defaultValue = 0;
    float displayBase = 0, displayMultiplier = 1, displayOffset = 0;
    bool snapEnabled = false, randomizeEnabled = true;
    virtual ~ParamQuantity() = default;
    float getValue() { return param ? param->value : defaultValue; }
    void setValue(float v) { if (param) param->value = clamp(v, minValue, maxValue); }
    float getMinValue() { return minValue; }
    float getMaxValue() { return maxValue; }
    virtual float getDisplayValue() { return getValue() * displayMultiplier + displayOffset; }
    virtual void setDisplayValue(float v) { setValue((v - displayOffset) / displayMultiplier); }
    virtual std::string getLabel() { return name; }
    virtual std::string getUnit() { return unit; }
    virtual std::string getString() { return getLabel() + ": " + getDisplayValueString() + getUnit(); }
    virtual std::string getDisplayValueString() { return std::to_string(getDisplayValue()); }
    virtual void setDisplayValueString(std::string s) { setDisplayValue((float) std::atof(s.c_str())); }
    virtual void randomize() {}
    virtual void reset() { setValue(defaultValue); }
    virtual float getDefaultValue() { return defaultValue; }
    virtual float getSmoothValue() { return getValue(); }
    virtual bool isBounded() { return true; }
    virtual float getImmediateValue() { return getValue(); }
};
struct SwitchQuantity : ParamQuantity {
    std::vector<std::string> labels;
    std::string getDisplayValueString() override {
        int i = (int) std::lround(getValue() - minValue);
        return i >= 0 && i < (int) labels.size() ? labels[i] : "";
    }
};
struct Port {
    alignas(16) float voltages[PORT_MAX_CHANNELS] = {};
    int channels = 0;
    float getVoltage(int c = 0) const { return voltages[c]; }
    float getPolyVoltage(int c) const { return channels == 1 ? voltages[0] : voltages[c]; }
    void setVoltage(float v, int c = 0) { voltages[c] = v; }
    float* getVoltages(int firstChannel = 0) { return &voltages[firstChannel]; }
    const float* getVoltages(int firstChannel = 0) const { return &voltages[firstChannel]; }
    void setVoltages(const float* v, int firstChannel = 0) { for (int i = 0; i < 4; ++i) voltages[firstChannel + i] = v[i]; }
    template <typename T> T getVoltageSimd(int firstChannel) const { return T::load(&voltages[firstChannel]); }
    template <typename T> T getPolyVoltageSimd(int firstChannel) const {
        return channels == 1 ? T(voltages[0]) : T::load(&voltages[firstChannel]);
    }
    template <typename T> void setVoltageSimd(T v, int firstChannel) { v.store(&voltages[firstChannel]); }
    float getNormalVoltage(float normal, int c = 0) const { return isConnected() ? getPolyVoltage(c) : normal; }
    float getNormalPolyVoltage(float normal, int c) const { return isConnected() ? getPolyVoltage(c) : normal; }
    void clearVoltages() { for (auto& v : voltages) v = 0.f; }
    int getChannels() const { return channels; }
    bool isMonophonic() const { return channels == 1; }
    bool isPolyphonic() const { return channels > 1; }
    void setChannels(int c) { if (channels > 0) channels = std::max(c, 1); }
    bool isConnected() const { return channels > 0; }
};
using Input = Port;
using Output = Port;
struct Light { float value = 0; void setBrightness(float b) { value = b; } };

struct Module {
    struct ProcessArgs { float sampleRate = 44100.f, sampleTime = 1.f / 44100.f; int64_t frame = 0; };
    std::vector<Param> params;
    std::vector<Input> inputs;
    std::vector<Output> outputs;
    std::vector<Light> lights;
    std::vector<ParamQuantity*> paramQuantities;

    void config(int p, int i, int o, int l = 0) {
        params.resize(p); inputs.resize(i); outputs.resize(o); lights.resize(l); paramQuantities.resize(p);
    }
    template <class Q = ParamQuantity>
    Q* configParam(int id, float mn, float mx, float def, std::string name = "", std::string unit = "",
                   float base = 0.f, float mult = 1.f, float offset = 0.f) {
        auto* q = new Q();
        q->module = this; q->paramId = id; q->param = &params[id];
        q->name = name; q->unit = unit; q->minValue = mn; q->maxValue = mx; q->defaultValue = def;
        q->displayBase = base; q->displayMultiplier = mult; q->displayOffset = offset;
        params[id].value = def;
        delete paramQuantities[id];
        paramQuantities[id] = q;
        return q;
    }
    void configButton(int id, std::string name = "") { configParam(id, 0.f, 1.f, 0.f, name); }
    template <class Q = SwitchQuantity>
    Q* configSwitch(int id, float mn, float mx, float def, std::string name = "", std::vector<std::string> labels = {}) {
        auto* q = configParam<Q>(id, mn, mx, def, name);
        q->labels = labels;
        q->snapEnabled = true;
        return q;
    }
    void configBypass(int, int) {}
    std::vector<std::string> inputNames;
    void configInput(int id, std::string name = "") {
        if ((int) inputNames.size() <= id) inputNames.resize(id + 1);
        inputNames[id] = name;
    }
    std::vector<std::string> outputNames;
    void configOutput(int id, std::string name = "") {
        if ((int) outputNames.size() <= id) outputNames.resize(id + 1);
        outputNames[id] = name;
    }
    void configLight(int, std::string = "") {}
    bool isBypassed() { return false; }
    virtual ~Module() { for (auto* q : paramQuantities) delete q; }
    virtual void process(const ProcessArgs&) {}
    virtual void onReset() {}
    virtual void onRemove() {}
    virtual void onSampleRateChange() {}
    virtual json_t* dataToJson() { return json_object(); }
    virtual void dataFromJson(json_t*) {}
};
struct Engine { float sampleRate = 44100.f; float getSampleRate() const { return sampleRate; } };
}
using engine::Module;
using engine::ParamQuantity;
using engine::Light;
using engine::SwitchQuantity;
using engine::Input;
using engine::Output;
using engine::Param;

struct Svg { float size = 0; };
struct Window {
    // La dimensione dei controlli originali e' nel nome del file SVG (es. button_9px_0.svg).
    std::shared_ptr<Svg> loadSvg(const std::string& path) {
        auto s = std::make_shared<Svg>();
        auto px = path.find("px");
        if (px != std::string::npos) {
            auto a = px;
            while (a > 0 && isdigit((unsigned char) path[a - 1])) --a;
            if (a < px) s->size = (float) std::stoi(path.substr(a, px - a));
        }
        return s;
    }
};
struct Zoom { float zoom = 1.f; };
struct RackScroll { Zoom z; Zoom* zoomWidget = &z; };
struct Scene { RackScroll r; RackScroll* rackScroll = &r; };
struct App { Scene sceneInstance; Scene* scene = &sceneInstance;
             engine::Engine engineInstance; Window windowInstance;
             engine::Engine* engine = &engineInstance; Window* window = &windowInstance; };
inline App* hostApp() { static App app; return &app; }

struct Plugin {};
inline App* appGet() { return hostApp(); }
namespace logger {}

namespace asset {
inline std::string plugin(Plugin*, const std::string& p) { return p; }
inline std::string user(const std::string& p) {
    return (std::filesystem::temp_directory_path() / "SineWave" / p).string();
}
inline std::string system(const std::string& p) { return p; }
}

namespace event {
struct Action {}; struct Change {}; struct Hover { math::Vec pos; }; struct Leave {};
struct DragStart {}; struct DragEnd {}; struct DoubleClick {};
struct Button { int action = 0, button = 0, mods = 0; };
}

namespace widget {
struct Widget {
    struct DrawArgs { NVGcontext* vg = nullptr; };
    using LeaveEvent = event::Leave;
    math::Rect box;
    std::vector<Widget*> children;
    virtual ~Widget() { for (auto* c : children) delete c; }
    void addChild(Widget* w) { children.push_back(w); }
    void addChildBottom(Widget* w) { children.insert(children.begin(), w); }
    void requestDelete() {}
    virtual void step() {}
    virtual void draw(const DrawArgs&) {}
    virtual void drawLayer(const DrawArgs&, int) {}
    virtual void onHover(const event::Hover&) {}
    virtual void onLeave(const LeaveEvent&) {}
    virtual void onChange(const event::Change&) {}
    virtual void onButton(const event::Button&) {}
    virtual void onAction(const event::Action&) {}
    virtual void onDragStart(const event::DragStart&) {}
    virtual void onDragEnd(const event::DragEnd&) {}
    virtual void onDoubleClick(const event::DoubleClick&) {}
};
struct OpaqueWidget : Widget {};
struct FramebufferWidget : Widget { bool dirty = false; };
struct SvgWidget : Widget {
    void setSvg(std::shared_ptr<Svg> s) { if (s && s->size > 0) box.size = { s->size, s->size }; }
};
}
using namespace widget;

namespace app {
struct CircularShadow : Widget { float blurRadius = 0, opacity = 0; };
struct ParamWidget : OpaqueWidget {
    engine::Module* module = nullptr;
    int paramId = 0;
    engine::ParamQuantity* getParamQuantity() {
        return module ? module->paramQuantities[paramId] : nullptr;
    }
};
struct Knob : ParamWidget {};
struct SliderKnob : Knob {};
struct SvgKnob : Knob {
    FramebufferWidget* fb; CircularShadow* shadow;
    SvgKnob() { fb = new FramebufferWidget; shadow = new CircularShadow; addChild(fb); addChild(shadow); }
    void setSvg(std::shared_ptr<Svg>) {}
};
struct SvgSwitch : ParamWidget {
    bool momentary = false;
    void addFrame(std::shared_ptr<Svg> s) { if (s && s->size > 0 && box.size.x == 0) box.size = { s->size, s->size }; }
};
struct PortWidget : OpaqueWidget { engine::Module* module = nullptr; int portId = 0; };
struct SvgPort : PortWidget {
    FramebufferWidget* fb; CircularShadow* shadow;
    SvgPort() { fb = new FramebufferWidget; shadow = new CircularShadow; addChild(fb); addChild(shadow); }
    void setSvg(std::shared_ptr<Svg>) {}
};
struct SvgScrew : Widget { FramebufferWidget* fb; SvgScrew() { fb = new FramebufferWidget; addChild(fb); }
                           void setSvg(std::shared_ptr<Svg>) {} };
struct SvgPanel : Widget { void setBackground(std::shared_ptr<Svg>) {} };
struct ModuleLightWidget : Widget {
    engine::Module* module = nullptr; int firstLightId = 0;
    virtual void drawLight(const DrawArgs&) {}
    virtual void drawHalo(const DrawArgs&) {}
};
}
using namespace app;
struct RoundKnob : app::SvgKnob {};
// dimensioni Rack: TinyLight 1.088 mm, SmallLight 2.176 mm
template <class T> struct TinyLight : app::ModuleLightWidget { TinyLight() { box.size = { 3.2f, 3.2f }; } };
template <class T> struct SmallLight : app::ModuleLightWidget { SmallLight() { box.size = { 6.4f, 6.4f }; } };
struct GreenLight {};

namespace ui {
struct Menu : widget::Widget {};
struct MenuItem : widget::Widget {
    std::string text, rightText;
    virtual Menu* createChildMenu() { return nullptr; }
};
struct MenuLabel : widget::Widget { std::string text; };
}
using ui::Menu;
using ui::MenuItem;
using ui::MenuLabel;

namespace app {
struct ModuleWidget : OpaqueWidget {
    engine::Module* module = nullptr;
    std::vector<ParamWidget*> paramWidgets;
    void setModule(engine::Module* m) { module = m; }
    void addParam(ParamWidget* w) { paramWidgets.push_back(w); addChild(w); }
    void addInput(PortWidget* w) { addChild(w); }
    void addOutput(PortWidget* w) { addChild(w); }
    virtual void appendContextMenu(Menu*) {}
};
}

struct Model {
    std::string slug;
    std::function<engine::Module*()> createModule;
    std::function<app::ModuleWidget*(engine::Module*)> createModuleWidget;
};
template <class M, class W> Model* createModel(const std::string& slug) {
    auto* m = new Model;
    m->slug = slug;
    m->createModule = [] { return static_cast<engine::Module*>(new M); };
    m->createModuleWidget = [](engine::Module* mod) { return static_cast<app::ModuleWidget*>(new W(static_cast<M*>(mod))); };
    return m;
}
template <class T> T* createWidget(math::Vec pos) { auto* w = new T; w->box.pos = pos; return w; }
template <class T> T* createParam(math::Vec pos, engine::Module* m, int id) {
    auto* w = createWidget<T>(pos); w->module = m; w->paramId = id; return w;
}
template <class T> T* createInput(math::Vec pos, engine::Module* m, int id) {
    auto* w = createWidget<T>(pos); w->module = m; w->portId = id; return w;
}
template <class T> T* createOutput(math::Vec pos, engine::Module* m, int id) { return createInput<T>(pos, m, id); }
template <class T> T* createLight(math::Vec pos, engine::Module* m, int id) {
    auto* w = createWidget<T>(pos); w->module = m; w->firstLightId = id; return w;
}
namespace dsp {
struct SchmittTrigger {
    bool state = false;
    void reset() { state = false; }
    bool process(float in, float low = 0.f, float high = 1.f) {
        if (state) { if (in <= low) state = false; }
        else if (in >= high) { state = true; return true; }
        return false;
    }
    bool isHigh() const { return state; }
};
}
}
#define INFO(...) ((void) 0)
#define WARN(...) ((void) 0)
#define DEBUG(...) ((void) 0)
#define FATAL(...) ((void) 0)
#define APP (::rack::hostApp())
