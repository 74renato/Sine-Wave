#pragma once

#include "BuchlaGui.h"
#include <functional>
#include <vector>

class RackModulePanel : public SynthModulePanel
{
public:
    static constexpr float rackWidthPerHp = 15.0f;
    static constexpr float rackModuleHeight = 380.0f;
    static constexpr float rackKnobDiameter = 26.0f;

    RackModulePanel(const juce::String& title, int widthHp)
        : SynthModulePanel(title, 1, true, SynthTheme::Buchla),
          moduleWidthHp(widthHp)
    {
        setInterceptsMouseClicks(true, true);
    }

    int getWidthHp() const noexcept { return moduleWidthHp; }

    void addControlAt(juce::Component& component, float x, float y, float width, float height)
    {
        SynthModulePanel::addControl(component);
        controls.push_back({ &component, x, y, width, height, false });
        resized();
    }

    void addKnobAt(BuchlaKnob& knob, float centerX, float centerY,
                   float diameter = rackKnobDiameter)
    {
        SynthModulePanel::addControl(knob);
        // larghezza minima per l'etichetta: il diametro resta quello richiesto
        const float width = juce::jmax(diameter, 40.0f);
        controls.push_back({
            &knob, centerX - width * 0.5f, centerY - diameter * 0.5f,
            width, diameter + 20.0f, true
        });
        resized();
    }

    void setPopupMenuHandler(std::function<void()> handler)
    {
        popupMenuHandler = std::move(handler);
    }

    void mouseDown(const juce::MouseEvent& event) override
    {
        if (event.mods.isPopupMenu() && popupMenuHandler)
            popupMenuHandler();
    }

    void resized() override
    {
        SynthModulePanel::resized();

        if (moduleWidthHp <= 0 || getWidth() <= 0 || getHeight() <= 0)
            return;

        const float scale = juce::jmin(
            getWidth() / (moduleWidthHp * rackWidthPerHp),
            getHeight() / rackModuleHeight);
        const float rackWidth = moduleWidthHp * rackWidthPerHp * scale;
        const float xOffset = (getWidth() - rackWidth) * 0.5f;
        const float yOffset = (getHeight() - rackModuleHeight * scale) * 0.5f;

        for (const auto& control : controls)
        {
            if (control.isKnob)
                static_cast<BuchlaKnob*>(control.component)->setRackLayoutScale(scale);

            control.component->setBounds(
                juce::roundToInt(xOffset + control.x * scale),
                juce::roundToInt(yOffset + control.y * scale),
                juce::roundToInt(control.width * scale),
                juce::roundToInt(control.height * scale));
        }
    }

private:
    struct ControlPlacement
    {
        juce::Component* component;
        float x;
        float y;
        float width;
        float height;
        bool isKnob;
    };

    int moduleWidthHp;
    std::vector<ControlPlacement> controls;
    std::function<void()> popupMenuHandler;
};
