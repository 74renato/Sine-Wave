#pragma once

#include <JuceHeader.h>
#include <array>
#include "gui/BuchlaGui.h"

class MixerStrip : public juce::Component
{
public:
    MixerStrip(const juce::String& label, SynthFader::ScaleType scale,
               BuchlaKnobRole role, bool hasMuteSolo)
        : fader(label, scale, SynthFader::FaderSize::Medium, SynthTheme::Buchla,
                getBuchlaCapColor(role), MoogLed::LedColor::Amber),
          routingControlsVisible(hasMuteSolo)
    {
        fader.setShowLed(false);
        addAndMakeVisible(fader);
        if (routingControlsVisible)
        {
            addAndMakeVisible(muteLabel);
            addAndMakeVisible(soloLabel);
            addAndMakeVisible(muteButton);
            addAndMakeVisible(soloButton);
            muteLabel.setText("M", juce::dontSendNotification);
            soloLabel.setText("S", juce::dontSendNotification);
            muteLabel.setJustificationType(juce::Justification::centred);
            soloLabel.setJustificationType(juce::Justification::centred);
            muteLabel.setFont(juce::FontOptions(10.0f, juce::Font::bold));
            soloLabel.setFont(juce::FontOptions(10.0f, juce::Font::bold));
        }
    }

    juce::Slider& getSlider() { return fader.getSlider(); }
    SynthOnOffButton& getMuteButton() { return muteButton; }
    SynthOnOffButton& getSoloButton() { return soloButton; }

    void resized() override
    {
        auto area = getLocalBounds();
        if (routingControlsVisible)
        {
            auto controls = area.removeFromBottom(40);
            fader.setBounds(area);
            const int buttonSize = juce::jmin(24, controls.getHeight() - 13);
            const int gap = juce::jmax(2, (controls.getWidth() - buttonSize * 2) / 3);
            const int muteX = controls.getX() + gap;
            const int soloX = muteX + buttonSize + gap;
            muteLabel.setBounds(muteX, controls.getY(), buttonSize, 12);
            soloLabel.setBounds(soloX, controls.getY(), buttonSize, 12);
            muteButton.setBounds(muteX, controls.getY() + 13, buttonSize, buttonSize);
            soloButton.setBounds(soloX, controls.getY() + 13, buttonSize, buttonSize);
        }
        else
        {
            fader.setBounds(area);
        }
    }

private:
    SynthFader fader;
    SynthOnOffButton muteButton{
        "", "", SynthOnOffButton::ButtonSize::Small,
        SynthTheme::Buchla, BuchlaSwitchColor::Charcoal
    };
    SynthOnOffButton soloButton{
        "", "", SynthOnOffButton::ButtonSize::Small,
        SynthTheme::Buchla, BuchlaSwitchColor::Orange
    };
    juce::Label muteLabel;
    juce::Label soloLabel;
    bool routingControlsVisible;
};

struct MixerGui
{
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;

    SynthModulePanel panel{ "MIXER", 8, true, SynthTheme::Buchla };
    std::array<std::unique_ptr<MixerStrip>, 8> strips;
    std::vector<std::unique_ptr<SliderAttachment>> sliderAttachments;
    std::vector<std::unique_ptr<ButtonAttachment>> buttonAttachments;

    explicit MixerGui(juce::AudioProcessorValueTreeState& apvts)
    {
        struct StripDefinition
        {
            const char* label;
            const char* parameter;
            BuchlaKnobRole role;
            bool routingControls;
            bool bipolar;
        };

        constexpr std::array<StripDefinition, 8> definitions{{
            { "1", "MIX_ADD_GAIN", BuchlaKnobRole::Level, true, false },
            { "2", "MIX_FMOP_GAIN", BuchlaKnobRole::Level, true, false },
            { "3", "MIX_SINE_GAIN", BuchlaKnobRole::Level, true, false },
            { "N", "MIX_NOISE_GAIN", BuchlaKnobRole::Level, true, false },
            { "1x2", "MIX_RM_1X2_GAIN", BuchlaKnobRole::Level, true, false },
            { "2x3", "MIX_RM_2X3_GAIN", BuchlaKnobRole::Level, true, false },
            { "COL", "MIX_NOISE_COLOR", BuchlaKnobRole::HarmonicShape, false, true },
            { "GAIN", "GAIN", BuchlaKnobRole::Level, false, false }
        }};

        for (size_t i = 0; i < definitions.size(); ++i)
        {
            const auto& definition = definitions[i];
            strips[i] = std::make_unique<MixerStrip>(
                definition.label,
                definition.bipolar ? SynthFader::ScaleType::BipolarOne
                                   : SynthFader::ScaleType::ZeroToOne,
                definition.role, definition.routingControls);
            strips[i]->getSlider().setRange(
                definition.bipolar ? -1.0 : 0.0, 1.0, 0.001);
            panel.addControl(*strips[i]);
            sliderAttachments.push_back(std::make_unique<SliderAttachment>(
                apvts, definition.parameter, strips[i]->getSlider()));

            if (definition.routingControls)
            {
                const auto suffix = juce::String(static_cast<int>(i + 1));
                buttonAttachments.push_back(std::make_unique<ButtonAttachment>(
                    apvts, "MIX_MUTE_" + suffix, strips[i]->getMuteButton()));
                buttonAttachments.push_back(std::make_unique<ButtonAttachment>(
                    apvts, "MIX_SOLO_" + suffix, strips[i]->getSoloButton()));
            }
        }

        applyBuchlaTheme(panel);
    }
};
