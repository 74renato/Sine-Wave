#pragma once
// Mixer e Filter con le coordinate (mm) dei widget originali Surge XT.
#include <JuceHeader.h>
#include <cmath>
#include "VcfBridge.h"
#include "gui/RackView.h"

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

// Posizioni (mm) dei widget originali Surge XT, grafica Buchla del progetto.
class SurgeView : public RackView
{
public:
    SurgeView(juce::AudioProcessorValueTreeState& state, const juce::String& t)
        : RackView(12, ""), apvts(state)
    {
        title = t;
        paintLabels = [this](juce::Graphics& g) { text(g, title, 30.48f, 6.3f, 60.0f, 13.5f); };
    }

protected:
    static constexpr float mm = 75.0f / 25.4f;
    static float column(int k) { return 9.48f + 14.0f * (float) k; }

    void knob(const char* id, BuchlaKnobRole role, int size, float xmm, float ymm)
    {
        const float d = (float) size * mm;
        auto* k = knobs.add(new RackKnob(role));
        addAndMakeVisible(k);
        placeKnob(*k, xmm * mm - d * 0.5f, ymm * mm - d * 0.5f, d);
        sliders.add(new juce::AudioProcessorValueTreeState::SliderAttachment(apvts, id, *k));
    }

    static void text(juce::Graphics& g, const juce::String& s, float xmm, float baselinemm, float wmm,
                     float height = 9.0f, juce::Colour colour = juce::Colour(0xff1a1918))
    {
        g.setColour(colour);
        g.setFont(juce::FontOptions(height, juce::Font::bold));
        g.drawText(s, juce::Rectangle<float>((xmm - wmm * 0.5f) * mm, baselinemm * mm - height, wmm * mm, height + 1.0f),
                   juce::Justification::centredBottom, false);
    }

    juce::AudioProcessorValueTreeState& apvts;
    juce::String title;
    juce::OwnedArray<RackKnob> knobs;
    juce::OwnedArray<juce::AudioProcessorValueTreeState::SliderAttachment> sliders;
};

class MixerView : public SurgeView
{
public:
    explicit MixerView(juce::AudioProcessorValueTreeState& state) : SurgeView(state, "MIXER")
    {
        const char* ids[] = { "MIX_ADD_GAIN", "MIX_FMOP_GAIN", "MIX_SINE_GAIN", "MIX_NOISE_GAIN",
                              "MIX_RM_1X2_GAIN", "MIX_RM_2X3_GAIN", "MIX_NOISE_COLOR", "GAIN" };
        const BuchlaKnobRole roles[] = { BuchlaKnobRole::Level, BuchlaKnobRole::Level, BuchlaKnobRole::Level,
                                         BuchlaKnobRole::HarmonicShape, BuchlaKnobRole::Modulation,
                                         BuchlaKnobRole::Modulation, BuchlaKnobRole::Filter, BuchlaKnobRole::Level };
        for (int i = 0; i < 8; ++i)
            knob(ids[i], roles[i], 9, column(i % 4), i < 4 ? 38.5f : 56.5f);

        for (int i = 0; i < 6; ++i)
            for (int solo = 0; solo < 2; ++solo)
            {
                auto* b = buttons.add(new SynthOnOffButton(solo ? "S" : "M", "", SynthOnOffButton::ButtonSize::Small,
                                                           SynthTheme::Buchla,
                                                           solo ? BuchlaSwitchColor::Orange : BuchlaSwitchColor::Charcoal));
                addAndMakeVisible(b);
                place(*b, (lcdX + (float) i * lcdDx + 0.9f) * mm, (9.6f + (float) (solo + 1) * 3.98f - 0.6f) * mm,
                      (lcdDx - 1.8f) * mm, 3.4f * mm, 1);
                links.add(new juce::AudioProcessorValueTreeState::ButtonAttachment(
                    apvts, juce::String(solo ? "MIX_SOLO_" : "MIX_MUTE_") + juce::String(i + 1), *b));
            }

        const char* lcd[] = { "IN 1", "IN 2", "IN 3", "N", "1X2", "2x3" };
        const char* names[] = { "IN 1", "IN 2", "IN 3", "NOISE", "RM 1x2", "RM 2x3", "COLOR", "GAIN" };
        auto previous = paintLabels;
        paintLabels = [=](juce::Graphics& g) {
            previous(g);
            g.setColour(juce::Colour(0xff0a0a0a));
            g.fillRoundedRectangle(4.09f * mm, 8.6f * mm, 52.8f * mm, 21.9f * mm, 3.0f);
            for (int i = 0; i < 6; ++i)
                text(g, lcd[i], lcdX + ((float) i + 0.5f) * lcdDx, 12.6f, lcdDx, 8.0f, juce::Colour(0xffd8d5ce));
            for (int i = 0; i < 8; ++i)
                text(g, names[i], column(i % 4), (i < 4 ? 38.5f : 56.5f) + 8.573f, 14.0f);
        };
    }

private:
    static constexpr float lcdX = 5.09f, lcdDx = 8.46f;
    juce::OwnedArray<SynthOnOffButton> buttons;
    juce::OwnedArray<juce::AudioProcessorValueTreeState::ButtonAttachment> links;
};

class FilterView : public SurgeView
{
public:
    explicit FilterView(juce::AudioProcessorValueTreeState& state) : SurgeView(state, "FILTER"), display(state)
    {
        addAndMakeVisible(display);
        place(display, 4.98f * mm, 9.35f * mm, 51.0f * mm, 31.0f * mm, 1);
        knob("VCF_FREQUENCY", BuchlaKnobRole::Frequency, 16, 16.48f, 63.0f);
        knob("VCF_RESONANCE", BuchlaKnobRole::Filter, 9, column(2), 55.0f);
        knob("VCF_MIX", BuchlaKnobRole::Balance, 9, column(3), 55.0f);
        knob("VCF_IN_GAIN", BuchlaKnobRole::Level, 9, column(2), 71.0f);
        knob("VCF_OUT_GAIN", BuchlaKnobRole::Level, 9, column(3), 71.0f);
        onContextMenu = [this] { showOptionsMenu(apvts); };

        auto previous = paintLabels;
        paintLabels = [=](juce::Graphics& g) {
            previous(g);
            text(g, "FREQUENCY", 16.48f, 76.0f, 28.0f);
            text(g, "RES", column(2), 63.573f, 14.0f);
            text(g, "MIX", column(3), 63.573f, 14.0f);
            text(g, "DRIVE", column(2), 79.573f, 14.0f);
            text(g, "GAIN", column(3), 79.573f, 14.0f);
        };
    }

    // modello e sottotipo si scelgono anche cliccando sul display, come nell'originale
    void mouseDown(const juce::MouseEvent& e) override
    {
        const auto area = juce::Rectangle<float>(4.98f * mm, 9.35f * mm, 51.0f * mm, 35.5f * mm);
        if (e.mods.isPopupMenu() || area.contains(e.position))
            showOptionsMenu(apvts);
    }

private:
    VcfResponseDisplay display;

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
            juce::PopupMenu::Options().withTargetComponent(this),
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
