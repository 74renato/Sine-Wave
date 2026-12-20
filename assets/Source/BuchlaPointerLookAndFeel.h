#pragma once
#include <JuceHeader.h>
#include <cmath>
#include "SynthTheme.h"

class BuchlaPointerLookAndFeel : public juce::LookAndFeel_V4
{
public:
    BuchlaPointerLookAndFeel(BuchlaCapColor initialColor = BuchlaCapColor::Blue)
        : capColor(initialColor)
    {
    }

    void setCapColor(BuchlaCapColor newColor)
    {
        if (capColor != newColor)
        {
            capColor = newColor;
            cachedConicCap = juce::Image();
            cachedCapDiameter = 0;
        }
    }

    BuchlaCapColor getCapColor() const noexcept { return capColor; }

    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
        float sliderPosProportional, float rotaryStartAngle,
        float rotaryEndAngle, juce::Slider& slider) override
    {
        auto bounds = juce::Rectangle<float>(x, y, width, height).reduced(4.0f);
        auto radius = juce::jmin(bounds.getWidth(), bounds.getHeight()) * 0.5f;
        auto center = bounds.getCentre();
        auto angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

        ensureSatinGrainImage();

        float baseR = radius * 0.88f;
        auto baseBounds = juce::Rectangle<float>(center.x - baseR, center.y - baseR, baseR * 2.0f, baseR * 2.0f);

        // 1. OCCLUSIONE DI CONTATTO + OMBRA PORTATA DELLA BASE CILINDRICA
        {
            juce::DropShadow shadow(juce::Colours::black.withAlpha(0.58f), int(radius * 0.28f),
                { int(radius * 0.14f), int(radius * 0.18f) });
            juce::Path shadowPath;
            shadowPath.addEllipse(baseBounds);
            shadow.drawForPath(g, shadowPath);

            g.setColour(juce::Colour(0xff0d0d0c).withAlpha(0.92f));
            g.drawEllipse(baseBounds.expanded(0.5f), 1.2f);
        }

        // 2. BASE CILINDRICA NERO SATINATO (3 LIVELLI PBR)
        {
            g.saveState();
            juce::Path baseClip;
            baseClip.addEllipse(baseBounds);
            g.reduceClipRegion(baseClip);

            juce::ColourGradient baseGrad(
                juce::Colour(0xff52504d), center.x - baseR * 0.68f, center.y - baseR * 0.68f,
                juce::Colour(0xff0e0e0d), center.x + baseR * 0.72f, center.y + baseR * 0.72f, false);
            baseGrad.addColour(0.32, juce::Colour(0xff2e2d2b));
            baseGrad.addColour(0.68, juce::Colour(0xff161615));
            baseGrad.addColour(0.92, juce::Colour(0xff302f2d));
            g.setGradientFill(baseGrad);
            g.fillEllipse(baseBounds);

            if (cachedSatinGrain.isValid())
            {
                g.setTiledImageFill(cachedSatinGrain, int(baseBounds.getX()), int(baseBounds.getY()), 0.03f);
                g.fillEllipse(baseBounds);
            }

            g.restoreState();

            juce::ColourGradient baseRim(
                juce::Colour(0xff96938d).withAlpha(0.78f), baseBounds.getX(), baseBounds.getY(),
                juce::Colour(0xff0d0d0c).withAlpha(0.88f), baseBounds.getRight(), baseBounds.getBottom(), false);
            g.setGradientFill(baseRim);
            g.drawEllipse(baseBounds.reduced(0.45f), 0.95f);
        }

        // 3. PUNTATORE A BARRA STRETTA BUCHLA (BAR KNOB) CON SMUSSO E TACCA BIANCA
        {
            g.saveState();
            g.addTransform(juce::AffineTransform::rotation(angle, center.x, center.y));

            float barHalfTop = radius * 0.17f;
            float barHalfBot = radius * 0.23f;
            float barTopY = center.y - radius * 0.96f;
            float barBotY = center.y + radius * 0.92f;
            float cornerR = radius * 0.08f;

            juce::Path outerBar;
            outerBar.startNewSubPath(center.x - barHalfTop + cornerR, barTopY);
            outerBar.lineTo(center.x + barHalfTop - cornerR, barTopY);
            outerBar.quadraticTo(center.x + barHalfTop, barTopY, center.x + barHalfTop, barTopY + cornerR);
            outerBar.lineTo(center.x + barHalfBot, barBotY - cornerR);
            outerBar.quadraticTo(center.x + barHalfBot, barBotY, center.x + barHalfBot - cornerR, barBotY);
            outerBar.lineTo(center.x - barHalfBot + cornerR, barBotY);
            outerBar.quadraticTo(center.x - barHalfBot, barBotY, center.x - barHalfBot, barBotY - cornerR);
            outerBar.lineTo(center.x - barHalfTop, barTopY + cornerR);
            outerBar.quadraticTo(center.x - barHalfTop, barTopY, center.x - barHalfTop + cornerR, barTopY);
            outerBar.closeSubPath();

            // Livello 1: Ombra portata della barra sulla base cilindrica
            {
                juce::DropShadow barShadow(juce::Colours::black.withAlpha(0.90f), 5, { 2, 3 });
                barShadow.drawForPath(g, outerBar);
            }

            // Livello 2: Fianco smussato della barra
            {
                g.saveState();
                g.reduceClipRegion(outerBar);

                juce::ColourGradient sideGrad(
                    juce::Colour(0xff5e5c58), center.x - barHalfBot, barTopY,
                    juce::Colour(0xff141413), center.x + barHalfBot, barBotY, false);
                sideGrad.addColour(0.45, juce::Colour(0xff333230));
                g.setGradientFill(sideGrad);
                g.fillPath(outerBar);

                if (cachedSatinGrain.isValid())
                {
                    g.setTiledImageFill(cachedSatinGrain, int(center.x - radius), int(center.y - radius), 0.03f);
                    g.fillPath(outerBar);
                }
                g.restoreState();

                g.setColour(juce::Colour(0xff0b0b0a));
                g.strokePath(outerBar, juce::PathStrokeType(0.85f));
            }
            // Livello 3: Piano superiore della barra + Rim light perimetrale
            float inset = radius * 0.042f;
            juce::Path topBar = outerBar;
            topBar.applyTransform(juce::AffineTransform::scale(
                (barHalfBot - inset) / barHalfBot,
                (radius * 0.94f - inset) / (radius * 0.94f),
                center.x, center.y));

            {
                g.saveState();
                g.reduceClipRegion(topBar);

                juce::ColourGradient topGrad(
                    juce::Colour(0xff42403d), center.x - barHalfBot * 0.8f, barTopY,
                    juce::Colour(0xff1b1b19), center.x + barHalfBot * 0.8f, barBotY, false);
                topGrad.addColour(0.5, juce::Colour(0xff292826));
                g.setGradientFill(topGrad);
                g.fillPath(topBar);

                if (cachedSatinGrain.isValid())
                {
                    g.setTiledImageFill(cachedSatinGrain, int(center.x - radius), int(center.y - radius), 0.032f);
                    g.fillPath(topBar);
                }
                g.restoreState();

                g.setColour(juce::Colour(0xff82807a).withAlpha(0.48f));
                g.strokePath(topBar, juce::PathStrokeType(0.75f));
            }

            // 4. LINEA DI PUNTAMENTO BIANCA INCISA SULLA META' SUPERIORE DELLA BARRA
            float stripeStart = center.y - radius * 0.36f;
            float stripeEnd = barTopY + inset * 0.9f;
            float stripeW = juce::jmax(2.0f, radius * 0.062f);

            g.setColour(juce::Colours::black.withAlpha(0.70f));
            g.fillRoundedRectangle(center.x - stripeW * 0.5f - 0.3f, stripeEnd - 0.3f,
                stripeW + 0.6f, (stripeStart - stripeEnd) + 0.6f, stripeW * 0.4f);

            g.setColour(juce::Colour(0xfffaf8f2));
            g.fillRoundedRectangle(center.x - stripeW * 0.5f, stripeEnd,
                stripeW, stripeStart - stripeEnd, stripeW * 0.4f);

            g.restoreState();
        }

        // 5. GOLA SCURA + CAPPUCCIO CENTRALE COLORATO CON CLIP VETTORIALE E GRADIENTE CONICO 360°
        float grooveR = radius * 0.34f;
        g.setColour(juce::Colour(0xff070706));
        g.fillEllipse(center.x - grooveR, center.y - grooveR, grooveR * 2.0f, grooveR * 2.0f);

        float capR = radius * 0.30f;
        auto capBounds = juce::Rectangle<float>(center.x - capR, center.y - capR, capR * 2.0f, capR * 2.0f);

        int capImgSize = juce::jmax(48, int(std::ceil(capR * 8.0f)));
        ensureConicCapImage(capImgSize);

        {
            g.saveState();
            juce::Path capClip;
            capClip.addEllipse(capBounds);
            g.reduceClipRegion(capClip);
            g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);

            g.drawImage(cachedConicCap, capBounds.expanded(0.5f), juce::RectanglePlacement::stretchToFit);
            g.restoreState();
        }


        juce::ColourGradient capRimGrad(
            juce::Colour(0xffffffff).withAlpha(0.88f), capBounds.getX(), capBounds.getY(),
            juce::Colour(0xff141413).withAlpha(0.85f), capBounds.getRight(), capBounds.getBottom(), false);
        g.setGradientFill(capRimGrad);
        g.drawEllipse(capBounds.reduced(0.35f), 0.9f);
    }

private:
    BuchlaCapColor capColor = BuchlaCapColor::Blue;
    juce::Image cachedSatinGrain;
    juce::Image cachedConicCap;
    int cachedCapDiameter = 0;

    void ensureSatinGrainImage()
    {
        if (cachedSatinGrain.isValid())
            return;

        const int size = 64;
        cachedSatinGrain = juce::Image(juce::Image::ARGB, size, size, true);
        juce::Image::BitmapData data(cachedSatinGrain, juce::Image::BitmapData::writeOnly);

        juce::Random rng(2027);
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

    juce::Colour getBaseCapColour() const noexcept
    {
        switch (capColor)
        {
        case BuchlaCapColor::Red:      return juce::Colour(0xffcf2e24);
        case BuchlaCapColor::Yellow:   return juce::Colour(0xffe6b822);
        case BuchlaCapColor::Orange:   return juce::Colour(0xffe35a1e);
        case BuchlaCapColor::White:    return juce::Colour(0xffeae6dc);
        case BuchlaCapColor::Charcoal: return juce::Colour(0xff383735);
        case BuchlaCapColor::Blue:
        default:                       return juce::Colour(0xff1e78d6);
        }
    }

    void ensureConicCapImage(int diameter)
    {
        if (cachedConicCap.isValid() && cachedCapDiameter == diameter)
            return;

        cachedCapDiameter = diameter;
        cachedConicCap = juce::Image(juce::Image::RGB, diameter, diameter, false);
        juce::Image::BitmapData data(cachedConicCap, juce::Image::BitmapData::writeOnly);

        float center = (diameter - 1) * 0.5f;
        float maxR = diameter * 0.5f;
        const float lightAngle = -2.356194f;
        const auto baseCol = getBaseCapColour();
        juce::Random rng(404);

        for (int y = 0; y < diameter; ++y)
        {
            uint8_t* row = data.getLinePointer(y);
            for (int x = 0; x < diameter; ++x)
            {
                float dx = x - center;
                float dy = y - center;
                float dist = std::sqrt(dx * dx + dy * dy);

                float angle = std::atan2(dy, dx);
                float relAngle = angle - lightAngle;

                float lobePrimary = 0.5f + 0.5f * std::cos(relAngle * 2.0f);
                float lobeDir = 0.5f + 0.5f * std::cos(relAngle);
                float conic = 0.28f + 0.42f * lobePrimary + 0.20f * lobeDir;

                float normR = juce::jmin(1.0f, dist / maxR);
                float latheRings = std::sin(dist * 1.15f) * 0.020f;
                float radialBrush = std::sin(angle * 72.0f) * 0.008f;
                float microNoise = (rng.nextFloat() - 0.5f) * 0.009f;
                float bevelShade = (normR > 0.90f) ? (1.0f - (normR - 0.90f) * 1.8f) : 1.0f;

                float lum = juce::jlimit(0.18f, 0.98f, (conic + latheRings + radialBrush + microNoise) * bevelShade);

                juce::Colour shaded = baseCol.withMultipliedBrightness(0.48f + lum * 0.82f);
                if (lum > 0.68f)
                    shaded = shaded.interpolatedWith(juce::Colours::white, (lum - 0.68f) * 0.62f);

                juce::PixelRGB* px = reinterpret_cast<juce::PixelRGB*>(row + x * data.pixelStride);
                px->setARGB(255, shaded.getRed(), shaded.getGreen(), shaded.getBlue());
            }
        }
    }
};
