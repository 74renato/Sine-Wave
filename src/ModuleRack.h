#pragma once

#include <JuceHeader.h>
#include "vcvhost/VcvHost.h"
#include "Moduli.h"

// Tutti i moduli Bogaudio registrati: parametri, ingressi, uscite e stato.
class ModuleRack
{
public:
    struct Voltages { float channel[3] {}; float extra = 0.0f; };

    ModuleRack()
    {
        for (const auto& info : moduleInfos())
        {
            auto slot = std::make_unique<Slot>();
            slot->info = info;
            slot->module = vcvhost::createModule(info.slug);
            jassert(slot->module != nullptr);
            slots.push_back(std::move(slot));
        }
    }

    static juce::String paramId(const ModuleInfo& info, int param)
    {
        if (param < (int) info.ids.size())
            return info.ids[(size_t) param];
        return juce::String(info.prefix) + "_" + juce::String(param);
    }

    static void addParams(std::vector<std::unique_ptr<juce::RangedAudioParameter>>& params)
    {
        for (const auto& info : moduleInfos())
        {
            const auto module = vcvhost::createModule(info.slug);
            for (const auto& c : module->controls())
            {
                const auto id = paramId(info, c.paramId);
                const auto name = juce::String(info.title) + " " + juce::String(c.name);
                if (! c.button)
                    params.push_back(std::make_unique<juce::AudioParameterFloat>(
                        id, name, c.minValue, c.maxValue, c.defaultValue));
                else if (c.minValue == 0.0f && c.maxValue == 1.0f)
                    params.push_back(std::make_unique<juce::AudioParameterBool>(id, name, c.defaultValue > 0.5f));
                else
                    params.push_back(std::make_unique<juce::AudioParameterInt>(
                        id, name, (int) c.minValue, (int) c.maxValue, (int) c.defaultValue));
            }
        }
    }

    struct PatchPoint { juce::String module; juce::String name; bool output; int index; };

    // Tutti i punti patch originali: voci per la matrice (non collegate)
    std::vector<PatchPoint> patchPoints() const
    {
        std::vector<PatchPoint> points;
        for (const auto& s : slots)
        {
            const auto in = s->module->inputNames(), out = s->module->outputNames();
            for (size_t i = 0; i < in.size(); ++i)  points.push_back({ s->info.title, in[i], false, (int) i });
            for (size_t i = 0; i < out.size(); ++i) points.push_back({ s->info.title, out[i], true, (int) i });
        }
        const char* mixerIn[] = { "OSC 1 L", "OSC 1 R", "OSC 2 L", "OSC 2 R", "OSC 3 L", "OSC 3 R" };
        for (int i = 0; i < 6; ++i) points.push_back({ "MIXER", mixerIn[i], false, i });
        for (int i = 0; i < 4; ++i) points.push_back({ "MIXER", "Modulator " + juce::String(i + 1), false, 6 + i });
        points.push_back({ "MIXER", "Left", true, 0 });
        points.push_back({ "MIXER", "Right", true, 1 });
        points.push_back({ "FILTER", "Left", false, 0 });
        points.push_back({ "FILTER", "Right", false, 1 });
        for (int i = 0; i < 4; ++i) points.push_back({ "FILTER", "Modulator " + juce::String(i + 1), false, 2 + i });
        points.push_back({ "FILTER", "Left", true, 0 });
        points.push_back({ "FILTER", "Right", true, 1 });
        return points;
    }

    int size() const { return (int) slots.size(); }
    const ModuleInfo& info(int i) const { return slots[(size_t) i]->info; }
    vcvhost::Module& module(int i) { return *slots[(size_t) i]->module; }

    void setSampleRate(float sampleRate)
    {
        for (auto& s : slots)
            s->module->setSampleRate(sampleRate);
    }

    void sync(juce::AudioProcessorValueTreeState& apvts, float pitch, bool gate)
    {
        for (auto& s : slots)
        {
            if (s->params.empty()) // ricerca dei parametri una sola volta
                for (const auto& c : s->module->controls())
                    s->params.push_back({ c.paramId, apvts.getRawParameterValue(paramId(s->info, c.paramId)) });
            for (const auto& p : s->params)
                s->module->setParam(p.first, p.second->load());

            if (s->inputNames.empty())
                s->inputNames = s->module->inputNames();
            const juce::String title(s->info.title);
            for (int i = 0; i < (int) s->inputNames.size(); ++i)
            {
                const auto name = juce::String(s->inputNames[(size_t) i]).toLowerCase();
                if (name.contains("pitch") || name.contains("v/oct"))
                    s->module->setInput(i, pitch, true);
                else if (name.startsWith("gate") || (title == "SINE" && name == "sync"))
                    s->module->setInput(i, gate ? 10.0f : 0.0f, true);
                else if (title == "SINE" && name == "frequency modulation")
                    s->fmInput = i;
            }
        }
    }

    Voltages process()
    {
        Voltages v;
        for (auto& s : slots)
        {
            const juce::String title(s->info.title);
            if (s->fmInput >= 0)
                s->module->setInput(s->fmInput, v.channel[0], true); // Additator -> FM del Sine
            s->module->process();
            const float out = s->module->output(0);
            if (title == "ADDITATOR")   v.channel[0] = out;
            else if (title == "FM-OP")  v.channel[1] = out;
            else if (title == "SINE")   v.channel[2] = out;
            else if (s->info.audio)     v.extra += out;
        }
        return v;
    }

    void saveData(juce::ValueTree& state) const
    {
        for (const auto& s : slots)
            state.setProperty(juce::String(s->info.prefix) + "_DATA", juce::String(s->module->saveData()), nullptr);
    }

    void loadData(const juce::ValueTree& state)
    {
        for (auto& s : slots)
            s->module->loadData(state.getProperty(juce::String(s->info.prefix) + "_DATA").toString().toStdString());
    }

private:
    struct Slot
    {
        ModuleInfo info;
        std::unique_ptr<vcvhost::Module> module;
        std::vector<std::pair<int, std::atomic<float>*>> params;
        std::vector<std::string> inputNames;
        int fmInput = -1;
    };
    std::vector<std::unique_ptr<Slot>> slots;
};
