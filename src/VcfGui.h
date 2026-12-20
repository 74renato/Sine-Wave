#pragma once

#include <JuceHeader.h>
#include <cmath>
#include "VcfBridge.h"
#include "gui/BuchlaGui.h"
#include "gui/RackModulePanel.h"

class VcfResponseDisplay : public juce::Component, private juce::Timer
{
public:
    explicit VcfResponseDisplay(juce::AudioProcessorValueTreeState& state)
        : apvts(state)
    {
        setInterceptsMouseClicks(false, false);
        startTimerHz(20);
    }

    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        g.setColour(juce::Colour(0xff080c12));
        g.fillRoundedRectangle(bounds, 3.0f);
        g.setColour(juce::Colour(0xff343b45));
        g.drawRoundedRectangle(bounds.reduced(0.5f), 3.0f, 1.0f);

        auto plot = bounds.reduced(5.0f);
        auto title = plot.removeFromTop(15.0f);
        const int model = juce::roundToInt(
            apvts.getRawParameterValue("VCF_MODEL")->load());
        g.setColour(juce::Colour(0xff80b8f5));
        g.setFont(juce::FontOptions(8.5f, juce::Font::bold));
        g.drawFittedText(VcfBridge::modelName(model), title.toNearestInt(),
                         juce::Justification::centred, 1);

        plot.removeFromTop(2.0f);
        for (int i = 1; i < 4; ++i)
        {
            const float x = plot.getX() + plot.getWidth() * i / 4.0f;
            g.setColour(juce::Colour(0xff303c4b));
            g.drawVerticalLine(juce::roundToInt(x), plot.getY(), plot.getBottom());
        }
        for (int i = 1; i < 4; ++i)
        {
            const float y = plot.getY() + plot.getHeight() * i / 4.0f;
            g.drawHorizontalLine(juce::roundToInt(y), plot.getX(), plot.getRight());
        }

        const float cutoff = juce::jlimit(
            20.0f, 18000.0f,
            261.625565f * std::pow(2.0f,
                apvts.getRawParameterValue("VCF_FREQUENCY")->load()));
        const float resonance = apvts.getRawParameterValue("VCF_RESONANCE")->load();
        const float peak = juce::jmap(resonance, 0.0f, 1.0f, 0.0f, 0.35f);
        const float logMin = std::log(20.0f);
        const float logMax = std::log(18000.0f);
        const int selectedModel = model;
        const int selectedSubtype = juce::roundToInt(
            apvts.getRawParameterValue("VCF_SUBTYPE")->load());
        const auto mode = modeForDisplay(selectedModel, selectedSubtype);

        juce::Path response;
        for (int i = 0; i <= 100; ++i)
        {
            const float xNorm = i / 100.0f;
            const float frequency = std::exp(juce::jmap(xNorm, logMin, logMax));
            const float octaveDistance = std::log2(frequency / cutoff);
            const float lowpass = 1.0f / std::sqrt(
                1.0f + std::pow(frequency / cutoff, 4.0f));
            const float highpass = 1.0f / std::sqrt(
                1.0f + std::pow(cutoff / frequency, 4.0f));
            float gain = lowpass;
            if (mode == VcfBridge::Mode::Highpass)
                gain = highpass;
            else if (mode == VcfBridge::Mode::Bandpass)
                gain = std::exp(-0.5f * octaveDistance * octaveDistance);
            else if (mode == VcfBridge::Mode::Notch)
                gain = juce::jlimit(0.05f, 1.0f,
                    std::abs(1.0f - std::exp(-0.5f * octaveDistance * octaveDistance)));
            else if (mode == VcfBridge::Mode::Bypass)
                gain = 1.0f;

            const float resonancePeak = peak * std::exp(
                -0.5f * octaveDistance * octaveDistance / 0.08f);
            const float yNorm = juce::jlimit(0.0f, 1.0f, gain + resonancePeak);
            const juce::Point<float> point(
                plot.getX() + xNorm * plot.getWidth(),
                plot.getBottom() - yNorm * plot.getHeight());
            if (i == 0)
                response.startNewSubPath(point);
            else
                response.lineTo(point);
        }

        g.setColour(juce::Colour(0xff31a5ff));
        g.strokePath(response, juce::PathStrokeType(1.5f));
    }

private:
    juce::AudioProcessorValueTreeState& apvts;

    void timerCallback() override { repaint(); }

    static VcfBridge::Mode modeForDisplay(int model, int subtype)
    {
        if (model == 0 || model == 26 || model == 27 || model == 32 || model == 41)
            return VcfBridge::Mode::Bypass;
        if (model == 34)
        {
            constexpr VcfBridge::Mode modes[] = {
                VcfBridge::Mode::Lowpass, VcfBridge::Mode::Highpass,
                VcfBridge::Mode::Bandpass, VcfBridge::Mode::Notch,
                VcfBridge::Mode::Bandpass, VcfBridge::Mode::Bypass,
                VcfBridge::Mode::Bandpass, VcfBridge::Mode::Lowpass,
                VcfBridge::Mode::Highpass
            };
            return modes[juce::jlimit(0, 8, subtype)];
        }
        if (model == 33)
            return subtype == 2 || subtype == 3
                ? VcfBridge::Mode::Highpass : VcfBridge::Mode::Lowpass;
        if (model == 35)
        {
            if (subtype >= 4 && subtype <= 6)
                return VcfBridge::Mode::Highpass;
            if (subtype == 7 || subtype == 8)
                return VcfBridge::Mode::Bandpass;
            if (subtype == 9)
                return VcfBridge::Mode::Notch;
            return VcfBridge::Mode::Lowpass;
        }
        if (model == 42)
        {
            constexpr VcfBridge::Mode modes[] = {
                VcfBridge::Mode::Lowpass, VcfBridge::Mode::Highpass,
                VcfBridge::Mode::Bandpass, VcfBridge::Mode::Notch,
                VcfBridge::Mode::Bandpass, VcfBridge::Mode::Bypass
            };
            return modes[juce::jlimit(0, 5, subtype)];
        }
        if (model == 4 || model == 5 || model == 14 || model == 17
            || model == 20 || model == 29 || model == 37)
            return VcfBridge::Mode::Highpass;
        if (model == 6 || model == 19 || model == 22 || model == 23
            || model == 31 || model == 38 || model == 40)
            return VcfBridge::Mode::Bandpass;
        if (model == 7 || model == 18 || model == 21 || model == 24
            || model == 30 || model == 39)
            return VcfBridge::Mode::Notch;
        return VcfBridge::Mode::Lowpass;
    }
};

struct VcfGui
{
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;

    RackModulePanel panel{ "FILTER", 12 };
    VcfResponseDisplay responseDisplay;
    BuchlaKnob frequency{ "FREQUENCY", BuchlaKnobRole::Frequency };
    BuchlaKnob resonance{ "RES", BuchlaKnobRole::Filter };
    BuchlaKnob mix{ "MIX", BuchlaKnobRole::Balance };
    BuchlaKnob drive{ "DRIVE", BuchlaKnobRole::Level };
    BuchlaKnob gain{ "GAIN", BuchlaKnobRole::Level };
    std::array<std::unique_ptr<SliderAttachment>, 5> attachments;

    explicit VcfGui(juce::AudioProcessorValueTreeState& apvts)
        : responseDisplay(apvts)
    {
        frequency.getSlider().setRange(-4.0, 6.0, 0.001);
        resonance.getSlider().setRange(0.0, 1.0, 0.001);
        drive.getSlider().setRange(0.0, 2.0, 0.001);
        mix.getSlider().setRange(0.0, 1.0, 0.001);
        gain.getSlider().setRange(0.0, 2.0, 0.001);

        panel.addControlAt(responseDisplay, 14.7f, 27.6f, 150.8f, 106.4f);
        panel.addKnobAt(frequency, 48.7f, 186.3f);
        panel.addKnobAt(resonance, 110.8f, 209.8f);
        panel.addKnobAt(mix, 152.2f, 209.8f);
        panel.addKnobAt(drive, 69.4f, 162.6f);
        panel.addKnobAt(gain, 152.2f, 162.6f);

        constexpr std::array<const char*, 5> ids{{
            "VCF_FREQUENCY", "VCF_RESONANCE", "VCF_MIX", "VCF_IN_GAIN", "VCF_OUT_GAIN"
        }};
        std::array<juce::Slider*, 5> sliders{{
            &frequency.getSlider(), &resonance.getSlider(), &mix.getSlider(),
            &drive.getSlider(), &gain.getSlider()
        }};
        for (size_t i = 0; i < attachments.size(); ++i)
            attachments[i] = std::make_unique<SliderAttachment>(apvts, ids[i], *sliders[i]);

        panel.setPopupMenuHandler([this, &apvts] { showOptionsMenu(apvts); });
    }

private:
    void showOptionsMenu(juce::AudioProcessorValueTreeState& apvts)
    {
        juce::PopupMenu menu;
        juce::PopupMenu models;
        const int selectedModel = juce::roundToInt(
            apvts.getRawParameterValue("VCF_MODEL")->load());
        const auto& names = VcfBridge::filterModels();
        for (int i = 0; i < names.size(); ++i)
            models.addItem(i + 1, names[i], true, i == selectedModel);
        menu.addSubMenu("Filter model", models);

        juce::PopupMenu subtypes;
        const auto subtypeOptions = VcfBridge::subtypeNames(selectedModel);
        const int selectedSubtype = juce::roundToInt(
            apvts.getRawParameterValue("VCF_SUBTYPE")->load());
        for (int i = 0; i < static_cast<int>(subtypeOptions.size()); ++i)
            subtypes.addItem(100 + i, subtypeOptions[static_cast<size_t>(i)],
                             true, i == selectedSubtype);
        if (!subtypeOptions.empty())
            menu.addSubMenu("Filter subtype", subtypes);

        const int modelCount = names.size();
        const int subtypeCount = static_cast<int>(subtypeOptions.size());
        menu.showMenuAsync(
            juce::PopupMenu::Options().withTargetComponent(&panel),
            [state = &apvts, modelCount, subtypeCount](int result)
            {
                if (result >= 1 && result <= modelCount)
                {
                    const int model = result - 1;
                    setParameter(*state, "VCF_MODEL", static_cast<float>(model));
                    setParameter(*state, "VCF_SUBTYPE",
                                 static_cast<float>(defaultSubtypeForModel(model)));
                }
                else if (result >= 100 && result < 100 + subtypeCount)
                {
                    setParameter(*state, "VCF_SUBTYPE", static_cast<float>(result - 100));
                }
            });
    }

    static int defaultSubtypeForModel(int model)
    {
        return VcfBridge::defaultSubtypeForModel(model);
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
