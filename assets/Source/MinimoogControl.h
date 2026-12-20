#pragma once
#include <JuceHeader.h>
#include "SynthTheme.h"
#include "MinimoogKnobLookAndFeel.h"
#include "BuchlaKnobLookAndFeel.h"

class MinimoogControl : public juce::Component
{
public:
    enum class ScaleType
    {
        ZeroToTen,      // 0, 2, 4, 6, 8, 10
        BipolarFour,    // -4, -2, 0, 2, 4
        TimeEnvelope    // 10, 200, 600, 1, 5, 10 + M-SEC. / SEC.
    };

    enum class ControlSize
    {
        Small,
        Medium,
        Large
    };

    MinimoogControl(const juce::String& labelText,
        ScaleType type,
        ControlSize sizePreset = ControlSize::Medium,
        SynthTheme initialTheme = SynthTheme::Moog,
        BuchlaCapColor buchlaColor = BuchlaCapColor::Red)
        : title(labelText),
        scaleType(type),
        preset(sizePreset),
        currentTheme(initialTheme),
        buchlaLaf(buchlaColor)
    {
        slider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        slider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        applyLookAndFeel();
        addAndMakeVisible(slider);
    }

    ~MinimoogControl() override
    {
        slider.setLookAndFeel(nullptr);
    }

    void setTheme(SynthTheme newTheme)
    {
        if (currentTheme != newTheme)
        {
            currentTheme = newTheme;
            applyLookAndFeel();
            repaint();
        }
    }

    SynthTheme getTheme() const noexcept { return currentTheme; }

    void setBuchlaCapColor(BuchlaCapColor newColor)
    {
        buchlaLaf.setCapColor(newColor);
        if (currentTheme == SynthTheme::Buchla)
            slider.repaint();
    }

    juce::Slider& getSlider() { return slider; }

    juce::Point<int> getPreferredSize() const
    {
        switch (preset)
        {
        case ControlSize::Small:  return { 105, 125 };
        case ControlSize::Large:  return { 165, 185 };
        case ControlSize::Medium:
        default:                  return { 135, 155 };
        }
    }

    void paint(juce::Graphics& g) override
    {
        auto bounds = getActiveBounds().toFloat();
        const bool isBuchla = (currentTheme == SynthTheme::Buchla);
        auto textColour = isBuchla ? juce::Colour(0xff1a1918) : juce::Colour(0xffe6e1d6);

        // 1. TITOLO IN ALTO
        auto titleArea = bounds.removeFromTop(30.0f);
        g.setColour(textColour);
        g.setFont(juce::FontOptions(13.5f, juce::Font::bold));
        g.drawFittedText(title, titleArea.toNearestInt(), juce::Justification::centredBottom, 2);

        // 2. GEOMETRIA SCALA RADIALE
        auto knobArea = slider.getBounds().toFloat();
        auto center = knobArea.getCentre();
        float knobRadius = knobArea.getWidth() * 0.5f;

        auto rotaryParams = slider.getRotaryParameters();
        float startAngle = rotaryParams.startAngleRadians;
        float endAngle = rotaryParams.endAngleRadians;

        auto drawTickAndLabel = [&](float normPos, const juce::String& text, bool isDot = false)
            {
                float angle = startAngle + normPos * (endAngle - startAngle);
                float sinA = std::sin(angle);
                float cosA = -std::cos(angle);

                float innerR = knobRadius + 2.0f;
                float outerR = knobRadius + (isBuchla ? 7.5f : 6.5f);

                g.setColour(textColour);

                if (isDot && !isBuchla)
                {
                    float dotR = 1.5f;
                    float midR = (innerR + outerR) * 0.5f;
                    g.fillEllipse(center.x + sinA * midR - dotR, center.y + cosA * midR - dotR, dotR * 2.0f, dotR * 2.0f);
                }
                else
                {
                    float tickLen = (isDot && isBuchla) ? (outerR - innerR) * 0.65f : (outerR - innerR);
                    float tickThick = (isDot && isBuchla) ? 1.15f : 1.5f;
                    g.drawLine(center.x + sinA * innerR, center.y + cosA * innerR,
                        center.x + sinA * (innerR + tickLen), center.y + cosA * (innerR + tickLen), tickThick);
                }

                if (text.isNotEmpty())
                {
                    float textR = knobRadius + 16.5f;
                    float tx = center.x + sinA * textR;
                    float ty = center.y + cosA * textR;

                    g.setFont(juce::FontOptions(12.0f, juce::Font::bold));
                    g.drawText(text, int(tx - 18), int(ty - 9), 36, 18, juce::Justification::centred, false);
                }
            };

        // 3. DISEGNO SPECIFICO PER TIPO DI SCALA
        if (scaleType == ScaleType::ZeroToTen)
        {
            const juce::String labels[] = { "0", "", "2", "", "4", "", "6", "", "8", "", "10" };
            for (int i = 0; i <= 10; ++i)
                drawTickAndLabel(i / 10.0f, labels[i], (i % 2 != 0));
        }
        else if (scaleType == ScaleType::BipolarFour)
        {
            const juce::String labels[] = { "-4", "", "-2", "", "0", "", "2", "", "4" };
            for (int i = 0; i <= 8; ++i)
                drawTickAndLabel(i / 8.0f, labels[i], (i % 2 != 0));
        }
        else if (scaleType == ScaleType::TimeEnvelope)
        {
            const juce::String labels[] = { "10", "", "200", "", "600", "", "1", "", "5", "", "10" };
            for (int i = 0; i <= 10; ++i)
                drawTickAndLabel(i / 10.0f, labels[i], (i % 2 != 0));

            g.setFont(juce::FontOptions(10.5f, juce::Font::bold));
            float bottomY = center.y + knobRadius + 14.0f;
            g.drawText("M-SEC.", int(center.x - 50), int(bottomY), 44, 15, juce::Justification::centredRight);
            g.drawText("SEC.", int(center.x + 8), int(bottomY), 38, 15, juce::Justification::centredLeft);
        }
    }

    void resized() override
    {
        auto bounds = getActiveBounds();
        bounds.removeFromTop(32);

        int maxKnob = juce::jmin(bounds.getWidth(), bounds.getHeight()) - 38;
        int knobSize = juce::jlimit(56, 120, maxKnob);
        slider.setBounds(bounds.withSizeKeepingCentre(knobSize, knobSize));
    }

private:
    juce::String title;
    ScaleType scaleType;
    ControlSize preset;
    SynthTheme currentTheme = SynthTheme::Moog;
    MinimoogKnobLookAndFeel moogLaf;
    BuchlaKnobLookAndFeel buchlaLaf;
    juce::Slider slider;

    void applyLookAndFeel()
    {
        if (currentTheme == SynthTheme::Buchla)
            slider.setLookAndFeel(&buchlaLaf);
        else
            slider.setLookAndFeel(&moogLaf);

        slider.repaint();
    }

    juce::Rectangle<int> getActiveBounds() const
    {
        auto pref = getPreferredSize();
        int w = juce::jmin(getWidth(), pref.x);
        int h = juce::jmin(getHeight(), pref.y);
        return getLocalBounds().withSizeKeepingCentre(w, h);
    }

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MinimoogControl)
};

