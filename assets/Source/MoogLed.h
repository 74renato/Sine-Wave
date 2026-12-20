#pragma once
#include <JuceHeader.h>
#include <cmath>
#include "SynthTheme.h"

class MoogLed : public juce::Component
{
public:
    enum class LedColor
    {
        Amber,  // Giallo/Ambra caldo stile Sub 37 / Buchla
        Red,    // Rosso intenso
        Green   // Verde smeraldo
    };

    enum class LedSize
    {
        Small,
        Medium,
        Large
    };

    MoogLed(LedColor initialColor = LedColor::Amber,
        const juce::String& labelText = "",
        LedSize sizePreset = LedSize::Medium,
        bool startLit = true,
        SynthTheme initialTheme = SynthTheme::Moog)
        : color(initialColor),
        title(labelText),
        preset(sizePreset),
        isLit(startLit),
        currentTheme(initialTheme)
    {
        setRepaintsOnMouseActivity(true);
    }

    void setTheme(SynthTheme newTheme)
    {
        if (currentTheme != newTheme)
        {
            currentTheme = newTheme;
            cachedConicBezel = juce::Image();
            cachedBezelDiameter = 0;
            repaint();
        }
    }

    SynthTheme getTheme() const noexcept { return currentTheme; }

    void setColor(LedColor newColor)
    {
        if (color != newColor)
        {
            color = newColor;
            repaint();
        }
    }

    void setLit(bool shouldBeLit)
    {
        float targetBrightness = shouldBeLit ? 1.0f : 0.0f;
        if (isLit != shouldBeLit || std::abs(brightness - targetBrightness) > 0.005f)
        {
            isLit = shouldBeLit;
            brightness = targetBrightness;
            repaint();
        }
    }


    bool getLit() const { return isLit; }

    void setBrightness(float newBrightness)
    {
        float clamped = juce::jlimit(0.0f, 1.0f, newBrightness);
        if (std::abs(brightness - clamped) > 0.005f)
        {
            brightness = clamped;
            isLit = (brightness > 0.02f);
            repaint();
        }
    }

    float getBrightness() const noexcept { return brightness; }


    void setClickToToggle(bool enabled) { clickToggleEnabled = enabled; }

    void mouseDown(const juce::MouseEvent&) override
    {
        if (clickToggleEnabled)
            setLit(!isLit);
    }

    juce::Point<int> getPreferredSize() const
    {
        int base = (preset == LedSize::Small) ? 28 : (preset == LedSize::Large ? 44 : 36);
        int extraH = title.isNotEmpty() ? 18 : 0;
        return { juce::jmax(base, title.isNotEmpty() ? 58 : base), base + extraH };
    }

    void paint(juce::Graphics& g) override
    {
        auto pref = getPreferredSize();
        int activeW = juce::jmin(getWidth(), pref.x);
        int activeH = juce::jmin(getHeight(), pref.y);
        auto bounds = getLocalBounds().withSizeKeepingCentre(activeW, activeH).toFloat();

        const bool isBuchla = (currentTheme == SynthTheme::Buchla);

        // 1. ETICHETTA OPZIONALE IN BASSO
        if (title.isNotEmpty())
        {
            auto labelArea = bounds.removeFromBottom(16.0f);
            g.setColour(isBuchla ? juce::Colour(0xff1a1918) : juce::Colour(0xffe6e1d6));
            g.setFont(juce::FontOptions(11.5f, juce::Font::bold));
            g.drawText(title, labelArea.toNearestInt(), juce::Justification::centred, false);
        }

        auto center = bounds.getCentre();
        float maxR = juce::jmin(bounds.getWidth(), bounds.getHeight()) * 0.48f;
        float bezelR = maxR * (isBuchla ? 0.78f : 0.72f);
        float lensR = bezelR * (isBuchla ? 0.68f : 0.66f);

        // Palette colori (Amber / Red / Green)
        juce::Colour coreCol, midCol, edgeCol, offDarkCol, offRimCol;
        switch (color)
        {
        case LedColor::Red:
            coreCol = juce::Colour(0xffffebe8);
            midCol = juce::Colour(0xffff2e1f);
            edgeCol = juce::Colour(0xff8f0b04);
            offDarkCol = juce::Colour(0xff290907);
            offRimCol = juce::Colour(0xff591612);
            break;

        case LedColor::Green:
            coreCol = juce::Colour(0xffe8fff1);
            midCol = juce::Colour(0xff1ee64b);
            edgeCol = juce::Colour(0xff076e1f);
            offDarkCol = juce::Colour(0xff07240f);
            offRimCol = juce::Colour(0xff145224);
            break;

        case LedColor::Amber:
        default:
            coreCol = juce::Colour(0xfffffae8);
            midCol = juce::Colour(0xffffb319);
            edgeCol = juce::Colour(0xff964e04);
            offDarkCol = juce::Colour(0xff291805);
            offRimCol = juce::Colour(0xff5c380d);
            break;
        }

        // 2. ALONE LUMINOSO ESTERNO (BLOOM PROPORZIONALE ALLA LUMINOSITA')
        if (isLit && brightness > 0.02f)
        {
            float glowR = bezelR * (1.15f + 0.32f * brightness);
            float baseAlpha = (isBuchla ? 0.36f : 0.54f) * brightness;
            juce::ColourGradient glowGrad(midCol.withAlpha(baseAlpha), center.x, center.y,
                midCol.withAlpha(0.0f), center.x + glowR, center.y, true);
            glowGrad.addColour(0.50, midCol.withAlpha(baseAlpha * 0.38f));
            g.setGradientFill(glowGrad);
            g.fillEllipse(center.x - glowR, center.y - glowR, glowR * 2.0f, glowR * 2.0f);
        }

        // 3. GHIERA METALLICA TORNITA CON GRADIENTE CONICO REALE (3 LIVELLI PBR)
        {
            auto bezelBounds = juce::Rectangle<float>(center.x - bezelR, center.y - bezelR, bezelR * 2.0f, bezelR * 2.0f);

            // Livello 1: Occlusione di contatto + ombra portata calibrata sul tema
            juce::DropShadow bezelShadow(juce::Colours::black.withAlpha(isBuchla ? 0.58f : 0.88f), 4, { 1, 2 });
            juce::Path bezelPath;
            bezelPath.addEllipse(bezelBounds);
            bezelShadow.drawForPath(g, bezelPath);

            g.setColour(juce::Colour(0xff141312).withAlpha(0.92f));
            g.drawEllipse(bezelBounds.expanded(0.5f), isBuchla ? 1.15f : 1.0f);

            // Livello 2: Anello metallico tornito pixel-by-pixel (std::atan2) con clip vettoriale AA
            int bezelImgSize = juce::jmax(48, int(std::ceil(bezelR * 8.0f)));
            ensureConicBezelImage(bezelImgSize);

            g.saveState();
            g.reduceClipRegion(bezelPath);
            g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
            g.drawImage(cachedConicBezel, bezelBounds.expanded(0.5f), juce::RectanglePlacement::stretchToFit);

            // Godronatura/zigrinatura sottile sul bordo esterno della ghiera Buchla
            if (isBuchla)
            {
                juce::Path knurlTicks;
                const int numKnurls = 32;
                for (int i = 0; i < numKnurls; ++i)
                {
                    float a = (float(i) / float(numKnurls)) * juce::MathConstants<float>::twoPi;
                    float r1 = bezelR * 0.84f;
                    float r2 = bezelR * 0.98f;
                    knurlTicks.startNewSubPath(center.x + std::cos(a) * r1, center.y + std::sin(a) * r1);
                    knurlTicks.lineTo(center.x + std::cos(a) * r2, center.y + std::sin(a) * r2);
                }
                g.setColour(juce::Colour(0xff1f1e1c).withAlpha(0.30f));
                g.strokePath(knurlTicks, juce::PathStrokeType(0.65f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
            }
            g.restoreState();



            // Livello 3: Rim light esterno morbido + svasatura interna
            juce::ColourGradient outerRim(
                juce::Colour(0xffffffff).withAlpha(isBuchla ? 0.85f : 0.65f), bezelBounds.getX(), bezelBounds.getY(),
                juce::Colour(0xff1c1b19).withAlpha(0.82f), bezelBounds.getRight(), bezelBounds.getBottom(), false);
            g.setGradientFill(outerRim);
            g.drawEllipse(bezelBounds.reduced(0.4f), 0.85f);

            float innerBezelR = bezelR * (isBuchla ? 0.78f : 0.82f);
            juce::ColourGradient innerBezel(juce::Colour(0xff0a0a09), center.x - innerBezelR, center.y - innerBezelR,
                juce::Colour(isBuchla ? 0xff75726b : 0xff595651), center.x + innerBezelR, center.y + innerBezelR, false);
            g.setGradientFill(innerBezel);
            g.fillEllipse(center.x - innerBezelR, center.y - innerBezelR, innerBezelR * 2.0f, innerBezelR * 2.0f);

            // Pozzetto scuro attorno alla lente (occlusione interna)
            float pitR = lensR * 1.12f;
            g.setColour(juce::Colour(0xff060605));
            g.fillEllipse(center.x - pitR, center.y - pitR, pitR * 2.0f, pitR * 2.0f);
        }

        // 4. LENTE JEWEL DEL LED (3 LIVELLI: CORPO VETRO + RIFRAZIONE + SPECULAR FRESNEL)
        auto lensBounds = juce::Rectangle<float>(center.x - lensR, center.y - lensR, lensR * 2.0f, lensR * 2.0f);

        if (isLit && brightness > 0.02f)
        {
            // Base vetro spento sottostante per transizione morbida a bassa intensità
            juce::ColourGradient offBase(offRimCol, center.x - lensR * 0.35f, center.y - lensR * 0.35f,
                offDarkCol, center.x + lensR * 0.80f, center.y + lensR * 0.80f, true);
            g.setGradientFill(offBase);
            g.fillEllipse(lensBounds);

            // Cupola emissiva modulata da brightness
            auto dynCore = offRimCol.interpolatedWith(coreCol, brightness);
            auto dynMid = offDarkCol.interpolatedWith(midCol, 0.25f + 0.75f * brightness);
            auto dynEdge = offDarkCol.interpolatedWith(edgeCol, brightness);

            juce::ColourGradient lensGrad(dynCore, center.x - lensR * 0.12f, center.y - lensR * 0.12f,
                dynEdge, center.x + lensR, center.y, true);
            lensGrad.addColour(0.30, dynCore.interpolatedWith(dynMid, 0.30f));
            lensGrad.addColour(0.66, dynMid);
            g.setGradientFill(lensGrad);
            g.fillEllipse(lensBounds);

            juce::Path causticArc;
            causticArc.addCentredArc(center.x, center.y, lensR * 0.74f, lensR * 0.74f, 0.0f,
                juce::degreesToRadians(15.0f), juce::degreesToRadians(105.0f), true);
            g.setColour(coreCol.withAlpha(0.50f * brightness));
            g.strokePath(causticArc, juce::PathStrokeType(1.15f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

            juce::ColourGradient glassSpec(juce::Colour(0xffffffff).withAlpha(0.35f + 0.47f * brightness),
                center.x - lensR * 0.42f, center.y - lensR * 0.42f,
                juce::Colours::transparentWhite,
                center.x + lensR * 0.22f, center.y + lensR * 0.22f, true);
            g.setGradientFill(glassSpec);
            g.fillEllipse(lensBounds);
        }

        else
        {
            juce::ColourGradient offGrad(offRimCol, center.x - lensR * 0.35f, center.y - lensR * 0.35f,
                offDarkCol, center.x + lensR * 0.80f, center.y + lensR * 0.80f, true);
            g.setGradientFill(offGrad);
            g.fillEllipse(lensBounds);

            juce::ColourGradient offSpec(juce::Colour(0xffffffff).withAlpha(0.32f),
                center.x - lensR * 0.45f, center.y - lensR * 0.45f,
                juce::Colours::transparentWhite,
                center.x + lensR * 0.15f, center.y + lensR * 0.15f, true);
            g.setGradientFill(offSpec);
            g.fillEllipse(lensBounds);
        }

        g.setColour(juce::Colours::black.withAlpha(0.85f));
        g.drawEllipse(lensBounds, 0.85f);
    }

private:
    LedColor color;
    juce::String title;
    LedSize preset;
    bool isLit = true;
    float brightness = 1.0f;
    bool clickToggleEnabled = true;

    SynthTheme currentTheme = SynthTheme::Moog;

    juce::Image cachedConicBezel;
    int cachedBezelDiameter = 0;

    void ensureConicBezelImage(int diameter)
    {
        if (cachedConicBezel.isValid() && cachedBezelDiameter == diameter)
            return;

        cachedBezelDiameter = diameter;
        cachedConicBezel = juce::Image(juce::Image::ARGB, diameter, diameter, true);
        juce::Image::BitmapData data(cachedConicBezel, juce::Image::BitmapData::writeOnly);

        float center = (diameter - 1) * 0.5f;
        float maxR = diameter * 0.5f;
        const float lightAngle = -2.356194f;
        const bool isBuchla = (currentTheme == SynthTheme::Buchla);
        juce::Random rng(909);

        for (int y = 0; y < diameter; ++y)
        {
            uint8_t* row = data.getLinePointer(y);
            for (int x = 0; x < diameter; ++x)
            {
                float dx = x - center;
                float dy = y - center;
                float dist = std::sqrt(dx * dx + dy * dy);

                if (dist <= maxR)
                {
                    float angle = std::atan2(dy, dx);
                    float relAngle = angle - lightAngle;

                    float lobePrimary = 0.5f + 0.5f * std::cos(relAngle * 2.0f);
                    float lobeDir = 0.5f + 0.5f * std::cos(relAngle);

                    // Alto contrasto calibrato per risaltare sull'alluminio chiaro Buchla
                    float conic = isBuchla
                        ? (0.20f + 0.44f * lobePrimary + 0.24f * lobeDir)
                        : (0.28f + 0.38f * lobePrimary + 0.22f * lobeDir);

                    float latheRings = std::sin(dist * 1.9f) * 0.015f;
                    float microNoise = (rng.nextFloat() - 0.5f) * 0.008f;

                    float lum = juce::jlimit(isBuchla ? 0.14f : 0.18f, 0.94f, conic + latheRings + microNoise);

                    uint8_t r = (uint8_t)juce::jlimit(0, 255, int(lum * 238.0f));
                    uint8_t g = (uint8_t)juce::jlimit(0, 255, int(lum * 235.0f));
                    uint8_t b = (uint8_t)juce::jlimit(0, 255, int(lum * 228.0f));

                    float edgeAA = juce::jlimit(0.0f, 1.0f, (maxR - dist) * 1.5f);
                    juce::PixelARGB* px = reinterpret_cast<juce::PixelARGB*>(row + x * data.pixelStride);
                    px->setARGB((uint8_t)(edgeAA * 255.0f), r, g, b);
                }
            }
        }
    }

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MoogLed)
};
