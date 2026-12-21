#pragma once

#include <JuceHeader.h>
#include "gui/BuchlaGui.h"
#include "gui/RackModulePanel.h"
#include "SynthOnOffButton.h"
#include "ModuleRack.h"

// Pannello costruito con posizioni e dimensioni del ModuleWidget originale.
class ModuleGui : private juce::Timer
{
public:
    RackModulePanel panel;

    ModuleGui(juce::AudioProcessorValueTreeState& apvts, ModuleRack& rack, int index)
        : panel(rack.info(index).title, rack.module(index).widthHp()), module(rack.module(index))
    {
        const auto& info = rack.info(index);
        for (const auto& c : module.controls())
        {
            auto* parameter = apvts.getParameter(ModuleRack::paramId(info, c.paramId));
            if (c.button)
            {
                auto* button = buttons.add(new SynthOnOffButton("", "", SynthOnOffButton::ButtonSize::Small,
                                                                SynthTheme::Buchla, BuchlaSwitchColor::Orange));
                button->setTooltip(c.name);
                panel.addControlAt(*button, c.x, c.y, c.width, c.height);
                const float low = c.minValue, high = c.maxValue;
                auto* link = links.add(new juce::ParameterAttachment(
                    *parameter, [button, low](float v) { button->setToggleState(v > low, juce::dontSendNotification); }));
                link->sendInitialUpdate();
                button->onClick = [link, parameter, low, high] {
                    const float v = parameter->convertFrom0to1(parameter->getValue());
                    link->setValueAsCompleteGesture(v >= high ? low : v + 1.0f);
                };
            }
            else
            {
                const auto label = c.paramId < (int) info.labels.size()
                                       ? juce::String(info.labels[(size_t) c.paramId])
                                       : juce::String(c.name).toUpperCase();
                const bool named = c.paramId < (int) info.labels.size();
                auto* knob = knobs.add(new BuchlaKnob(label, role(named ? label : juce::String(c.name).toUpperCase())));
                panel.addKnobAt(*knob, c.x + c.width * 0.5f, c.y + c.height * 0.5f, c.width);
                for (const auto& other : module.controls())
                    if (other.button && other.y >= c.y + c.height && other.y < c.y + c.height + 20.0f
                        && other.x > c.x && other.x < c.x + c.width + 10.0f)
                        knob->setLabelOffset(-8.0f);
                sliders.add(new juce::AudioProcessorValueTreeState::SliderAttachment(
                    apvts, ModuleRack::paramId(info, c.paramId), knob->getSlider()));
            }
        }
        for (const auto& l : module.lamps())
        {
            auto* led = leds.add(new Led());
            panel.addControlAt(*led, l.x, l.y, l.size, l.size);
        }
        panel.setPopupMenuHandler([this] {
            build(module.menu()).showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&panel));
        });
        if (! leds.isEmpty())
            startTimerHz(30);
    }

private:
    struct Led : juce::Component
    {
        float level = 0.0f;
        void paint(juce::Graphics& g) override
        {
            g.setColour(juce::Colour(0xff24331f).interpolatedWith(juce::Colour(0xff55ff55), level));
            g.fillEllipse(getLocalBounds().toFloat());
        }
    };

    static BuchlaKnobRole role(const juce::String& n)
    {
        if (n.contains("FREQ") || n.contains("FINE") || n.contains("RATIO")) return BuchlaKnobRole::Frequency;
        if (n.contains("FM") || n.contains("DEPTH") || n.contains("FEEDBACK")) return BuchlaKnobRole::Modulation;
        if (n.contains("ATTACK") || n.contains("DECAY") || n.contains("RELEASE")) return BuchlaKnobRole::EnvelopeTime;
        if (n.contains("LEVEL") || n.contains("AMP") || n.contains("GAIN") || n.contains("SUSTAIN")) return BuchlaKnobRole::Level;
        if (n.contains("FILTER")) return BuchlaKnobRole::Filter;
        return BuchlaKnobRole::HarmonicShape;
    }

    static juce::PopupMenu build(const std::vector<vcvhost::MenuEntry>& entries)
    {
        juce::PopupMenu menu;
        for (const auto& e : entries)
        {
            const auto label = juce::String::fromUTF8(e.label.c_str());
            if (! e.children.empty())
                menu.addSubMenu(label, build(e.children));
            else
                menu.addItem(label, true, e.checked, e.action);
        }
        return menu;
    }

    void timerCallback() override
    {
        for (int i = 0; i < leds.size(); ++i)
        {
            const float v = juce::jlimit(0.0f, 1.0f, module.light(module.lamps()[(size_t) i].lightId));
            if (v != leds[i]->level) { leds[i]->level = v; leds[i]->repaint(); }
        }
    }

    vcvhost::Module& module;
    juce::OwnedArray<BuchlaKnob> knobs;
    juce::OwnedArray<SynthOnOffButton> buttons;
    juce::OwnedArray<Led> leds;
    juce::OwnedArray<juce::AudioProcessorValueTreeState::SliderAttachment> sliders;
    juce::OwnedArray<juce::ParameterAttachment> links;
};
