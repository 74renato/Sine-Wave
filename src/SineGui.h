#pragma once

#include <JuceHeader.h>
#include "gui/BuchlaGui.h"
#include "gui/RackModulePanel.h"
#include "SynthOnOffButton.h"

struct SineGui {
    RackModulePanel panel{ "SINE", 3 };
    BuchlaKnob frequency{ "FREQ", BuchlaCapColor::Blue };
    SynthOnOffButton slow{ "", "", SynthOnOffButton::ButtonSize::Small,
                           SynthTheme::Buchla, BuchlaSwitchColor::Orange };
    BuchlaKnob fmDepth{ "FM", BuchlaCapColor::Orange };
    BuchlaKnob phase{ "PHASE", BuchlaCapColor::White };

    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;
    std::unique_ptr<SliderAttachment> frequencyAttachment;
    std::unique_ptr<ButtonAttachment> slowAttachment;
    std::unique_ptr<SliderAttachment> fmDepthAttachment;
    std::unique_ptr<SliderAttachment> phaseAttachment;

    explicit SineGui(juce::AudioProcessorValueTreeState& apvts)
    {
        frequency.getSlider().setRange(-3.0, 6.0, 0.001);
        fmDepth.getSlider().setRange(0.0, 1.0, 0.001);
        phase.getSlider().setRange(-1.0, 1.0, 0.001);

        panel.addKnobAt(frequency, 9.5f, 27.0f, 26.0f);
        panel.addControlAt(slow, 31.0f, 62.0f, 9.0f, 9.0f);
        panel.addKnobAt(fmDepth, 14.5f, 92.5f, 16.0f);
        panel.addKnobAt(phase, 14.5f, 134.5f, 16.0f);

        frequencyAttachment = std::make_unique<SliderAttachment>(
            apvts, "SINE_FREQUENCY", frequency.getSlider());
        slowAttachment = std::make_unique<ButtonAttachment>(apvts, "SINE_SLOW", slow);
        fmDepthAttachment = std::make_unique<SliderAttachment>(
            apvts, "SINE_FM_DEPTH", fmDepth.getSlider());
        phaseAttachment = std::make_unique<SliderAttachment>(
            apvts, "SINE_PHASE", phase.getSlider());

        auto* state = &apvts;
        panel.setPopupMenuHandler([state, this] { showOptionsMenu(*state); });
    }

private:
    void showOptionsMenu(juce::AudioProcessorValueTreeState& apvts)
    {
        static const char* waveNames[] = {
            "Sine", "Triangle", "Saw", "Ramp", "Square", "Pulse 25%", "Pulse 10%"
        };
        juce::PopupMenu menu;
        const int selectedWave = static_cast<int>(*apvts.getRawParameterValue("SINE_WAVE"));

        for (int i = 0; i < 7; ++i)
            menu.addItem(i + 1, waveNames[i], true, i == selectedWave);

        menu.addSeparator();
        const bool linearFm = *apvts.getRawParameterValue("SINE_LINEAR_FM") > 0.5f;
        menu.addItem(8, "Linear FM mode", true, linearFm);
        const bool linearFrequency = *apvts.getRawParameterValue("SINE_LINEAR_FREQUENCY") > 0.5f;
        menu.addItem(9, "Linear frequency mode", true, linearFrequency);

        menu.showMenuAsync(
            juce::PopupMenu::Options().withTargetComponent(&panel),
            [state = &apvts](int result)
            {
                if (result >= 1 && result <= 7)
                    setParameter(*state, "SINE_WAVE", static_cast<float>(result - 1));
                else if (result == 8)
                {
                    const bool current = *state->getRawParameterValue("SINE_LINEAR_FM") > 0.5f;
                    setParameter(*state, "SINE_LINEAR_FM", current ? 0.0f : 1.0f);
                }
                else if (result == 9)
                {
                    const bool current = *state->getRawParameterValue("SINE_LINEAR_FREQUENCY") > 0.5f;
                    setParameter(*state, "SINE_LINEAR_FREQUENCY", current ? 0.0f : 1.0f);
                }
            });
    }

    static void setParameter(juce::AudioProcessorValueTreeState& apvts,
                             const juce::String& parameterId, float value)
    {
        if (auto* parameter = apvts.getParameter(parameterId))
        {
            parameter->beginChangeGesture();
            parameter->setValueNotifyingHost(parameter->convertTo0to1(value));
            parameter->endChangeGesture();
        }
    }
};
