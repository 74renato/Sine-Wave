#pragma once
// Disegno in unita' Rack (15 = 1 HP, altezza 380) con la grafica Buchla del progetto.
#include <JuceHeader.h>
#include <RackAssets.h>
#include "BuchlaGui.h"

inline juce::Image rackImage(const juce::String& resource)
{
    int size = 0;
    if (const char* data = RackAssets::getNamedResource(resource.toRawUTF8(), size))
        return juce::ImageCache::getFromMemory(data, size);
    return {};
}

// Knob Buchla di dimensione esatta (unita' Rack). Il LookAndFeel disegna con 4 px di margine:
// il componente e' piu' grande di 2 unita' per lato e disegnato a scala 2.
class RackKnob : public juce::Slider
{
public:
    explicit RackKnob(BuchlaKnobRole role) : laf(getBuchlaCapColor(role))
    {
        setSliderStyle(juce::Slider::RotaryVerticalDrag);
        setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        setLookAndFeel(&laf);
        setRotaryParameters(juce::degreesToRadians(225.0f), juce::degreesToRadians(495.0f), true);
        setMouseDragSensitivity(250);
        setPopupDisplayEnabled(true, false, nullptr);
        setPaintingIsUnclipped(true);
    }
    ~RackKnob() override { setLookAndFeel(nullptr); }

private:
    BuchlaKnobLookAndFeel laf;
};

class RackView : public juce::Component
{
public:
    // Il pannello e' disegnato una volta sola e tenuto in cache: muovere un knob non lo ridisegna.
    RackView(int hp, const juce::String& labelsResource)
        : widthUnits((float) hp * 15.0f), panel("", 1, true, SynthTheme::Buchla), labels(rackImage(labelsResource))
    {
        setSize((int) widthUnits, 380);
        panel.setFrameVisible(false);
        panel.setInterceptsMouseClicks(false, false);
        panel.setBufferedToImage(true);
        addAndMakeVisible(panel);
        place(panel, 0.0f, 0.0f, widthUnits, 380.0f, 2);

        layer.owner = this;
        layer.setInterceptsMouseClicks(false, false);
        layer.setBufferedToImage(true);
        addAndMakeVisible(layer);
        place(layer, 0.0f, 0.0f, widthUnits, 380.0f, 3);
    }

    const float widthUnits;
    std::function<void()> onContextMenu;

    void mouseDown(const juce::MouseEvent& e) override
    {
        if (e.mods.isPopupMenu() && onContextMenu)
            onContextMenu();
    }

    // Etichette aggiuntive del modulo, in unita' Rack (per i moduli Surge)
    std::function<void(juce::Graphics&)> paintLabels;

    static void place(juce::Component& c, float x, float y, float w, float h, int precision = 8)
    {
        const int iw = juce::jmax(1, juce::roundToInt(w)), ih = juce::jmax(1, juce::roundToInt(h));
        c.setBounds(0, 0, iw * precision, ih * precision);
        c.setTransform(juce::AffineTransform::scale(w / (float) (iw * precision), h / (float) (ih * precision))
                           .translated(x, y));
    }

    // Knob con il diametro del widget originale
    static void placeKnob(RackKnob& k, float x, float y, float diameter)
    {
        place(k, x - 2.0f, y - 2.0f, diameter + 4.0f, diameter + 4.0f, 2);
    }

private:
    struct Layer : juce::Component
    {
        RackView* owner = nullptr;
        void paint(juce::Graphics& g) override
        {
            const float s = (float) getWidth() / owner->widthUnits;
            g.addTransform(juce::AffineTransform::scale(s));
            g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
            if (owner->labels.isValid())
                g.drawImage(owner->labels, 0.0f, 0.0f, owner->widthUnits, 380.0f, 0, 0,
                            owner->labels.getWidth(), owner->labels.getHeight());
            if (owner->paintLabels)
                owner->paintLabels(g);
        }
    };

    SynthModulePanel panel;
    juce::Image labels;
    Layer layer;
};
