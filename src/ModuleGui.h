#pragma once

#include <JuceHeader.h>
#include "gui/RackView.h"
#include "SynthOnOffButton.h"
#include "ModuleRack.h"

// Grafica Buchla del progetto; controlli, LED ed etichette alle posizioni del modulo originale.
class ModuleGui : public RackView, private juce::Timer
{
public:
    ModuleGui(juce::AudioProcessorValueTreeState& apvts, ModuleRack& rack, int index)
        : RackView(rack.module(index).widthHp(), rack.info(index).panel), module(rack.module(index))
    {
        const auto& info = rack.info(index);
        for (const auto& c : module.controls())
        {
            const auto id = ModuleRack::paramId(info, c.paramId);
            auto* parameter = apvts.getParameter(id);
            if (c.button)
            {
                auto* button = buttons.add(new SynthOnOffButton("", "", SynthOnOffButton::ButtonSize::Small,
                                                                SynthTheme::Buchla, BuchlaSwitchColor::Orange));
                button->setTooltip(c.name);
                addAndMakeVisible(button);
                place(*button, c.x, c.y, c.width, c.height, 1);
                const float low = c.minValue, high = c.maxValue;
                auto* link = links.add(new juce::ParameterAttachment(*parameter, [button, low](float v) {
                    button->setToggleState(v > low, juce::dontSendNotification);
                }));
                link->sendInitialUpdate();
                button->onClick = [link, parameter, low, high] {
                    const float v = parameter->convertFrom0to1(parameter->getValue());
                    link->setValueAsCompleteGesture(v >= high ? low : v + 1.0f);
                };
            }
            else
            {
                const auto name = c.paramId < (int) info.labels.size() && info.labels[(size_t) c.paramId][0]
                                      ? juce::String(info.labels[(size_t) c.paramId])
                                      : juce::String(c.name).toUpperCase();
                auto* knob = knobs.add(new RackKnob(role(name)));
                knob->setTooltip(c.name);
                addAndMakeVisible(knob);
                placeKnob(*knob, c.x, c.y, c.width);
                sliders.add(new juce::AudioProcessorValueTreeState::SliderAttachment(apvts, id, *knob));
            }
        }
        for (const auto& l : module.lamps())
        {
            auto* led = leds.add(new Led());
            addAndMakeVisible(led);
            place(*led, l.x, l.y, l.size, l.size, 4);
        }
        onContextMenu = [this] {
            build(module.menu()).showMenuAsync(juce::PopupMenu::Options().withTargetComponent(this));
        };
        if (! leds.isEmpty())
            startTimerHz(30);
    }

private:
    struct Led : juce::Component
    {
        float level = 0.0f;
        void paint(juce::Graphics& g) override
        {
            auto b = getLocalBounds().toFloat().reduced(1.0f);
            g.setColour(juce::Colour(0xff1a1918));
            g.fillEllipse(b.expanded(1.0f));
            g.setColour(juce::Colour(0xff3a2a22).interpolatedWith(juce::Colour(0xffff7a2e), level));
            g.fillEllipse(b);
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
    juce::OwnedArray<RackKnob> knobs;
    juce::OwnedArray<SynthOnOffButton> buttons;
    juce::OwnedArray<Led> leds;
    juce::OwnedArray<juce::AudioProcessorValueTreeState::SliderAttachment> sliders;
    juce::OwnedArray<juce::ParameterAttachment> links;
};
