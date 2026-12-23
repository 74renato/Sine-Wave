// Interfaccia fra JUCE e i moduli originali VCV: nessun tipo Rack o JUCE.
#pragma once
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace vcvhost {

struct Control {            // letto dal ModuleWidget originale
    int paramId;
    float x, y, width, height; // unita' Rack (15 = 1 HP, altezza 380)
    bool button;
    float minValue, maxValue, defaultValue;
    std::string name;
};

struct Lamp {               // LED del pannello originale
    int lightId;
    float x, y, size;
};

struct MenuEntry {
    std::string label;
    bool checked = false;
    std::function<void()> action;
    std::vector<MenuEntry> children;
};

class Module {
public:
    virtual ~Module() = default;
    virtual int widthHp() const = 0;
    virtual const std::vector<Control>& controls() const = 0;
    virtual const std::vector<Lamp>& lamps() const = 0;
    virtual float light(int id) const = 0;
    virtual std::vector<std::string> inputNames() const = 0;
    virtual std::vector<std::string> outputNames() const = 0;
    virtual void setDisplayChannel(int) {}   // canale poli mostrato dal display del filtro
    virtual void setSampleRate(float sampleRate) = 0;
    virtual void setParam(int id, float value) = 0;
    virtual void setInput(int id, float volts, bool connected) = 0;
    virtual void process() = 0;
    virtual float output(int id) const = 0;       // volt VCV
    virtual std::vector<MenuEntry> menu() = 0;    // menu contestuale originale
    virtual std::string saveData() const = 0;     // dataToJson originale
    virtual void loadData(const std::string&) = 0;
};

// Indici dei moduli Surge XT originali (Mixer, Filter), letti dalle enum originali.
struct SurgeIds {
    int mixerParams, mixerModInputs, mixerOsc1Mute, mixerOsc1Solo, mixerModParam0;
    int mixerInL[3], mixerInR[3], mixerOutL, mixerOutR;
    int vcfParams, vcfModInputs, vcfModParam0, vcfType, vcfSubtype;
    int vcfInL, vcfInR, vcfOutL, vcfOutR;
};
const SurgeIds& surgeIds();
std::string vcfSubtypeLabel(int model, int subtype);
std::unique_ptr<Module> createSurgeModule(const std::string& slug);

// slug: "Bogaudio-Sine", "SurgeXT-Mixer", "SurgeXT-VCF".. I moduli futuri si registrano in VcvHost.cpp.
std::unique_ptr<Module> createModule(const std::string& slug);
}
