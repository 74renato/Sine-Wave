#pragma once
#include <JuceHeader.h>
#include "SynthTheme.h"
#include "BuchlaKnobLookAndFeel.h"
#include "BuchlaPointerLookAndFeel.h"
#include "MoogLed.h"
#include "MoogToggleSwitch.h"
#include "MoogRotarySelector.h"
#include "MinimoogControl.h"
#include "MinimoogRockerSwitch.h"
#include "SynthFader.h"
#include "SynthModulePanel.h"

enum class BuchlaKnobRole
{
    Frequency,
    Level,
    Modulation,
    EnvelopeTime,
    EnvelopeLevel,
    HarmonicShape,
    Balance,
    Filter,
    Phase
};

inline constexpr BuchlaCapColor getBuchlaCapColor(BuchlaKnobRole role) noexcept
{
    switch (role)
    {
    case BuchlaKnobRole::Frequency:     return BuchlaCapColor::Blue;
    case BuchlaKnobRole::Level:         return BuchlaCapColor::Orange;
    case BuchlaKnobRole::Modulation:    return BuchlaCapColor::Red;
    case BuchlaKnobRole::EnvelopeTime:  return BuchlaCapColor::Yellow;
    case BuchlaKnobRole::EnvelopeLevel: return BuchlaCapColor::Orange;
    case BuchlaKnobRole::HarmonicShape: return BuchlaCapColor::White;
    case BuchlaKnobRole::Balance:       return BuchlaCapColor::White;
    case BuchlaKnobRole::Filter:        return BuchlaCapColor::Charcoal;
    case BuchlaKnobRole::Phase:         return BuchlaCapColor::White;
    }

    return BuchlaCapColor::White;
}

// Knob Buchla con etichetta: usa questo per i parametri continui del plugin
class BuchlaKnob : public juce::Component
{
public:
    BuchlaKnob(const juce::String& name, BuchlaKnobRole role)
        : laf(getBuchlaCapColor(role))
    {
        slider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        slider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        slider.setLookAndFeel(&laf);
        slider.setRotaryParameters(juce::degreesToRadians(225.0f),
                                   juce::degreesToRadians(495.0f), true);
        addAndMakeVisible(slider);
        label.setText(name, juce::dontSendNotification);
        label.setJustificationType(juce::Justification::centred);
        label.setColour(juce::Label::textColourId, juce::Colour(0xff1a1918));
        label.setFont(juce::FontOptions(12.5f, juce::Font::bold));
        addAndMakeVisible(label);
    }
    ~BuchlaKnob() override { slider.setLookAndFeel(nullptr); }
    juce::Slider& getSlider() { return slider; }
    // Sposta solo l'etichetta (unita' Rack), per non finire sotto un pulsante originale
    void setLabelOffset(float x) { labelOffset = x; resized(); }
    void setRackLayoutScale(float scale)
    {
        rackLayoutScale = scale;
        resized();
    }
    void resized() override
    {
        auto b = getLocalBounds();
        if (rackLayoutScale > 0.0f)
        {
            int labelHeight = juce::roundToInt(20.0f * rackLayoutScale);
            int side = juce::jmin(b.getWidth(), b.getHeight() - labelHeight);
            slider.setBounds(b.removeFromTop(side).withSizeKeepingCentre(side, side));
            label.setBounds(b.removeFromTop(labelHeight)
                                .translated(juce::roundToInt(labelOffset * rackLayoutScale), 0));
            label.setFont(juce::FontOptions((labelOffset != 0.0f ? 7.5f : 9.0f) * rackLayoutScale, juce::Font::bold));
        }
        else
        {
            label.setBounds(b.removeFromTop(20));
            int side = juce::jmin(b.getWidth(), b.getHeight());
            slider.setBounds(b.withSizeKeepingCentre(side, side));
        }
    }
private:
    BuchlaKnobLookAndFeel laf;
    juce::Slider slider;
    juce::Label label;
    float rackLayoutScale = 0.0f;
    float labelOffset = 0.0f;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BuchlaKnob)
};

// Applica ricorsivamente il tema Buchla a qualsiasi controllo noto.
// Viene invocata automaticamente su ogni nuovo child aggiunto all'editor.
inline void applyBuchlaTheme(juce::Component& c)
{
    c.setPaintingIsUnclipped(true); // ombre fuori bounds senza righe di clipping
    if      (auto* p = dynamic_cast<SynthModulePanel*>(&c))     p->setTheme(SynthTheme::Buchla);
    else if (auto* p = dynamic_cast<MoogRotarySelector*>(&c))   p->setTheme(SynthTheme::Buchla);
    else if (auto* p = dynamic_cast<MinimoogControl*>(&c))      p->setTheme(SynthTheme::Buchla);
    else if (auto* p = dynamic_cast<SynthFader*>(&c))           p->setTheme(SynthTheme::Buchla);
    else if (auto* p = dynamic_cast<MoogToggleSwitch*>(&c))     p->setTheme(SynthTheme::Buchla);
    else if (auto* p = dynamic_cast<MinimoogRockerSwitch*>(&c)) p->setTheme(SynthTheme::Buchla);
    else if (auto* p = dynamic_cast<MoogLed*>(&c))              p->setTheme(SynthTheme::Buchla);
    for (auto* child : c.getChildren())
        applyBuchlaTheme(*child);
}
