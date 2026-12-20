#pragma once
#include <JuceHeader.h>
#include <cmath>
#include "SynthTheme.h"
#include "SynthFaderLookAndFeel.h"
#include "MoogLed.h"

class SynthFader : public juce::Component
{
public:
    enum class ScaleType
    {
        ZeroToTen,      // 0, 2, 4, 6, 8, 10
        BipolarFour,    // -4, -2, 0, +2, +4
        BipolarOne,     // -1.0 to +1.0
        ZeroToOne       // 0.0 to 1.0
    };

    enum class FaderSize
    {
        Small,
        Medium,
        Large
    };

    SynthFader(const juce::String& labelText,
        ScaleType type = ScaleType::ZeroToTen,
        FaderSize sizePreset = FaderSize::Medium,
        SynthTheme initialTheme = SynthTheme::Moog,
        BuchlaCapColor buchlaColor = BuchlaCapColor::Orange,
        MoogLed::LedColor ledColour = MoogLed::LedColor::Amber)
        : title(labelText),
        scaleType(type),
        preset(sizePreset),
        currentTheme(initialTheme),
        laf(initialTheme, buchlaColor),
        statusLed(ledColour, "", MoogLed::LedSize::Small, true, initialTheme)
    {
        slider.setSliderStyle(juce::Slider::LinearVertical);
        slider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        slider.setRange(0.0, 10.0, 0.01);
        slider.setLookAndFeel(&laf);

        // Collega automaticamente l'intensità luminosa del LED al valore corrente del fader
        slider.onValueChange = [this]()
            {
                updateLedFromSliderValue();
            };

        slider.setValue(6.5, juce::dontSendNotification);
        addAndMakeVisible(slider);

        statusLed.setClickToToggle(false);
        addAndMakeVisible(statusLed);
        updateLedFromSliderValue();
    }

    ~SynthFader() override
    {
        slider.setLookAndFeel(nullptr);
    }

    void setTheme(SynthTheme newTheme)
    {
        if (currentTheme != newTheme)
        {
            currentTheme = newTheme;
            laf.setTheme(newTheme);
            statusLed.setTheme(newTheme);
            resized();
            repaint();
        }
    }

    SynthTheme getTheme() const noexcept { return currentTheme; }

    void setBuchlaCapColor(BuchlaCapColor newColor)
    {
        laf.setBuchlaCapColor(newColor);
        if (currentTheme == SynthTheme::Buchla)
            slider.repaint();
    }

    void setLedLit(bool isLit) { statusLed.setLit(isLit); }
    void setLedColor(MoogLed::LedColor col) { statusLed.setColor(col); }
    void setShowLed(bool shouldShow)
    {
        showLed = shouldShow;
        statusLed.setVisible(showLed);
        resized();
        repaint();
    }

    juce::Slider& getSlider() { return slider; }
    MoogLed& getLed() { return statusLed; }

    juce::Point<int> getPreferredSize() const
    {
        switch (preset)
        {
        case FaderSize::Small:  return { 116, 178 };
        case FaderSize::Large:  return { 156, 250 };
        case FaderSize::Medium:
        default:                  return { 136, 214 };
        }
    }
    void resized() override
    {
        auto bounds = getActiveBounds();
        bounds.removeFromTop(26);
        bounds.removeFromBottom(8);

        const bool isBuchla = (currentTheme == SynthTheme::Buchla);

        int sliderW = 42;
        int sliderX = isBuchla ? (bounds.getCentreX() - 16) : (bounds.getCentreX() - 26);
        slider.setBounds(sliderX, bounds.getY(), sliderW, bounds.getHeight());

        if (showLed)
        {
            int ledSize = 26;
            float travelTop = slider.getPositionOfValue(slider.getMaximum());
            float travelBot = slider.getPositionOfValue(slider.getMinimum());
            int travelCenterY = slider.getY() + int(std::round((travelTop + travelBot) * 0.5f));

            int ledX = isBuchla
                ? (slider.getX() - ledSize - 8)
                : (slider.getRight() + 14);

            statusLed.setBounds(ledX, travelCenterY - ledSize / 2, ledSize, ledSize);
        }
    }

    void paint(juce::Graphics& g) override
    {
        auto bounds = getActiveBounds().toFloat();
        const bool isBuchla = (currentTheme == SynthTheme::Buchla);
        auto textColour = isBuchla ? juce::Colour(0xff1a1918) : juce::Colour(0xffe6e1d6);

        // 1. TITOLO IN ALTO
        auto titleArea = bounds.removeFromTop(24.0f);
        g.setColour(textColour);
        g.setFont(juce::FontOptions(13.0f, juce::Font::bold));
        g.drawFittedText(title, titleArea.toNearestInt(), juce::Justification::centredBottom, 1);

        // 2. GEOMETRIA SCALA GRADUATA ALLINEATA ALLA CORSA REALE DEL SLIDER
        auto sliderBounds = slider.getBounds().toFloat();
        float topY = sliderBounds.getY() + slider.getPositionOfValue(slider.getMaximum());
        float botY = sliderBounds.getY() + slider.getPositionOfValue(slider.getMinimum());

        float guideX = isBuchla ? (sliderBounds.getRight() + 3.0f) : (sliderBounds.getX() - 3.0f);
        g.setColour(textColour.withAlpha(isBuchla ? 0.55f : 0.65f));
        g.drawLine(guideX, topY, guideX, botY, 1.0f);

        auto drawStep = [&](float normPos, const juce::String& label, bool isMinor)
            {
                float yPos = juce::jmap(normPos, botY, topY);
                float tickLen = isMinor ? 4.0f : 7.5f;
                float tickThick = isMinor ? 1.0f : 1.45f;

                g.setColour(textColour);
                if (isBuchla)
                {
                    float x1 = guideX;
                    float x2 = guideX + tickLen;
                    g.drawLine(x1, yPos, x2, yPos, tickThick);

                    if (label.isNotEmpty())
                    {
                        g.setFont(juce::FontOptions(11.0f, juce::Font::bold));
                        g.drawText(label, int(x2 + 4.0f), int(yPos - 8.0f), 26, 16, juce::Justification::centredLeft, false);
                    }
                }
                else
                {
                    float x1 = guideX - tickLen;
                    float x2 = guideX;
                    g.drawLine(x1, yPos, x2, yPos, tickThick);

                    if (label.isNotEmpty())
                    {
                        g.setFont(juce::FontOptions(11.0f, juce::Font::bold));
                        g.drawText(label, int(x1 - 28.0f), int(yPos - 8.0f), 24, 16, juce::Justification::centredRight, false);
                    }
                }
            };

        if (scaleType == ScaleType::BipolarFour)
        {
            const juce::String labels[] = { "-4", "", "-2", "", "0", "", "+2", "", "+4" };
            for (int i = 0; i <= 8; ++i)
                drawStep(i / 8.0f, labels[i], (i % 2 != 0));
        }
        else if (scaleType == ScaleType::BipolarOne)
        {
            const juce::String labels[] = { "-1", "", "-0.5", "", "0", "", "+0.5", "", "+1" };
            for (int i = 0; i <= 8; ++i)
                drawStep(i / 8.0f, labels[i], (i % 2 != 0));
        }
        else if (scaleType == ScaleType::ZeroToOne)
        {
            const juce::String labels[] = { "0", "", "0.2", "", "0.4", "", "0.6", "", "0.8", "", "1" };
            for (int i = 0; i <= 10; ++i)
                drawStep(i / 10.0f, labels[i], (i % 2 != 0));
        }
        else
        {
            const juce::String labels[] = { "0", "", "2", "", "4", "", "6", "", "8", "", "10" };
            for (int i = 0; i <= 10; ++i)
                drawStep(i / 10.0f, labels[i], (i % 2 != 0));
        }
    }

private:
    juce::String title;
    ScaleType scaleType;
    FaderSize preset;
    SynthTheme currentTheme = SynthTheme::Moog;
    bool showLed = true;

    SynthFaderLookAndFeel laf;
    juce::Slider slider;
    MoogLed statusLed;

    void updateLedFromSliderValue()
    {
        double minV = slider.getMinimum();
        double maxV = slider.getMaximum();
        double span = maxV - minV;
        float norm = (span > 0.0) ? float((slider.getValue() - minV) / span) : 0.0f;

        statusLed.setBrightness(norm);
    }


    juce::Rectangle<int> getActiveBounds() const
    {
        auto pref = getPreferredSize();
        int w = juce::jmin(getWidth(), pref.x);
        int h = juce::jmin(getHeight(), pref.y);
        return getLocalBounds().withSizeKeepingCentre(w, h);
    }

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SynthFader)
};
