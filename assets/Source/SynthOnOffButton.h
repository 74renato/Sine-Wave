#pragma once
#include <JuceHeader.h>
#include <cmath>
#include "SynthTheme.h"

class SynthOnOffButton : public juce::ToggleButton
{
public:
    enum class ButtonSize
    {
        Small,
        Medium,
        Large
    };

    enum class MoogLedTint
    {
        Amber,
        Red,
        Orange
    };

    SynthOnOffButton(const juce::String& titleText = "",
        const juce::String& capLabelText = "ON",
        ButtonSize sizePreset = ButtonSize::Medium,
        SynthTheme initialTheme = SynthTheme::Moog,
        BuchlaSwitchColor buchlaColorTheme = BuchlaSwitchColor::Orange,
        MoogLedTint moogTint = MoogLedTint::Amber)
        : title(titleText),
        capLabel(capLabelText),
        preset(sizePreset),
        currentTheme(initialTheme),
        buchlaColor(buchlaColorTheme),
        moogLedTint(moogTint)
    {
        setClickingTogglesState(true);
    }

    void setTheme(SynthTheme newTheme)
    {
        if (currentTheme != newTheme)
        {
            currentTheme = newTheme;
            resized();
            repaint();
        }
    }

    SynthTheme getTheme() const noexcept { return currentTheme; }

    void setBuchlaColor(BuchlaSwitchColor newColor)
    {
        if (buchlaColor != newColor)
        {
            buchlaColor = newColor;
            repaint();
        }
    }

    void setMoogLedTint(MoogLedTint newTint)
    {
        if (moogLedTint != newTint)
        {
            moogLedTint = newTint;
            repaint();
        }
    }

    void clicked() override { repaint(); }
    void buttonStateChanged() override { repaint(); }

    juce::Point<int> getPreferredSize() const
    {
        int extraTop = title.isNotEmpty() ? 20 : 0;

        // Proporzioni quadrate coerenti per entrambi i temi
        switch (preset)
        {
        case ButtonSize::Small:  return { 54, 54 + extraTop };
        case ButtonSize::Large:  return { 78, 78 + extraTop };
        case ButtonSize::Medium:
        default:                  return { 66, 66 + extraTop };
        }
    }

    void paintButton(juce::Graphics& g, bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override
    {
        auto pref = getPreferredSize();
        int activeW = juce::jmin(getWidth(), pref.x);
        int activeH = juce::jmin(getHeight(), pref.y);
        auto bounds = getLocalBounds().withSizeKeepingCentre(activeW, activeH).toFloat();

        if (activeW < 24 || activeH < 24)
        {
            paintCompactButton(g, bounds, shouldDrawButtonAsHighlighted);
            return;
        }

        ensureSatinGrainImage();

        const bool isBuchla = (currentTheme == SynthTheme::Buchla);
        auto textColour = isBuchla ? juce::Colour(0xff1a1918) : juce::Colour(0xffe6e1d6);

        if (title.isNotEmpty())
        {
            auto titleArea = bounds.removeFromTop(20.0f);
            g.setColour(textColour);
            g.setFont(juce::FontOptions(12.5f, juce::Font::bold));
            g.drawText(title, titleArea.toNearestInt(), juce::Justification::centred, false);
        }

        if (isBuchla)
            paintBuchlaSquareButton(g, bounds, shouldDrawButtonAsHighlighted, shouldDrawButtonAsDown);
        else
            paintMoogSquareButton(g, bounds, shouldDrawButtonAsHighlighted, shouldDrawButtonAsDown);
    }

private:
    juce::String title;
    juce::String capLabel;
    ButtonSize preset;
    SynthTheme currentTheme = SynthTheme::Moog;
    BuchlaSwitchColor buchlaColor = BuchlaSwitchColor::Orange;
    MoogLedTint moogLedTint = MoogLedTint::Amber;
    juce::Image cachedSatinGrain;

    void paintCompactButton(juce::Graphics& g, juce::Rectangle<float> bounds, bool isHighlighted)
    {
        juce::Colour faceColour;
        if (currentTheme == SynthTheme::Buchla)
        {
            switch (buchlaColor)
            {
            case BuchlaSwitchColor::Red: faceColour = juce::Colour(0xffcf2e22); break;
            case BuchlaSwitchColor::Blue: faceColour = juce::Colour(0xff1e72cc); break;
            case BuchlaSwitchColor::Charcoal: faceColour = juce::Colour(0xff383735); break;
            case BuchlaSwitchColor::Orange:
            default: faceColour = juce::Colour(0xffe35d14); break;
            }
        }
        else
        {
            switch (moogLedTint)
            {
            case MoogLedTint::Red: faceColour = juce::Colour(0xffc3261b); break;
            case MoogLedTint::Orange: faceColour = juce::Colour(0xffd95b16); break;
            case MoogLedTint::Amber:
            default: faceColour = juce::Colour(0xffd99a16); break;
            }
        }

        auto bezel = bounds.reduced(0.5f);
        const float corner = juce::jmax(1.0f, juce::jmin(bezel.getWidth(), bezel.getHeight()) * 0.16f);
        g.setColour(juce::Colours::black.withAlpha(0.9f));
        g.fillRoundedRectangle(bezel, corner);

        auto key = bezel.reduced(juce::jmax(1.0f, bezel.getWidth() * (getToggleState() ? 0.19f : 0.1f)));
        faceColour = getToggleState() ? faceColour.darker(0.45f) : faceColour.brighter(isHighlighted ? 0.15f : 0.0f);
        g.setColour(faceColour);
        g.fillRoundedRectangle(key, juce::jmax(0.8f, corner * 0.7f));

        if (getToggleState())
        {
            auto indicator = key.reduced(key.getWidth() * 0.3f, key.getHeight() * 0.3f);
            g.setColour(juce::Colours::white.withAlpha(0.95f));
            g.fillEllipse(indicator);
        }
    }

    void paintMoogSquareButton(juce::Graphics& g, juce::Rectangle<float> bounds,
        bool isHighlighted, bool isDown)
    {
        const bool isOn = getToggleState();
        float side = juce::jmin(bounds.getWidth(), bounds.getHeight()) - 6.0f;
        auto bezelRect = bounds.withSizeKeepingCentre(side, side);
        const float outerR = 4.2f;

        // 1. OCCLUSIONE DI CONTATTO + OMBRA PORTATA SUL PANNELLO MOOG (-45°)
        {
            juce::Path bezelPath;
            bezelPath.addRoundedRectangle(bezelRect, outerR);

            juce::DropShadow castShadow(juce::Colours::black.withAlpha(0.92f), 8, { 3, 4 });
            castShadow.drawForPath(g, bezelPath);

            g.setColour(juce::Colours::black.withAlpha(0.96f));
            g.drawRoundedRectangle(bezelRect.expanded(0.6f), outerR + 0.3f, 1.2f);
        }

        // 2. CORNICE ESTERNA QUADRATA SMUSSATA (BEZEL)
        {
            g.saveState();
            juce::Path bezelClip;
            bezelClip.addRoundedRectangle(bezelRect, outerR);
            g.reduceClipRegion(bezelClip);

            juce::ColourGradient bezelGrad(
                juce::Colour(0xff3d3b38), bezelRect.getX(), bezelRect.getY(),
                juce::Colour(0xff0d0c0b), bezelRect.getRight(), bezelRect.getBottom(), false);
            g.setGradientFill(bezelGrad);
            g.fillRoundedRectangle(bezelRect, outerR);

            if (cachedSatinGrain.isValid())
            {
                g.setTiledImageFill(cachedSatinGrain, int(bezelRect.getX()), int(bezelRect.getY()), 0.028f);
                g.fillRoundedRectangle(bezelRect, outerR);
            }
            g.restoreState();

            juce::ColourGradient bezelRim(
                juce::Colour(0xff807d77).withAlpha(0.82f), bezelRect.getX(), bezelRect.getY(),
                juce::Colour(0xff141312).withAlpha(0.90f), bezelRect.getRight(), bezelRect.getBottom(), false);
            g.setGradientFill(bezelRim);
            g.drawRoundedRectangle(bezelRect.reduced(0.45f), outerR - 0.3f, 1.0f);
        }

        // 3. POZZETTO PROFONDO DEL TASTO QUADRATO
        auto cavityRect = bezelRect.reduced(3.6f);
        g.setColour(juce::Colour(0xff030303));
        g.fillRoundedRectangle(cavityRect, 2.8f);

        // 4. TASTO QUADRATO SCOLPITO CON FORTE CONTRASTO TRA SOLLEVATO (OFF) E INCASSATO (ON)
        auto keyRect = cavityRect.reduced(isOn ? 2.4f : 0.9f);
        if (isDown)
            keyRect.reduce(0.7f, 0.7f);

        const float keyR = 2.6f;
        {
            g.saveState();
            juce::Path keyClip;
            keyClip.addRoundedRectangle(keyRect, keyR);
            g.reduceClipRegion(keyClip);

            juce::Colour topLeftCol = isOn ? juce::Colour(0xff201f24) : juce::Colour(0xff57555e);
            juce::Colour botRightCol = isOn ? juce::Colour(0xff0f0e12) : juce::Colour(0xff232229);
            if (isHighlighted)
            {
                topLeftCol = topLeftCol.brighter(0.08f);
                botRightCol = botRightCol.brighter(0.06f);
            }

            juce::ColourGradient bodyGrad(
                topLeftCol, keyRect.getX(), keyRect.getY(),
                botRightCol, keyRect.getRight(), keyRect.getBottom(), false);
            bodyGrad.addColour(0.50, isOn ? juce::Colour(0xff17161a) : juce::Colour(0xff3a3842));
            g.setGradientFill(bodyGrad);
            g.fillRoundedRectangle(keyRect, keyR);

            if (cachedSatinGrain.isValid())
            {
                g.setTiledImageFill(cachedSatinGrain, int(keyRect.getX()), int(keyRect.getY()), 0.03f);
                g.fillRoundedRectangle(keyRect, keyR);
            }

            if (isOn)
            {
                // Ombra profonda lungo tutto il perimetro incassato
                juce::ColourGradient topShadow(juce::Colours::black.withAlpha(0.82f), keyRect.getX(), keyRect.getY(),
                    juce::Colours::transparentBlack, keyRect.getX(), keyRect.getY() + 8.0f, false);
                g.setGradientFill(topShadow);
                g.fillRect(keyRect.getX(), keyRect.getY(), keyRect.getWidth(), 8.0f);

                juce::ColourGradient leftShadow(juce::Colours::black.withAlpha(0.70f), keyRect.getX(), keyRect.getY(),
                    juce::Colours::transparentBlack, keyRect.getX() + 7.0f, keyRect.getY(), false);
                g.setGradientFill(leftShadow);
                g.fillRect(keyRect.getX(), keyRect.getY(), 7.0f, keyRect.getHeight());
            }

            g.restoreState();

            // Rim light marcato quando sollevato (OFF), quasi assente quando premuto (ON)
            juce::ColourGradient keyRim(
                juce::Colour(0xffb5b2bd).withAlpha(isOn ? 0.16f : 0.88f), keyRect.getX(), keyRect.getY(),
                juce::Colour(0xff0b0a0d).withAlpha(0.92f), keyRect.getRight(), keyRect.getBottom(), false);
            g.setGradientFill(keyRim);
            g.drawRoundedRectangle(keyRect.reduced(0.4f), keyR - 0.2f, isOn ? 0.85f : 1.15f);
        }
        // 5. FINESTRA LUMINOSA INTEGRATA NEL TASTO QUADRATO + SERIGRAFIA "ON"
        float winW = keyRect.getWidth() * 0.64f;
        float winH = juce::jmax(6.0f, keyRect.getHeight() * 0.18f);
        auto winRect = juce::Rectangle<float>(
            keyRect.getCentreX() - winW * 0.5f,
            keyRect.getY() + keyRect.getHeight() * 0.21f,
            winW, winH);

        juce::Colour coreCol, midCol, edgeCol, offCol;
        if (moogLedTint == MoogLedTint::Red)
        {
            coreCol = juce::Colour(0xfffff2f0);
            midCol = juce::Colour(0xffff2b1c);
            edgeCol = juce::Colour(0xff8c0d05);
            offCol = juce::Colour(0xff210908);
        }
        else if (moogLedTint == MoogLedTint::Orange)
        {
            coreCol = juce::Colour(0xfffff6eb);
            midCol = juce::Colour(0xffff6e1a);
            edgeCol = juce::Colour(0xff943204);
            offCol = juce::Colour(0xff241006);
        }
        else
        {
            coreCol = juce::Colour(0xfffffcf0);
            midCol = juce::Colour(0xffffb81c);
            edgeCol = juce::Colour(0xff964e04);
            offCol = juce::Colour(0xff241806);
        }

        if (isOn)
        {
            // Alone luminoso intenso sul tasto incassato
            auto bloomRect = winRect.expanded(10.0f, 8.0f);
            juce::ColourGradient bloomGrad(midCol.withAlpha(0.62f), winRect.getCentreX(), winRect.getCentreY(),
                midCol.withAlpha(0.0f), bloomRect.getRight(), bloomRect.getCentreY(), true);
            g.setGradientFill(bloomGrad);
            g.fillRoundedRectangle(bloomRect, 6.0f);

            juce::ColourGradient lensGrad(coreCol, winRect.getCentreX(), winRect.getCentreY() - winH * 0.15f,
                edgeCol, winRect.getRight(), winRect.getBottom(), true);
            lensGrad.addColour(0.45, midCol);
            g.setGradientFill(lensGrad);
            g.fillRoundedRectangle(winRect, 1.8f);

            g.setColour(juce::Colours::white.withAlpha(0.85f));
            g.drawLine(winRect.getX() + 1.5f, winRect.getY() + 1.1f, winRect.getRight() - 1.5f, winRect.getY() + 1.1f, 1.0f);
        }
        else
        {
            g.setColour(offCol);
            g.fillRoundedRectangle(winRect, 1.8f);

            g.setColour(juce::Colours::white.withAlpha(0.14f));
            g.drawLine(winRect.getX() + 1.5f, winRect.getY() + 1.0f, winRect.getRight() - 1.5f, winRect.getY() + 1.0f, 0.75f);
        }

        g.setColour(juce::Colours::black.withAlpha(0.92f));
        g.drawRoundedRectangle(winRect, 1.8f, 0.9f);

        if (capLabel.isNotEmpty())
        {
            auto labelRect = keyRect.withTop(winRect.getBottom() + 1.0f);
            g.setColour(isOn ? juce::Colour(0xffffffff) : juce::Colour(0xff8c8880));
            g.setFont(juce::FontOptions(11.0f, juce::Font::bold));
            g.drawText(capLabel, labelRect.toNearestInt(), juce::Justification::centred, false);
        }
    }

    void paintBuchlaSquareButton(juce::Graphics& g, juce::Rectangle<float> bounds,
        bool isHighlighted, bool isDown)
    {
        const bool isOn = getToggleState();
        float side = juce::jmin(bounds.getWidth(), bounds.getHeight()) - 6.0f;
        auto bezelRect = bounds.withSizeKeepingCentre(side, side);
        const float outerR = 3.5f;

        // 1. OCCLUSIONE DI CONTATTO + OMBRA PORTATA CALIBRATA SU ALLUMINIO CHIARO
        {
            juce::DropShadow shadow(juce::Colours::black.withAlpha(0.58f), 6, { 2, 3 });
            juce::Path bezelPath;
            bezelPath.addRoundedRectangle(bezelRect, outerR);
            shadow.drawForPath(g, bezelPath);

            g.setColour(juce::Colour(0xff121110).withAlpha(0.94f));
            g.drawRoundedRectangle(bezelRect.expanded(0.5f), outerR + 0.3f, 1.1f);
        }

        // 2. CORNICE NERA QUADRATA SMUSSATA
        {
            g.saveState();
            juce::Path bezelClip;
            bezelClip.addRoundedRectangle(bezelRect, outerR);
            g.reduceClipRegion(bezelClip);

            juce::ColourGradient bezelGrad(
                juce::Colour(0xff3d3b38), bezelRect.getX(), bezelRect.getY(),
                juce::Colour(0xff0d0c0b), bezelRect.getRight(), bezelRect.getBottom(), false);
            g.setGradientFill(bezelGrad);
            g.fillRoundedRectangle(bezelRect, outerR);

            if (cachedSatinGrain.isValid())
            {
                g.setTiledImageFill(cachedSatinGrain, int(bezelRect.getX()), int(bezelRect.getY()), 0.025f);
                g.fillRoundedRectangle(bezelRect, outerR);
            }
            g.restoreState();

            juce::ColourGradient bezelRim(
                juce::Colour(0xff807d77).withAlpha(0.78f), bezelRect.getX(), bezelRect.getY(),
                juce::Colour(0xff141312).withAlpha(0.88f), bezelRect.getRight(), bezelRect.getBottom(), false);
            g.setGradientFill(bezelRim);
            g.drawRoundedRectangle(bezelRect.reduced(0.45f), outerR - 0.3f, 0.95f);
        }
        // 3. POZZETTO PROFONDO DI INCASSO
        auto cavityRect = bezelRect.reduced(4.0f);
        g.setColour(juce::Colour(0xff040404));
        g.fillRoundedRectangle(cavityRect, 2.0f);

        // 4. PALETTE COLORI TASTO QUADRATO BUCHLA
        juce::Colour brightCol, baseCol, darkCol, rimHighlight;
        switch (buchlaColor)
        {
        case BuchlaSwitchColor::Red:
            brightCol = juce::Colour(0xfff05246);
            baseCol = juce::Colour(0xffcf2e22);
            darkCol = juce::Colour(0xff63100a);
            rimHighlight = juce::Colour(0xffffb3ad);
            break;

        case BuchlaSwitchColor::Blue:
            brightCol = juce::Colour(0xff4298f5);
            baseCol = juce::Colour(0xff1e72cc);
            darkCol = juce::Colour(0xff0b325e);
            rimHighlight = juce::Colour(0xffadd6ff);
            break;

        case BuchlaSwitchColor::Charcoal:
            brightCol = juce::Colour(0xff5c5955);
            baseCol = juce::Colour(0xff383735);
            darkCol = juce::Colour(0xff141312);
            rimHighlight = juce::Colour(0xffb5b2ab);
            break;

        case BuchlaSwitchColor::Orange:
        default:
            brightCol = juce::Colour(0xffff8438);
            baseCol = juce::Colour(0xffe35d14);
            darkCol = juce::Colour(0xff6e2603);
            rimHighlight = juce::Colour(0xffffc6a3);
            break;
        }

        if (isHighlighted)
        {
            brightCol = brightCol.brighter(0.06f);
            baseCol = baseCol.brighter(0.06f);
        }

        // 5. SUPERFICIE QUADRATA SATINATA CON NETTA ESCURSIONE TRA SOLLEVATO (OFF) E INCASSATO (ON)
        auto keyRect = cavityRect.reduced(isOn ? 2.4f : 0.9f);
        if (isDown)
            keyRect.reduce(0.6f, 0.6f);

        const float keyR = 1.8f;
        {
            g.saveState();
            juce::Path keyClip;
            keyClip.addRoundedRectangle(keyRect, keyR);
            g.reduceClipRegion(keyClip);

            if (isOn)
            {
                // Stato ON: tasto profondamente premuto e più scuro/incassato nella cornice
                juce::ColourGradient pressedGrad(
                    darkCol.interpolatedWith(baseCol, 0.45f), keyRect.getX(), keyRect.getY(),
                    darkCol, keyRect.getRight(), keyRect.getBottom(), false);
                g.setGradientFill(pressedGrad);
                g.fillRect(keyRect);
            }
            else
            {
                // Stato OFF: tasto sollevato, luminoso e pieno
                juce::ColourGradient raisedGrad(
                    brightCol, keyRect.getX(), keyRect.getY(),
                    baseCol, keyRect.getRight(), keyRect.getBottom(), false);
                g.setGradientFill(raisedGrad);
                g.fillRect(keyRect);
            }

            if (cachedSatinGrain.isValid())
            {
                g.setTiledImageFill(cachedSatinGrain, int(keyRect.getX()), int(keyRect.getY()), 0.03f);
                g.fillRect(keyRect);
            }

            // Ombra di incasso netta lungo i bordi quando premuto (ON)
            if (isOn)
            {
                juce::ColourGradient topRecess(juce::Colours::black.withAlpha(0.75f), keyRect.getX(), keyRect.getY(),
                    juce::Colours::transparentBlack, keyRect.getX(), keyRect.getY() + 8.0f, false);
                g.setGradientFill(topRecess);
                g.fillRect(keyRect.getX(), keyRect.getY(), keyRect.getWidth(), 8.0f);

                juce::ColourGradient leftRecess(juce::Colours::black.withAlpha(0.65f), keyRect.getX(), keyRect.getY(),
                    juce::Colours::transparentBlack, keyRect.getX() + 7.0f, keyRect.getY(), false);
                g.setGradientFill(leftRecess);
                g.fillRect(keyRect.getX(), keyRect.getY(), 7.0f, keyRect.getHeight());
            }

            g.restoreState();

            if (isOn)
            {
                g.setColour(juce::Colours::black.withAlpha(0.85f));
                g.drawRoundedRectangle(keyRect, keyR, 1.1f);
            }
            else
            {
                // Rim light marcato sul bordo superiore e sinistro quando sollevato (OFF)
                g.setColour(rimHighlight.withAlpha(0.85f));
                g.drawLine(keyRect.getX() + 1.0f, keyRect.getY() + 0.7f, keyRect.getRight() - 1.0f, keyRect.getY() + 0.7f, 1.15f);
                g.drawLine(keyRect.getX() + 0.7f, keyRect.getY() + 1.0f, keyRect.getX() + 0.7f, keyRect.getBottom() - 1.0f, 1.10f);

                g.setColour(juce::Colours::black.withAlpha(0.72f));
                g.drawRoundedRectangle(keyRect, keyR, 0.9f);
            }
        }

        if (capLabel.isNotEmpty())
        {
            g.setColour(isOn ? juce::Colour(0xffffffff) : juce::Colour(0xfffaf8f2).withAlpha(0.68f));
            g.setFont(juce::FontOptions(11.0f, juce::Font::bold));
            g.drawText(capLabel, keyRect.toNearestInt(), juce::Justification::centred, false);
        }
    }

    void ensureSatinGrainImage()
    {
        if (cachedSatinGrain.isValid())
            return;

        const int size = 64;
        cachedSatinGrain = juce::Image(juce::Image::ARGB, size, size, true);
        juce::Image::BitmapData data(cachedSatinGrain, juce::Image::BitmapData::writeOnly);

        juce::Random rng(2029);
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

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SynthOnOffButton)
};
