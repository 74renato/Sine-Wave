#pragma once
#include <JuceHeader.h>
#include <cmath>
#include "SynthTheme.h"

class SynthFaderLookAndFeel : public juce::LookAndFeel_V4
{
public:
    SynthFaderLookAndFeel(SynthTheme initialTheme = SynthTheme::Moog,
        BuchlaCapColor initialColor = BuchlaCapColor::Orange)
        : currentTheme(initialTheme), capColor(initialColor)
    {
    }

    void setTheme(SynthTheme newTheme) { currentTheme = newTheme; }
    SynthTheme getTheme() const noexcept { return currentTheme; }

    void setBuchlaCapColor(BuchlaCapColor newColor) { capColor = newColor; }
    BuchlaCapColor getBuchlaCapColor() const noexcept { return capColor; }

    // Garantisce che JUCE lasci sempre spazio sufficiente in alto e in basso per l'intero cappuccio 3D + ombra
    int getSliderThumbRadius(juce::Slider& slider) override
    {
        const bool isBuchla = (currentTheme == SynthTheme::Buchla);
        float capW = juce::jlimit(22.0f, 34.0f, float(slider.getWidth()) * 0.68f);
        float capH = capW * (isBuchla ? 1.48f : 1.54f);
        return int(std::ceil(capH * 0.5f)) + 5;
    }

    void drawLinearSlider(juce::Graphics& g, int x, int y, int width, int height,
        float sliderPos, float minSliderPos, float maxSliderPos,
        const juce::Slider::SliderStyle, juce::Slider& slider) override
    {
        juce::ignoreUnused(minSliderPos, maxSliderPos);
        ensureSatinGrainImage();

        const bool isBuchla = (currentTheme == SynthTheme::Buchla);
        auto trackArea = juce::Rectangle<float>(float(x), float(y), float(width), float(height));
        float cx = trackArea.getCentreX();

        // Calcolo deterministico della corsa utile dai bounds reali del slider e dal thumbRadius
        float thumbR = float(getSliderThumbRadius(slider));
        float topY = trackArea.getY() + thumbR;
        float botY = trackArea.getBottom() - thumbR;
        float slotW = isBuchla ? 6.4f : 7.0f;

        // La rotaia nera centrale attraversa tutta la corsa tra 0 e 10
        float railTop = topY - 6.0f;
        float railBot = botY + 6.0f;
        auto slotRect = juce::Rectangle<float>(cx - slotW * 0.5f, railTop, slotW, juce::jmax(12.0f, railBot - railTop));


        // 1. RAIL CENTRALE NERO INCASSATO (SLOT CON SMUSSO E OCCLUSIONE INTERNA)
        {
            // Rim light morbido inciso sul pannello attorno al rail
            g.setColour(isBuchla ? juce::Colours::white.withAlpha(0.65f) : juce::Colour(0xff6b6862).withAlpha(0.55f));
            g.drawRoundedRectangle(slotRect.translated(0.6f, 0.7f), slotW * 0.5f, 0.95f);

            // Bordo di occlusione esterno del rail
            g.setColour(isBuchla ? juce::Colour(0xff2b2926).withAlpha(0.88f) : juce::Colours::black.withAlpha(0.92f));
            g.drawRoundedRectangle(slotRect.expanded(0.6f), slotW * 0.5f + 0.35f, 1.15f);

            // Pozzetto nero profondo del rail centrale
            juce::ColourGradient slotGrad(
                juce::Colour(0xff040404), slotRect.getX(), slotRect.getY(),
                juce::Colour(0xff1a1918), slotRect.getRight(), slotRect.getY(), false);
            slotGrad.addColour(0.45, juce::Colour(0xff070706));
            g.setGradientFill(slotGrad);
            g.fillRoundedRectangle(slotRect, slotW * 0.5f);

            // Guida metallica interna al fondo della fenditura
            g.setColour(juce::Colour(0xff42403c).withAlpha(0.50f));
            g.drawLine(cx + 0.7f, slotRect.getY() + 3.0f, cx + 0.7f, slotRect.getBottom() - 3.0f, 0.85f);
        }

        // 2. CAPPUCCIO FADER 3D PBR
        float capW = juce::jlimit(22.0f, 34.0f, trackArea.getWidth() * 0.68f);
        float capH = capW * (isBuchla ? 1.48f : 1.54f);
        auto capRect = juce::Rectangle<float>(cx - capW * 0.5f, sliderPos - capH * 0.5f, capW, capH);

        if (isBuchla)
            drawBuchlaFaderCap(g, capRect);
        else
            drawMoogFaderCap(g, capRect);
    }

private:
    SynthTheme currentTheme = SynthTheme::Moog;
    BuchlaCapColor capColor = BuchlaCapColor::Orange;
    juce::Image cachedSatinGrain;

    void ensureSatinGrainImage()
    {
        if (cachedSatinGrain.isValid())
            return;

        const int size = 64;
        cachedSatinGrain = juce::Image(juce::Image::ARGB, size, size, true);
        juce::Image::BitmapData data(cachedSatinGrain, juce::Image::BitmapData::writeOnly);

        juce::Random rng(2028);
        for (int y = 0; y < size; ++y)
        {
            uint8_t* row = data.getLinePointer(y);
            for (int x = 0; x < size; ++x)
            {
                float n = rng.nextFloat();
                uint8_t v = (n > 0.5f) ? 255 : 0;
                uint8_t a = (uint8_t)(std::abs(n - 0.5f) * 2.0f * 150.0f);
                juce::PixelARGB* px = reinterpret_cast<juce::PixelARGB*>(row + x * data.pixelStride);
                px->setARGB(a, v, v, v);
            }
        }
    }

    juce::Colour getBuchlaAccentColour() const noexcept
    {
        switch (capColor)
        {
        case BuchlaCapColor::Red:      return juce::Colour(0xffcf2e24);
        case BuchlaCapColor::Blue:     return juce::Colour(0xff1e78d6);
        case BuchlaCapColor::Yellow:   return juce::Colour(0xffe6b822);
        case BuchlaCapColor::White:    return juce::Colour(0xffeae6dc);
        case BuchlaCapColor::Charcoal: return juce::Colour(0xff383735);
        case BuchlaCapColor::Orange:
        default:                       return juce::Colour(0xffe35a1e);
        }
    }
    void drawMoogFaderCap(juce::Graphics& g, juce::Rectangle<float> capRect)
    {
        const float r = 3.2f;

        // Livello 1: Occlusione di contatto + ombra portata sul pannello (-45°)
        {
            juce::Path shadowPath;
            shadowPath.addRoundedRectangle(capRect, r);

            juce::DropShadow castShadow(juce::Colours::black.withAlpha(0.88f), 7, { 3, 4 });
            castShadow.drawForPath(g, shadowPath);

            juce::DropShadow contactShadow(juce::Colours::black.withAlpha(0.95f), 3, { 1, 2 });
            contactShadow.drawForPath(g, shadowPath);

            g.setColour(juce::Colours::black.withAlpha(0.95f));
            g.drawRoundedRectangle(capRect.expanded(0.5f), r + 0.3f, 1.1f);
        }

        // Livello 2: Corpo esterno smussato in plastica satinata scura
        {
            g.saveState();
            juce::Path outerClip;
            outerClip.addRoundedRectangle(capRect, r);
            g.reduceClipRegion(outerClip);

            juce::ColourGradient sideGrad(
                juce::Colour(0xff636069), capRect.getX(), capRect.getY(),
                juce::Colour(0xff100f12), capRect.getRight(), capRect.getBottom(), false);
            sideGrad.addColour(0.35, juce::Colour(0xff38373d));
            sideGrad.addColour(0.75, juce::Colour(0xff18171b));
            g.setGradientFill(sideGrad);
            g.fillRoundedRectangle(capRect, r);

            if (cachedSatinGrain.isValid())
            {
                g.setTiledImageFill(cachedSatinGrain, int(capRect.getX()), int(capRect.getY()), 0.03f);
                g.fillRoundedRectangle(capRect, r);
            }
            g.restoreState();

            juce::ColourGradient outerRim(
                juce::Colour(0xff9c99a3).withAlpha(0.72f), capRect.getX(), capRect.getY(),
                juce::Colour(0xff0d0c0f).withAlpha(0.90f), capRect.getRight(), capRect.getBottom(), false);
            g.setGradientFill(outerRim);
            g.drawRoundedRectangle(capRect.reduced(0.45f), r - 0.3f, 0.95f);
        }

        // Livello 3: Piano superiore sagomato a sella (concavità centrale + rim light)
        auto topRect = capRect.reduced(3.2f, 3.8f);
        {
            g.saveState();
            juce::Path topClip;
            topClip.addRoundedRectangle(topRect, 2.0f);
            g.reduceClipRegion(topClip);

            juce::ColourGradient saddleGrad(
                juce::Colour(0xff4a4850), topRect.getX(), topRect.getY(),
                juce::Colour(0xff3b3940), topRect.getX(), topRect.getBottom(), false);
            saddleGrad.addColour(0.22, juce::Colour(0xff29282d));
            saddleGrad.addColour(0.50, juce::Colour(0xff19181c));
            saddleGrad.addColour(0.78, juce::Colour(0xff2c2b30));
            g.setGradientFill(saddleGrad);
            g.fillRect(topRect);

            if (cachedSatinGrain.isValid())
            {
                g.setTiledImageFill(cachedSatinGrain, int(topRect.getX()), int(topRect.getY()), 0.032f);
                g.fillRect(topRect);
            }
            g.restoreState();

            juce::ColourGradient topRim(
                juce::Colour(0xff827f8a).withAlpha(0.55f), topRect.getX(), topRect.getY(),
                juce::Colour(0xff121114).withAlpha(0.75f), topRect.getRight(), topRect.getBottom(), false);
            g.setGradientFill(topRim);
            g.drawRoundedRectangle(topRect, 2.0f, 0.85f);
        }

        // Livello 4: Linea bianca centrale incisa ad alto contrasto
        float cy = capRect.getCentreY();
        float lineX1 = topRect.getX() + 1.5f;
        float lineX2 = topRect.getRight() - 1.5f;

        g.setColour(juce::Colours::black.withAlpha(0.85f));
        g.fillRoundedRectangle(lineX1, cy - 1.5f, lineX2 - lineX1, 3.2f, 1.0f);

        g.setColour(juce::Colour(0xfffaf8f2));
        g.fillRoundedRectangle(lineX1, cy - 1.15f, lineX2 - lineX1, 2.3f, 0.9f);
    }

    void drawBuchlaFaderCap(juce::Graphics& g, juce::Rectangle<float> capRect)
    {
        const float r = 2.6f;

        // Livello 1: Occlusione di contatto + ombra portata calibrata su alluminio chiaro
        {
            juce::Path shadowPath;
            shadowPath.addRoundedRectangle(capRect, r);

            juce::DropShadow castShadow(juce::Colours::black.withAlpha(0.62f), 6, { 3, 4 });
            castShadow.drawForPath(g, shadowPath);

            juce::DropShadow contactShadow(juce::Colours::black.withAlpha(0.85f), 2, { 1, 2 });
            contactShadow.drawForPath(g, shadowPath);

            g.setColour(juce::Colour(0xff0a0a09).withAlpha(0.95f));
            g.drawRoundedRectangle(capRect.expanded(0.5f), r + 0.3f, 1.1f);
        }

        // Livello 2: Corpo nero anodizzato con zigrinatura orizzontale 3D superiore e inferiore
        {
            g.saveState();
            juce::Path outerClip;
            outerClip.addRoundedRectangle(capRect, r);
            g.reduceClipRegion(outerClip);

            juce::ColourGradient bodyGrad(
                juce::Colour(0xff52504d), capRect.getX(), capRect.getY(),
                juce::Colour(0xff0d0c0b), capRect.getRight(), capRect.getBottom(), false);
            bodyGrad.addColour(0.45, juce::Colour(0xff262523));
            g.setGradientFill(bodyGrad);
            g.fillRoundedRectangle(capRect, r);

            if (cachedSatinGrain.isValid())
            {
                g.setTiledImageFill(cachedSatinGrain, int(capRect.getX()), int(capRect.getY()), 0.03f);
                g.fillRoundedRectangle(capRect, r);
            }

            const float stepY = 3.2f;
            for (float yPos = capRect.getY() + 3.0f; yPos < capRect.getBottom() - 2.5f; yPos += stepY)
            {
                g.setColour(juce::Colours::white.withAlpha(0.18f));
                g.drawLine(capRect.getX() + 1.2f, yPos, capRect.getRight() - 1.2f, yPos, 0.85f);

                g.setColour(juce::Colours::black.withAlpha(0.68f));
                g.drawLine(capRect.getX() + 1.2f, yPos + 1.2f, capRect.getRight() - 1.2f, yPos + 1.2f, 1.0f);
            }

            g.restoreState();

            juce::ColourGradient outerRim(
                juce::Colour(0xff9c9992).withAlpha(0.80f), capRect.getX(), capRect.getY(),
                juce::Colour(0xff0a0a09).withAlpha(0.92f), capRect.getRight(), capRect.getBottom(), false);
            g.setGradientFill(outerRim);
            g.drawRoundedRectangle(capRect.reduced(0.4f), r - 0.2f, 0.95f);
        }

        // Livello 3: Inserto centrale colorato anodizzato incassato
        auto insertRect = capRect.reduced(2.6f, capRect.getHeight() * 0.24f);
        const auto baseCol = getBuchlaAccentColour();
        {
            g.setColour(juce::Colour(0xff050505));
            g.fillRoundedRectangle(insertRect.expanded(0.8f), 1.8f);

            g.saveState();
            juce::Path insClip;
            insClip.addRoundedRectangle(insertRect, 1.5f);
            g.reduceClipRegion(insClip);

            juce::ColourGradient insGrad(
                baseCol.brighter(0.32f), insertRect.getX(), insertRect.getY(),
                baseCol.darker(0.38f), insertRect.getRight(), insertRect.getBottom(), false);
            insGrad.addColour(0.45, baseCol);
            g.setGradientFill(insGrad);
            g.fillRect(insertRect);

            if (cachedSatinGrain.isValid())
            {
                g.setTiledImageFill(cachedSatinGrain, int(insertRect.getX()), int(insertRect.getY()), 0.028f);
                g.fillRect(insertRect);
            }
            g.restoreState();

            juce::ColourGradient insRim(
                juce::Colours::white.withAlpha(0.75f), insertRect.getX(), insertRect.getY(),
                juce::Colours::black.withAlpha(0.75f), insertRect.getRight(), insertRect.getBottom(), false);
            g.setGradientFill(insRim);
            g.drawRoundedRectangle(insertRect, 1.5f, 0.85f);
        }

        // Livello 4: Tacca bianca centrale ad alto contrasto
        const bool isLightCap = (capColor == BuchlaCapColor::White || capColor == BuchlaCapColor::Yellow);
        float cy = capRect.getCentreY();
        float lineX1 = insertRect.getX() + 1.5f;
        float lineX2 = insertRect.getRight() - 1.5f;

        g.setColour(isLightCap ? juce::Colours::white.withAlpha(0.55f) : juce::Colours::black.withAlpha(0.78f));
        g.fillRoundedRectangle(lineX1, cy - 1.45f, lineX2 - lineX1, 3.1f, 0.9f);

        g.setColour(isLightCap ? juce::Colour(0xff141413) : juce::Colour(0xfffaf8f2));
        g.fillRoundedRectangle(lineX1, cy - 1.1f, lineX2 - lineX1, 2.2f, 0.85f);
    }
};
