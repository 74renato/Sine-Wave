#pragma once

#include <JuceHeader.h>
#include <array>
#include "gui/BuchlaGui.h"

struct MixerGui
{
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;

    SynthModulePanel panel{ "SURGE XT MIXER", 4, true, SynthTheme::Buchla };
    std::vector<std::unique_ptr<SynthFader>> faders;
    std::vector<std::unique_ptr<SliderAttachment>> attachments;

    explicit MixerGui(juce::AudioProcessorValueTreeState& apvts)
    {
        struct Channel
        {
            const char* title;
            const char* parameterId;
        };

        constexpr std::array<Channel, 4> channels{{
            { "CH 1 ADD", "MIX_ADD_GAIN" },
            { "CH 2 FM-OP", "MIX_FMOP_GAIN" },
            { "CH 3 SINE", "MIX_SINE_GAIN" },
            { "MASTER", "GAIN" }
        }};

        for (const auto& channel : channels)
        {
            faders.push_back(std::make_unique<SynthFader>(
                channel.title, SynthFader::ScaleType::ZeroToOne,
                SynthFader::FaderSize::Medium, SynthTheme::Buchla,
                getBuchlaCapColor(BuchlaKnobRole::Level), MoogLed::LedColor::Amber));
            faders.back()->getSlider().setRange(0.0, 1.0, 0.001);
            panel.addControl(*faders.back());
            attachments.push_back(std::make_unique<SliderAttachment>(
                apvts, channel.parameterId, faders.back()->getSlider()));
        }

        applyBuchlaTheme(panel);
    }
};
