#pragma once
#include <JuceHeader.h>
#include <cmath>
#include "SynthTheme.h"

class BuchlaKnobLookAndFeel : public juce::LookAndFeel_V4
{
public:
    BuchlaKnobLookAndFeel(BuchlaCapColor initialColor = BuchlaCapColor::Red)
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

        // 1. OCCLUSIONE DI CONTATTO + OMBRA DIREZIONALE PROIETTATA SUL PANNELLO
        {
            // Ombra morbida proiettata in basso a destra (dà altezza fisica al cilindro)
            juce::DropShadow castShadow(juce::Colours::black.withAlpha(0.68f), int(radius * 0.34f),
                { int(radius * 0.16f), int(radius * 0.22f) });
            juce::Path shadowPath;
            shadowPath.addEllipse(bounds);
            castShadow.drawForPath(g, shadowPath);

            // Ombra di contatto stretta alla base (ambient occlusion)
            juce::DropShadow contactShadow(juce::Colours::black.withAlpha(0.85f), int(radius * 0.10f), { 1, 2 });
            contactShadow.drawForPath(g, shadowPath);

            g.setColour(juce::Colour(0xff080807).withAlpha(0.95f));
            g.drawEllipse(bounds.expanded(0.6f), 1.35f);
        }

        // 2. CORPO CILINDRICO ZIGRINATO 3D (KNURLED BARREL CON SPESSORE E RILIEVO)
        const float topBarrelR = radius * 0.77f;
        {
            const int numKnurls = 40;
            const float knurlDepth = juce::jmax(1.25f, radius * 0.036f);

            juce::Path knurlPath;
            const int steps = numKnurls * 4;
            for (int i = 0; i <= steps; ++i)
            {
                float theta = (float(i) / float(steps)) * juce::MathConstants<float>::twoPi;
                float tooth = 0.5f + 0.5f * std::cos((theta + angle) * numKnurls);
                float r = radius - knurlDepth * (1.0f - std::pow(tooth, 1.35f));

                float px = center.x + std::cos(theta) * r;
                float py = center.y + std::sin(theta) * r;

                if (i == 0) knurlPath.startNewSubPath(px, py);
                else        knurlPath.lineTo(px, py);
            }
            knurlPath.closeSubPath();

            // Livello Base: fianco cilindrico scuro con forte contrasto luce (-45°) / ombra (+135°)
            g.saveState();
            g.reduceClipRegion(knurlPath);

            juce::ColourGradient barrelGrad(
                juce::Colour(0xff595754), center.x - radius * 0.75f, center.y - radius * 0.75f,
                juce::Colour(0xff080807), center.x + radius * 0.78f, center.y + radius * 0.78f, false);
            barrelGrad.addColour(0.28, juce::Colour(0xff333230));
            barrelGrad.addColour(0.58, juce::Colour(0xff141413));
            barrelGrad.addColour(0.88, juce::Colour(0xff0a0a09));
            barrelGrad.addColour(0.97, juce::Colour(0xff2c2b29)); // Luce di rimbalzo dal pannello chiaro
            g.setGradientFill(barrelGrad);
            g.fillPath(knurlPath);

            // Micro-texture anodizzata calibrata (opacità 0.03)
            if (cachedSatinGrain.isValid())
            {
                g.setTiledImageFill(cachedSatinGrain, int(bounds.getX()), int(bounds.getY()), 0.03f);
                g.fillPath(knurlPath);
            }

            // Scanalature 3D della zigrinatura lungo tutto lo spessore del fianco (luce + ombra per ogni dente)
            for (int k = 0; k < numKnurls; ++k)
            {
                float theta = (float(k) / float(numKnurls)) * juce::MathConstants<float>::twoPi - angle;
                float lightAlign = std::cos(theta - (-2.356194f));

                float rIn = topBarrelR * 0.96f;
                float rOut = radius - 0.4f;
                float x1 = center.x + std::cos(theta) * rIn;
                float y1 = center.y + std::sin(theta) * rIn;
                float x2 = center.x + std::cos(theta) * rOut;
                float y2 = center.y + std::sin(theta) * rOut;

                if (lightAlign > -0.15f)
                {
                    float alpha = juce::jlimit(0.0f, 0.34f, (lightAlign + 0.15f) * 0.30f);
                    g.setColour(juce::Colours::white.withAlpha(alpha));
                    g.drawLine(x1, y1, x2, y2, 0.95f);
                }

                float shadowTheta = theta + (juce::MathConstants<float>::pi / float(numKnurls));
                g.setColour(juce::Colours::black.withAlpha(0.55f));
                g.drawLine(center.x + std::cos(shadowTheta) * rIn, center.y + std::sin(shadowTheta) * rIn,
                    center.x + std::cos(shadowTheta) * rOut, center.y + std::sin(shadowTheta) * rOut, 1.05f);
            }

            g.restoreState();

            // Rim light perimetrale sulla base zigrinata
            juce::ColourGradient outerRim(
                juce::Colour(0xff9c9992).withAlpha(0.80f), center.x - radius, center.y - radius,
                juce::Colour(0xff080807).withAlpha(0.95f), center.x + radius, center.y + radius, false);
            g.setGradientFill(outerRim);
            g.strokePath(knurlPath, juce::PathStrokeType(0.9f));
        }

        // 3. SPALLA CONICA SUPERIORE SMUSSATA + GOLA DI OCCLUSIONE PROFONDA
        {
            juce::Path shoulderPath;
            shoulderPath.addEllipse(center.x - topBarrelR, center.y - topBarrelR, topBarrelR * 2.0f, topBarrelR * 2.0f);

            juce::DropShadow shoulderShadow(juce::Colours::black.withAlpha(0.85f), 4, { 1, 2 });
            shoulderShadow.drawForPath(g, shoulderPath);

            juce::ColourGradient shoulderGrad(
                juce::Colour(0xff4d4b48), center.x - topBarrelR * 0.72f, center.y - topBarrelR * 0.72f,
                juce::Colour(0xff0c0c0b), center.x + topBarrelR * 0.72f, center.y + topBarrelR * 0.72f, false);
            shoulderGrad.addColour(0.45, juce::Colour(0xff242322));
            g.setGradientFill(shoulderGrad);
            g.fillPath(shoulderPath);

            // Anello speculare sullo spigolo superiore della spalla (rim light -45°)
            juce::ColourGradient shoulderRim(
                juce::Colour(0xffb5b2ab).withAlpha(0.78f), center.x - topBarrelR, center.y - topBarrelR,
                juce::Colour(0xff121110).withAlpha(0.85f), center.x + topBarrelR, center.y + topBarrelR, false);
            g.setGradientFill(shoulderRim);
            g.drawEllipse(center.x - topBarrelR + 0.45f, center.y - topBarrelR + 0.45f,
                (topBarrelR - 0.45f) * 2.0f, (topBarrelR - 0.45f) * 2.0f, 0.95f);
        }

        // Gola di incasso profonda tra spalla nera e cappuccio colorato
        float grooveR = radius * 0.67f;
        g.setColour(juce::Colour(0xff040404));
        g.fillEllipse(center.x - grooveR, center.y - grooveR, grooveR * 2.0f, grooveR * 2.0f);

        // 4. CAPPUCCIO SUPERIORE COLORATO CON CLIP VETTORIALE ANTI-ALIASING E RIFLESSO CONICO 360°
        float capR = radius * 0.625f;
        auto capBounds = juce::Rectangle<float>(center.x - capR, center.y - capR, capR * 2.0f, capR * 2.0f);

        // Oversampling 4x + clip path vettoriale per bordi perfettamente lisci senza scalettatura
        int capImgSize = juce::jmax(64, int(std::ceil(capR * 8.0f)));
        ensureConicCapImage(capImgSize);

        {
            g.saveState();
            juce::Path capClip;
            capClip.addEllipse(capBounds);
            g.reduceClipRegion(capClip);

            g.drawImage(cachedConicCap, capBounds.expanded(0.5f), juce::RectanglePlacement::stretchToFit);

            // Sottile bombatura/smusso interno per profondità tattile
            juce::ColourGradient domeOverlay(
                juce::Colour(0xffffffff).withAlpha(0.14f), capBounds.getX(), capBounds.getY(),
                juce::Colour(0xff000000).withAlpha(0.22f), capBounds.getRight(), capBounds.getBottom(), false);
            domeOverlay.addColour(0.50, juce::Colour(0x00ffffff));
            g.setGradientFill(domeOverlay);
            g.fillEllipse(capBounds);

            g.restoreState();
        }

        // Doppio smusso metallico perimetrale sul bordo del cappuccio (Rim Light nitido)
        {
            juce::ColourGradient capRimGrad(
                juce::Colour(0xffffffff).withAlpha(0.88f), capBounds.getX(), capBounds.getY(),
                juce::Colour(0xff141413).withAlpha(0.85f), capBounds.getRight(), capBounds.getBottom(), false);
            capRimGrad.addColour(0.48, juce::Colour(0xffcfccc4).withAlpha(0.50f));
            g.setGradientFill(capRimGrad);
            g.drawEllipse(capBounds.reduced(0.4f), 1.05f);

            g.setColour(juce::Colours::black.withAlpha(0.75f));
            g.drawEllipse(capBounds, 0.7f);
        }

        // 5. TACCA RADIALE AD ALTO CONTRASTO SUL CAPPUCCIO E SUL FIANCO
        {
            g.saveState();
            g.addTransform(juce::AffineTransform::rotation(angle, center.x, center.y));

            const bool isLightCap = (capColor == BuchlaCapColor::White || capColor == BuchlaCapColor::Yellow);
            const auto lineCol = isLightCap ? juce::Colour(0xff141413) : juce::Colour(0xfffaf8f2);
            const auto shadowCol = isLightCap ? juce::Colours::white.withAlpha(0.45f) : juce::Colours::black.withAlpha(0.80f);

            float lineStart = capR * 0.14f;
            float lineEnd = radius * 0.96f;
            float lineThick = juce::jmax(2.3f, radius * 0.072f);

            g.setColour(shadowCol);
            g.fillRoundedRectangle(center.x - lineThick * 0.5f - 0.35f, center.y - lineEnd - 0.35f,
                lineThick + 0.7f, (lineEnd - lineStart) + 0.7f, lineThick * 0.45f);

            g.setColour(lineCol);
            g.fillRoundedRectangle(center.x - lineThick * 0.5f, center.y - lineEnd,
                lineThick, lineEnd - lineStart, lineThick * 0.42f);

            g.restoreState();
        }
    }

private:
    BuchlaCapColor capColor = BuchlaCapColor::Red;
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

        juce::Random rng(2025);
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
        case BuchlaCapColor::Blue:     return juce::Colour(0xff2074d4);
        case BuchlaCapColor::Yellow:   return juce::Colour(0xffe6b822);
        case BuchlaCapColor::Orange:   return juce::Colour(0xffe35a1e);
        case BuchlaCapColor::White:    return juce::Colour(0xffeae6dc);
        case BuchlaCapColor::Charcoal: return juce::Colour(0xff383735);
        case BuchlaCapColor::Red:
        default:                       return juce::Colour(0xffcf2e24);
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
        juce::Random rng(303);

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
