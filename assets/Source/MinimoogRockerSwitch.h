#pragma once
#include <JuceHeader.h>
#include <cmath>
#include "SynthTheme.h"

class MinimoogRockerSwitch : public juce::ToggleButton
{
public:
    enum class SwitchColor
    {
        Orange,
        Grey
    };

    enum class SwitchSize
    {
        Small,
        Medium,
        Large
    };

    MinimoogRockerSwitch(SwitchColor colorTheme = SwitchColor::Orange,
        const juce::String& onLabelText = "ON",
        SwitchSize sizePreset = SwitchSize::Medium,
        SynthTheme initialTheme = SynthTheme::Moog,
        BuchlaSwitchColor buchlaColorTheme = BuchlaSwitchColor::Orange)
        : theme(colorTheme),
        bottomLabel(onLabelText),
        preset(sizePreset),
        currentTheme(initialTheme),
        buchlaColor(buchlaColorTheme)
    {
        setClickingTogglesState(true);
    }

    void setTheme(SynthTheme newTheme)
    {
        if (currentTheme != newTheme)
        {
            currentTheme = newTheme;
            repaint();
        }
    }

    SynthTheme getTheme() const noexcept { return currentTheme; }

    void setBuchlaColor(BuchlaSwitchColor newColor)
    {
        if (buchlaColor != newColor)
        {
            buchlaColor = newColor;
            if (currentTheme == SynthTheme::Buchla)
                repaint();
        }
    }

    juce::Point<int> getPreferredSize() const
    {
        if (currentTheme == SynthTheme::Buchla)
        {
            switch (preset)
            {
            case SwitchSize::Small:  return { 46, 68 };
            case SwitchSize::Large:  return { 66, 96 };
            case SwitchSize::Medium:
            default:                  return { 54, 82 };
            }
        }

        switch (preset)
        {
        case SwitchSize::Small:  return { 54, 42 };
        case SwitchSize::Large:  return { 84, 60 };
        case SwitchSize::Medium:
        default:                  return { 68, 50 };
        }
    }

    void paintButton(juce::Graphics& g, bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override
    {
        auto pref = getPreferredSize();
        int activeW = juce::jmin(getWidth(), pref.x);
        int activeH = juce::jmin(getHeight(), pref.y);
        auto bounds = getLocalBounds().withSizeKeepingCentre(activeW, activeH).toFloat();

        ensurePlasticGrainImage();

        if (currentTheme == SynthTheme::Buchla)
        {
            paintBuchlaSwitch(g, bounds, shouldDrawButtonAsHighlighted, shouldDrawButtonAsDown);
            return;
        }

        bool isOn = getToggleState();

        float labelHeight = bottomLabel.isNotEmpty() ? 16.0f : 0.0f;
        auto switchOuter = bounds.withTrimmedBottom(labelHeight);

        float maxW = switchOuter.getWidth() - 4.0f;
        float maxH = switchOuter.getHeight() - 4.0f;
        float w = juce::jmin(maxW, maxH * 2.1f);
        float h = w / 2.1f;
        auto bezelRect = switchOuter.withSizeKeepingCentre(w, h);

        // 1. OCCLUSIONE DI CONTATTO + OMBRA PORTATA DELLA CORNICE SUL PANNELLO
        {
            juce::DropShadow shadow(juce::Colours::black.withAlpha(0.85f), 6, { 2, 3 });
            juce::Path bezelPath;
            bezelPath.addRoundedRectangle(bezelRect, 3.0f);
            shadow.drawForPath(g, bezelPath);

            g.setColour(juce::Colours::black.withAlpha(0.90f));
            g.drawRoundedRectangle(bezelRect.expanded(0.5f), 3.3f, 1.0f);
        }

        // 2. CORNICE ESTERNA RIALZATA (BEZEL CON MICRO-TEXTURE + DOPPIO SMUSSO)
        {
            g.saveState();
            juce::Path bezelClip;
            bezelClip.addRoundedRectangle(bezelRect, 3.0f);
            g.reduceClipRegion(bezelClip);

            juce::ColourGradient bezelGrad(juce::Colour(0xff2e2d2b), bezelRect.getX(), bezelRect.getY(),
                juce::Colour(0xff0d0c0b), bezelRect.getX(), bezelRect.getBottom(), false);
            g.setGradientFill(bezelGrad);
            g.fillRoundedRectangle(bezelRect, 3.0f);

            if (cachedPlasticGrain.isValid())
            {
                g.setTiledImageFill(cachedPlasticGrain, int(bezelRect.getX()), int(bezelRect.getY()), 0.025f);
                g.fillRoundedRectangle(bezelRect, 3.0f);
            }
            g.restoreState();

            juce::ColourGradient bezelRim(juce::Colour(0xff66635e).withAlpha(0.75f), bezelRect.getX(), bezelRect.getY(),
                juce::Colour(0xff171615).withAlpha(0.80f), bezelRect.getRight(), bezelRect.getBottom(), false);
            g.setGradientFill(bezelRim);
            g.drawRoundedRectangle(bezelRect.reduced(0.5f), 2.8f, 0.95f);
        }

        // 3. CAVITA' INTERNA SCURA (POZZETTO DEL TASTO CON BORDO DI RIENTRO)
        auto cavityRect = bezelRect.reduced(3.5f);
        g.setColour(juce::Colour(0xff050505));
        g.fillRoundedRectangle(cavityRect, 2.0f);

        g.setColour(juce::Colour(0xff292826).withAlpha(0.55f));
        g.drawRoundedRectangle(cavityRect.expanded(0.4f), 2.2f, 0.7f);

        // 4. PALETTE COLORI MOOG
        juce::Colour baseCol, brightCol, midCol, darkCol, rimHighlight;
        if (theme == SwitchColor::Orange)
        {
            brightCol = juce::Colour(0xfff06a24);
            baseCol = juce::Colour(0xffd65214);
            midCol = juce::Colour(0xffb53e0a);
            darkCol = juce::Colour(0xff752404);
            rimHighlight = juce::Colour(0xffffa673);
        }
        else
        {
            brightCol = juce::Colour(0xffd4d1c9);
            baseCol = juce::Colour(0xffb8b5ad);
            midCol = juce::Colour(0xff96938c);
            darkCol = juce::Colour(0xff5e5c57);
            rimHighlight = juce::Colour(0xfff0ede6);
        }

        if (shouldDrawButtonAsHighlighted)
        {
            brightCol = brightCol.brighter(0.06f);
            baseCol = baseCol.brighter(0.06f);
            midCol = midCol.brighter(0.06f);
        }

        // 5. GEOMETRIA PROSPETTICA REALE DEL BASCULANTE MOOG
        auto keyRect = cavityRect.reduced(1.2f);
        float xL = keyRect.getX();
        float xR = keyRect.getRight();
        float yT = keyRect.getY();
        float yB = keyRect.getBottom();
        float wKey = keyRect.getWidth();

        float bevelW = wKey * 0.14f;
        float c1 = isOn ? (xL + wKey * 0.56f) : (xL + wKey * 0.30f);
        float c2 = c1 + bevelW;

        float tiltInset = 2.0f;
        float yTL = isOn ? (yT + tiltInset) : (yT + 0.5f);
        float yBL = isOn ? (yB - tiltInset) : (yB - 0.5f);
        float yTR = isOn ? (yT + 0.5f) : (yT + tiltInset);
        float yBR = isOn ? (yB - 0.5f) : (yB - tiltInset);

        juce::Path leftFace;
        leftFace.startNewSubPath(xL, yTL);
        leftFace.lineTo(c1, yT);
        leftFace.lineTo(c1, yB);
        leftFace.lineTo(xL, yBL);
        leftFace.closeSubPath();

        juce::Path crestFacet;
        crestFacet.startNewSubPath(c1, yT);
        crestFacet.lineTo(c2, yT);
        crestFacet.lineTo(c2, yB);
        crestFacet.lineTo(c1, yB);
        crestFacet.closeSubPath();

        juce::Path rightFace;
        rightFace.startNewSubPath(c2, yT);
        rightFace.lineTo(xR, yTR);
        rightFace.lineTo(xR, yBR);
        rightFace.lineTo(c2, yB);
        rightFace.closeSubPath();

        if (isOn)
        {
            juce::ColourGradient gLeft(darkCol, xL, yT, baseCol, c1, yT, false);
            g.setGradientFill(gLeft);
            g.fillPath(leftFace);

            juce::ColourGradient gCrest(brightCol, c1, yT, baseCol, c2, yT, false);
            g.setGradientFill(gCrest);
            g.fillPath(crestFacet);

            juce::ColourGradient gRight(midCol, c2, yT, darkCol.darker(0.35f), xR, yT, false);
            g.setGradientFill(gRight);
            g.fillPath(rightFace);
        }
        else
        {
            juce::ColourGradient gLeft(darkCol.darker(0.35f), xL, yT, midCol, c1, yT, false);
            g.setGradientFill(gLeft);
            g.fillPath(leftFace);

            juce::ColourGradient gCrest(baseCol, c1, yT, brightCol, c2, yT, false);
            g.setGradientFill(gCrest);
            g.fillPath(crestFacet);

            juce::ColourGradient gRight(baseCol, c2, yT, darkCol, xR, yT, false);
            g.setGradientFill(gRight);
            g.fillPath(rightFace);
        }

        if (cachedPlasticGrain.isValid())
        {
            juce::Path fullKey;
            fullKey.addPath(leftFace);
            fullKey.addPath(crestFacet);
            fullKey.addPath(rightFace);

            g.saveState();
            g.reduceClipRegion(fullKey);
            g.setTiledImageFill(cachedPlasticGrain, int(xL), int(yT), 0.028f);
            g.fillPath(fullKey);
            g.restoreState();
        }

        if (isOn)
        {
            juce::ColourGradient occLeft(juce::Colours::black.withAlpha(0.65f), xL, yT,
                juce::Colours::transparentBlack, xL + 4.5f, yT, false);
            g.setGradientFill(occLeft);
            g.fillRect(xL, yTL, 4.5f, yBL - yTL);
        }
        else
        {
            juce::ColourGradient occRight(juce::Colours::transparentBlack, xR - 4.5f, yT,
                juce::Colours::black.withAlpha(0.65f), xR, yT, false);
            g.setGradientFill(occRight);
            g.fillRect(xR - 4.5f, yTR, 4.5f, yBR - yTR);
        }

        // 6. RIFLESSI SPECULARI SULLE PIEGHE E BORDI
        g.setColour(rimHighlight.withAlpha(isOn ? 0.60f : 0.30f));
        g.drawLine(c1, yT + 0.8f, c1, yB - 0.8f, 1.0f);

        g.setColour(rimHighlight.withAlpha(isOn ? 0.30f : 0.60f));
        g.drawLine(c2, yT + 0.8f, c2, yB - 0.8f, 1.0f);

        g.setColour(rimHighlight.withAlpha(0.42f));
        g.drawLine(xL + 1.0f, yTL + 0.8f, c1, yT + 0.8f, 0.9f);
        g.drawLine(c1, yT + 0.8f, c2, yT + 0.8f, 0.9f);
        g.drawLine(c2, yT + 0.8f, xR - 1.0f, yTR + 0.8f, 0.9f);

        g.setColour(juce::Colours::black.withAlpha(0.55f));
        g.drawLine(xL + 1.0f, yBL - 0.8f, c1, yB - 0.8f, 1.0f);
        g.drawLine(c1, yB - 0.8f, c2, yB - 0.8f, 1.0f);
        g.drawLine(c2, yB - 0.8f, xR - 1.0f, yBR - 0.8f, 1.0f);

        // 7. ETICHETTA "ON" IN BASSO A DESTRA
        if (bottomLabel.isNotEmpty())
        {
            auto textBounds = juce::Rectangle<float>(bezelRect.getCentreX(), bezelRect.getBottom() + 1.0f,
                bezelRect.getWidth() * 0.5f, labelHeight);
            g.setColour(juce::Colour(0xffe6e1d6));
            g.setFont(juce::FontOptions(11.5f, juce::Font::bold));
            g.drawText(bottomLabel, textBounds.toNearestInt(), juce::Justification::centred, false);
        }
    }

private:
    SwitchColor theme;
    juce::String bottomLabel;
    SwitchSize preset;
    SynthTheme currentTheme = SynthTheme::Moog;
    BuchlaSwitchColor buchlaColor = BuchlaSwitchColor::Orange;
    juce::Image cachedPlasticGrain;

    void paintBuchlaSwitch(juce::Graphics& g, juce::Rectangle<float> bounds,
        bool isHighlighted, bool isDown)
    {
        bool isOn = getToggleState();

        float labelHeight = bottomLabel.isNotEmpty() ? 18.0f : 0.0f;
        auto switchOuter = bounds.withTrimmedBottom(labelHeight);

        float maxH = switchOuter.getHeight() - 4.0f;
        float maxW = switchOuter.getWidth() - 4.0f;
        float h = juce::jmin(maxH, maxW * 1.48f);
        float w = h / 1.48f;
        auto bezelRect = switchOuter.withSizeKeepingCentre(w, h);

        // 1. OCCLUSIONE DI CONTATTO + OMBRA PORTATA CALIBRATA SU ALLUMINIO CHIARO
        {
            juce::DropShadow shadow(juce::Colours::black.withAlpha(0.55f), 6, { 2, 3 });
            juce::Path bezelPath;
            bezelPath.addRoundedRectangle(bezelRect, 3.0f);
            shadow.drawForPath(g, bezelPath);

            g.setColour(juce::Colour(0xff121110).withAlpha(0.90f));
            g.drawRoundedRectangle(bezelRect.expanded(0.5f), 3.3f, 1.0f);
        }

        // 2. CORNICE NERA SMUSSATA (BEZEL VERTICALE BUCHLA)
        {
            g.saveState();
            juce::Path bezelClip;
            bezelClip.addRoundedRectangle(bezelRect, 3.0f);
            g.reduceClipRegion(bezelClip);

            juce::ColourGradient bezelGrad(
                juce::Colour(0xff383634), bezelRect.getX(), bezelRect.getY(),
                juce::Colour(0xff0d0c0b), bezelRect.getRight(), bezelRect.getBottom(), false);
            g.setGradientFill(bezelGrad);
            g.fillRoundedRectangle(bezelRect, 3.0f);

            if (cachedPlasticGrain.isValid())
            {
                g.setTiledImageFill(cachedPlasticGrain, int(bezelRect.getX()), int(bezelRect.getY()), 0.025f);
                g.fillRoundedRectangle(bezelRect, 3.0f);
            }
            g.restoreState();

            juce::ColourGradient bezelRim(
                juce::Colour(0xff787570).withAlpha(0.75f), bezelRect.getX(), bezelRect.getY(),
                juce::Colour(0xff141312).withAlpha(0.85f), bezelRect.getRight(), bezelRect.getBottom(), false);
            g.setGradientFill(bezelRim);
            g.drawRoundedRectangle(bezelRect.reduced(0.5f), 2.8f, 0.95f);
        }

        // 3. POZZETTO INTERNO DI INCASSO
        auto cavityRect = bezelRect.reduced(4.2f);
        g.setColour(juce::Colour(0xff060606));
        g.fillRoundedRectangle(cavityRect, 1.8f);

        // 4. PALETTE COLORI PULSANTE PIATTO BUCHLA
        juce::Colour brightCol, baseCol, darkCol, rimHighlight;
        switch (buchlaColor)
        {
        case BuchlaSwitchColor::Red:
            brightCol = juce::Colour(0xffe8463a);
            baseCol = juce::Colour(0xffc92c20);
            darkCol = juce::Colour(0xff7a160f);
            rimHighlight = juce::Colour(0xffff9b94);
            break;

        case BuchlaSwitchColor::Blue:
            brightCol = juce::Colour(0xff388ee8);
            baseCol = juce::Colour(0xff1d6ec4);
            darkCol = juce::Colour(0xff0e3f75);
            rimHighlight = juce::Colour(0xff99ccff);
            break;

        case BuchlaSwitchColor::Charcoal:
            brightCol = juce::Colour(0xff52504d);
            baseCol = juce::Colour(0xff363533);
            darkCol = juce::Colour(0xff1a1918);
            rimHighlight = juce::Colour(0xff9e9b95);
            break;

        case BuchlaSwitchColor::Orange:
        default:
            brightCol = juce::Colour(0xfff5762a);
            baseCol = juce::Colour(0xffde5b14);
            darkCol = juce::Colour(0xff8c3305);
            rimHighlight = juce::Colour(0xffffb68a);
            break;
        }

        if (isHighlighted)
        {
            brightCol = brightCol.brighter(0.06f);
            baseCol = baseCol.brighter(0.06f);
        }

        // 5. PULSANTE RETTANGOLARE PIATTO INCASSATO CON MICRO-GRANA SATINATA
        auto keyRect = cavityRect.reduced(1.5f);
        if (isDown || isOn)
            keyRect.reduce(0.4f, 0.4f);

        {
            g.saveState();
            juce::Path keyClip;
            keyClip.addRoundedRectangle(keyRect, 1.5f);
            g.reduceClipRegion(keyClip);

            // Superficie unica piatta a gradiente direzionale morbido (-45°)
            juce::ColourGradient flatGrad(
                isOn ? baseCol : brightCol, keyRect.getX(), keyRect.getY(),
                isOn ? darkCol.interpolatedWith(baseCol, 0.45f) : baseCol, keyRect.getRight(), keyRect.getBottom(), false);
            g.setGradientFill(flatGrad);
            g.fillRect(keyRect);

            // Micro-grana satinata calibrata (opacità 0.03)
            if (cachedPlasticGrain.isValid())
            {
                g.setTiledImageFill(cachedPlasticGrain, int(keyRect.getX()), int(keyRect.getY()), 0.03f);
                g.fillRect(keyRect);
            }

            // Ombra di incasso netta dalla cornice nera superiore e sinistra (effetto tasto premuto/incassato)
            float recessAlpha = isOn ? 0.58f : 0.30f;
            float recessDepth = isOn ? 5.5f : 3.0f;

            juce::ColourGradient topRecess(juce::Colours::black.withAlpha(recessAlpha), keyRect.getX(), keyRect.getY(),
                juce::Colours::black.withAlpha(0.0f), keyRect.getX(), keyRect.getY() + recessDepth, false);
            g.setGradientFill(topRecess);
            g.fillRect(keyRect.getX(), keyRect.getY(), keyRect.getWidth(), recessDepth);

            juce::ColourGradient leftRecess(juce::Colours::black.withAlpha(recessAlpha * 0.75f), keyRect.getX(), keyRect.getY(),
                juce::Colours::black.withAlpha(0.0f), keyRect.getX() + recessDepth * 0.8f, keyRect.getY(), false);
            g.setGradientFill(leftRecess);
            g.fillRect(keyRect.getX(), keyRect.getY(), recessDepth * 0.8f, keyRect.getHeight());

            g.restoreState();

            // Rim light delicato sullo spigolo inferiore-destro quando incassato, o superiore-sinistro quando rilasciato
            if (isOn)
            {
                g.setColour(rimHighlight.withAlpha(0.45f));
                g.drawLine(keyRect.getX() + 1.0f, keyRect.getBottom() - 0.6f, keyRect.getRight() - 1.0f, keyRect.getBottom() - 0.6f, 0.85f);
            }
            else
            {
                g.setColour(rimHighlight.withAlpha(0.55f));
                g.drawLine(keyRect.getX() + 1.0f, keyRect.getY() + 0.6f, keyRect.getRight() - 1.0f, keyRect.getY() + 0.6f, 0.85f);
                g.drawLine(keyRect.getX() + 0.6f, keyRect.getY() + 1.0f, keyRect.getX() + 0.6f, keyRect.getBottom() - 1.0f, 0.80f);
            }

            g.setColour(juce::Colours::black.withAlpha(0.65f));
            g.drawRoundedRectangle(keyRect, 1.5f, 0.85f);
        }


        // 6. SERIGRAFIA CENTRATA SOTTO LA CORNICE (NERO ANTRACITE 0xff1a1918)
        if (bottomLabel.isNotEmpty())
        {
            auto textBounds = juce::Rectangle<float>(bezelRect.getX() - 6.0f, bezelRect.getBottom() + 2.0f,
                bezelRect.getWidth() + 12.0f, labelHeight);
            g.setColour(juce::Colour(0xff1a1918));
            g.setFont(juce::FontOptions(12.0f, juce::Font::bold));
            g.drawText(bottomLabel, textBounds.toNearestInt(), juce::Justification::centred, false);
        }
    }

    void ensurePlasticGrainImage()
    {
        if (cachedPlasticGrain.isValid())
            return;

        const int size = 64;
        cachedPlasticGrain = juce::Image(juce::Image::ARGB, size, size, true);
        juce::Image::BitmapData data(cachedPlasticGrain, juce::Image::BitmapData::writeOnly);

        juce::Random rng(2026);
        for (int y = 0; y < size; ++y)
        {
            uint8_t* row = data.getLinePointer(y);
            for (int x = 0; x < size; ++x)
            {
                float n = rng.nextFloat();
                uint8_t v = (n > 0.5f) ? 255 : 0;
                uint8_t a = (uint8_t)(std::abs(n - 0.5f) * 2.0f * 140.0f);
                juce::PixelARGB* px = reinterpret_cast<juce::PixelARGB*>(row + x * data.pixelStride);
                px->setARGB(a, v, v, v);
            }
        }
    }

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MinimoogRockerSwitch)
};
