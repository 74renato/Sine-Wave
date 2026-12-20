#pragma once
#include <JuceHeader.h>
#include "SynthTheme.h"
#include "MoogPointerLookAndFeel.h"
#include "BuchlaPointerLookAndFeel.h"

class MoogRotarySelector : public juce::Component
{
public:
    enum class SelectorMode
    {
        TextLabels,     // Etichette testuali (es. "LO", "32'", "16'", "8'", "4'", "2'")
        WaveformIcons   // Simboli vettoriali: Triangolo, Dente di sega, Quadra, Impulso
    };

    enum class SelectorSize
    {
        Small,
        Medium,
        Large
    };

    MoogRotarySelector(const juce::String& labelText,
        const juce::StringArray& items,
        SelectorSize sizePreset = SelectorSize::Medium,
        SynthTheme initialTheme = SynthTheme::Moog,
        BuchlaCapColor buchlaColor = BuchlaCapColor::Blue)
        : title(labelText),
        mode(SelectorMode::TextLabels),
        labels(items),
        preset(sizePreset),
        currentTheme(initialTheme),
        buchlaLaf(buchlaColor)
    {
        setupSlider(juce::jmax(2, labels.size()));
    }

    MoogRotarySelector(const juce::String& labelText,
        SelectorMode iconMode,
        SelectorSize sizePreset = SelectorSize::Medium,
        SynthTheme initialTheme = SynthTheme::Moog,
        BuchlaCapColor buchlaColor = BuchlaCapColor::Blue)
        : title(labelText),
        mode(iconMode),
        preset(sizePreset),
        currentTheme(initialTheme),
        buchlaLaf(buchlaColor)
    {
        if (mode == SelectorMode::WaveformIcons)
            setupSlider(4);
        else
        {
            labels = { "1", "2", "3", "4" };
            setupSlider(4);
        }
    }

    ~MoogRotarySelector() override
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
    int getSelectedIndex() const { return int(std::round(slider.getValue())); }

    void setSelectedIndex(int index, juce::NotificationType notification = juce::sendNotification)
    {
        slider.setValue(juce::jlimit(0, numPositions - 1, index), notification);
    }

    std::function<void(int)> onSelectionChange;

    juce::Point<int> getPreferredSize() const
    {
        switch (preset)
        {
        case SelectorSize::Small:  return { 134, 138 };
        case SelectorSize::Large:  return { 196, 198 };
        case SelectorSize::Medium:
        default:                  return { 168, 168 };
        }
    }

    void resized() override
    {
        auto bounds = getActiveBounds();
        bounds.removeFromTop(32);

        int maxKnob = juce::jmin(bounds.getWidth(), bounds.getHeight()) - 52;
        int knobSize = juce::jlimit(54, 114, maxKnob);
        slider.setBounds(bounds.withSizeKeepingCentre(knobSize, knobSize));
    }
    void paint(juce::Graphics& g) override
    {
        auto bounds = getActiveBounds().toFloat();
        const bool isBuchla = (currentTheme == SynthTheme::Buchla);
        auto textColour = isBuchla ? juce::Colour(0xff1a1918) : juce::Colour(0xffe6e1d6);

        auto titleArea = bounds.removeFromTop(30.0f);
        g.setColour(textColour);
        g.setFont(juce::FontOptions(13.5f, juce::Font::bold));
        g.drawFittedText(title, titleArea.toNearestInt(), juce::Justification::centredBottom, 2);

        auto knobArea = slider.getBounds().toFloat();
        auto center = knobArea.getCentre();
        float knobRadius = knobArea.getWidth() * 0.5f;

        auto rotaryParams = slider.getRotaryParameters();
        float startAngle = rotaryParams.startAngleRadians;
        float endAngle = rotaryParams.endAngleRadians;

        for (int i = 0; i < numPositions; ++i)
        {
            float normPos = (numPositions > 1) ? (float(i) / float(numPositions - 1)) : 0.5f;
            float angle = startAngle + normPos * (endAngle - startAngle);
            float sinA = std::sin(angle);
            float cosA = -std::cos(angle);

            if (!isBuchla || mode == SelectorMode::TextLabels)
            {
                float innerR = knobRadius + 2.5f;
                float outerR = knobRadius + 8.5f;
                g.setColour(textColour);
                g.drawLine(center.x + sinA * innerR, center.y + cosA * innerR,
                    center.x + sinA * outerR, center.y + cosA * outerR, 1.7f);
            }

            float itemR = knobRadius + (isBuchla && mode == SelectorMode::WaveformIcons ? 16.5f : 19.0f);
            float ix = center.x + sinA * itemR;
            float iy = center.y + cosA * itemR;

            if (mode == SelectorMode::TextLabels && i < labels.size())
            {
                g.setColour(textColour);
                g.setFont(juce::FontOptions(11.5f, juce::Font::bold));
                g.drawText(labels[i], int(ix - 20), int(iy - 9), 40, 18, juce::Justification::centred, false);
            }
            else if (mode == SelectorMode::WaveformIcons)
            {
                drawWaveformIcon(g, i, ix, iy, textColour, isBuchla);
            }
        }
    }

private:
    juce::String title;
    SelectorMode mode;
    juce::StringArray labels;
    SelectorSize preset;
    SynthTheme currentTheme = SynthTheme::Moog;
    int numPositions = 4;

    MoogPointerLookAndFeel moogLaf;
    BuchlaPointerLookAndFeel buchlaLaf;
    juce::Slider slider;

    void applyLookAndFeel()
    {
        if (currentTheme == SynthTheme::Buchla)
            slider.setLookAndFeel(&buchlaLaf);
        else
            slider.setLookAndFeel(&moogLaf);

        slider.repaint();
    }

    void setupSlider(int positionsCount)
    {
        numPositions = juce::jmax(2, positionsCount);
        slider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        slider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        slider.setRange(0.0, double(numPositions - 1), 1.0);
        slider.setValue(0.0, juce::dontSendNotification);
        applyLookAndFeel();

        slider.setRotaryParameters(juce::degreesToRadians(225.0f),
            juce::degreesToRadians(495.0f),
            true);

        slider.onValueChange = [this]()
            {
                if (onSelectionChange)
                    onSelectionChange(getSelectedIndex());
            };

        addAndMakeVisible(slider);
    }

    void drawWaveformIcon(juce::Graphics& g, int index, float cx, float cy, juce::Colour col, bool circled) const
    {
        g.setColour(col);

        if (circled)
        {
            const float circleR = 9.5f;
            g.drawEllipse(cx - circleR, cy - circleR, circleR * 2.0f, circleR * 2.0f, 1.25f);
        }

        juce::Path wave;
        const float w = circled ? 11.0f : 13.0f;
        const float h = circled ? 7.0f : 8.0f;
        float x0 = cx - w * 0.5f;
        float y0 = cy - h * 0.5f;

        if (index == 0)
        {
            wave.startNewSubPath(x0, cy + h * 0.3f);
            wave.lineTo(x0 + w * 0.35f, y0);
            wave.lineTo(x0 + w * 0.70f, y0 + h);
            wave.lineTo(x0 + w, cy - h * 0.2f);
        }
        else if (index == 1)
        {
            wave.startNewSubPath(x0, y0 + h);
            wave.lineTo(x0 + w * 0.75f, y0);
            wave.lineTo(x0 + w * 0.75f, y0 + h);
            wave.lineTo(x0 + w, y0 + h * 0.65f);
        }
        else if (index == 2)
        {
            wave.startNewSubPath(x0, y0 + h);
            wave.lineTo(x0, y0);
            wave.lineTo(x0 + w * 0.5f, y0);
            wave.lineTo(x0 + w * 0.5f, y0 + h);
            wave.lineTo(x0 + w, y0 + h);
            wave.lineTo(x0 + w, y0);
        }
        else
        {
            wave.startNewSubPath(x0, y0 + h);
            wave.lineTo(x0 + w * 0.35f, y0 + h);
            wave.lineTo(x0 + w * 0.35f, y0);
            wave.lineTo(x0 + w * 0.65f, y0);
            wave.lineTo(x0 + w * 0.65f, y0 + h);
            wave.lineTo(x0 + w, y0 + h);
        }

        g.strokePath(wave, juce::PathStrokeType(1.5f, juce::PathStrokeType::mitered, juce::PathStrokeType::rounded));
    }

    juce::Rectangle<int> getActiveBounds() const
    {
        auto pref = getPreferredSize();
        int w = juce::jmin(getWidth(), pref.x);
        int h = juce::jmin(getHeight(), pref.y);
        return getLocalBounds().withSizeKeepingCentre(w, h);
    }

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MoogRotarySelector)
};
