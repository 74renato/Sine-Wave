#pragma once
#include <JuceHeader.h>
#include <cmath>

class MoogPointerLookAndFeel : public juce::LookAndFeel_V4
{
public:
    MoogPointerLookAndFeel() = default;

    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
        float sliderPosProportional, float rotaryStartAngle,
        float rotaryEndAngle, juce::Slider& slider) override
    {
        auto bounds = juce::Rectangle<float>(x, y, width, height).reduced(4.0f);
        auto radius = juce::jmin(bounds.getWidth(), bounds.getHeight()) / 2.0f;
        auto center = bounds.getCentre();
        auto angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

        ensurePlasticGrainImage();

        // 1. OCCLUSIONE DI CONTATTO + OMBRA PORTATA SUL PANNELLO
        {
            juce::DropShadow shadow(juce::Colours::black.withAlpha(0.90f), int(radius * 0.26f),
                { int(radius * 0.10f), int(radius * 0.15f) });
            juce::Path shadowPath;
            shadowPath.addEllipse(bounds);
            shadow.drawForPath(g, shadowPath);

            g.setColour(juce::Colours::black.withAlpha(0.85f));
            g.drawEllipse(bounds.expanded(0.5f), 1.1f);
        }

        // 2. BASE CIRCOLARE CONICA BOMBATA E CONVESSA (PLASTICA SATINATA MULTI-LAYER)
        {
            g.saveState();
            juce::Path skirtClip;
            skirtClip.addEllipse(bounds);
            g.reduceClipRegion(skirtClip);

            juce::ColourGradient skirtGrad(juce::Colour(0xff5e5c63), center.x - radius * 0.65f, center.y - radius * 0.65f,
                juce::Colour(0xff121114), center.x + radius * 0.72f, center.y + radius * 0.72f, false);
            skirtGrad.addColour(0.28, juce::Colour(0xff3c3b40));
            skirtGrad.addColour(0.62, juce::Colour(0xff1c1b1f));
            skirtGrad.addColour(0.90, juce::Colour(0xff353438));
            g.setGradientFill(skirtGrad);
            g.fillEllipse(bounds);

            auto domeBounds = bounds.reduced(radius * 0.06f);
            juce::ColourGradient domeGrad(juce::Colour(0xff6e6c73).withAlpha(0.55f), center.x - radius * 0.55f, center.y - radius * 0.55f,
                juce::Colours::transparentBlack, center.x + radius * 0.25f, center.y + radius * 0.25f, true);
            g.setGradientFill(domeGrad);
            g.fillEllipse(domeBounds);

            // Micro-texture plastica satinata quasi impercettibile
            if (cachedPlasticGrain.isValid())
            {
                g.setTiledImageFill(cachedPlasticGrain, int(bounds.getX()), int(bounds.getY()), 0.032f);
                g.fillEllipse(bounds);
            }

            for (float rTex = radius * 0.64f; rTex < radius; rTex += 1.6f)
            {
                g.setColour(juce::Colours::white.withAlpha(0.025f));
                g.drawEllipse(center.x - rTex, center.y - rTex, rTex * 2.0f, rTex * 2.0f, 0.65f);
            }

            // Rim light morbido sulla bombatura superiore sinistra
            juce::Path highlightArc;
            highlightArc.addCentredArc(center.x, center.y, radius * 0.91f, radius * 0.91f, 0.0f,
                juce::degreesToRadians(-145.0f), juce::degreesToRadians(-35.0f), true);
            g.setColour(juce::Colour(0xffa6a3ab).withAlpha(0.42f));
            g.strokePath(highlightArc, juce::PathStrokeType(1.4f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

            g.restoreState();

            juce::ColourGradient lipGrad(juce::Colour(0xff78757d).withAlpha(0.70f), center.x - radius, center.y - radius,
                juce::Colour(0xff161519).withAlpha(0.75f), center.x + radius, center.y + radius, false);
            g.setGradientFill(lipGrad);
            g.drawEllipse(bounds.reduced(0.5f), 0.9f);
        }

        // 3. ALETTA E MOZZO IN PLASTICA DURA SATINATA (3 LIVELLI PBR)
        float hubR = radius * 0.60f;
        float ptrLen = radius * 0.94f;
        float tailLen = radius * 0.90f;

        g.saveState();
        g.addTransform(juce::AffineTransform::rotation(angle, center.x, center.y));

        float ptrHalfW = radius * 0.14f;
        float neckHalfW = radius * 0.25f;
        float tailHalfW = radius * 0.38f;
        float bevelW = radius * 0.055f;

        juce::Path outerWing;
        outerWing.startNewSubPath(center.x - ptrHalfW, center.y - ptrLen);
        outerWing.lineTo(center.x + ptrHalfW, center.y - ptrLen);
        outerWing.lineTo(center.x + neckHalfW, center.y - hubR * 0.70f);
        outerWing.lineTo(center.x + tailHalfW, center.y + tailLen);
        outerWing.quadraticTo(center.x, center.y + tailLen * 0.80f, center.x - tailHalfW, center.y + tailLen);
        outerWing.lineTo(center.x - neckHalfW, center.y - hubR * 0.70f);
        outerWing.closeSubPath();

        // Livello 1: Occlusione + ombra portata dell'aletta sulla base conica
        {
            juce::Path combinedShadow;
            combinedShadow.addPath(outerWing);
            combinedShadow.addEllipse(center.x - hubR, center.y - hubR, hubR * 2.0f, hubR * 2.0f);

            juce::DropShadow wingShadow(juce::Colours::black.withAlpha(0.92f), 5, { 2, 4 });
            wingShadow.drawForPath(g, combinedShadow);
        }

        // Livello 2: Fianco smussato dell'aletta + micro-texture satinata
        {
            juce::Path combinedOuter;
            combinedOuter.addPath(outerWing);
            combinedOuter.addEllipse(center.x - hubR, center.y - hubR, hubR * 2.0f, hubR * 2.0f);

            g.saveState();
            g.reduceClipRegion(combinedOuter);

            juce::ColourGradient bevelGrad(juce::Colour(0xff525156), center.x - tailHalfW, center.y - ptrLen,
                juce::Colour(0xff232226), center.x + tailHalfW, center.y + tailLen, false);
            bevelGrad.addColour(0.50, juce::Colour(0xff3b3a3e));
            bevelGrad.addColour(0.85, juce::Colour(0xff4a494e));
            g.setGradientFill(bevelGrad);
            g.fillPath(combinedOuter);

            if (cachedPlasticGrain.isValid())
            {
                g.setTiledImageFill(cachedPlasticGrain, int(center.x - radius), int(center.y - radius), 0.03f);
                g.fillPath(combinedOuter);
            }
            g.restoreState();

            g.setColour(juce::Colour(0xff121214));
            g.strokePath(outerWing, juce::PathStrokeType(0.85f));
            g.drawEllipse(center.x - hubR, center.y - hubR, hubR * 2.0f, hubR * 2.0f, 0.85f);
        }
        // Livello 3: Piano superiore dell'aletta + Rim light delicato sullo spigolo
        float topHubR = hubR - bevelW;
        juce::Path topWing;
        topWing.startNewSubPath(center.x - ptrHalfW + bevelW * 0.55f, center.y - ptrLen + bevelW);
        topWing.lineTo(center.x + ptrHalfW - bevelW * 0.55f, center.y - ptrLen + bevelW);
        topWing.lineTo(center.x + neckHalfW - bevelW * 0.85f, center.y - topHubR * 0.70f);
        topWing.lineTo(center.x + tailHalfW - bevelW * 1.15f, center.y + tailLen - bevelW * 1.35f);
        topWing.quadraticTo(center.x, center.y + tailLen * 0.80f - bevelW * 1.35f,
            center.x - tailHalfW + bevelW * 1.15f, center.y + tailLen - bevelW * 1.35f);
        topWing.lineTo(center.x - neckHalfW + bevelW * 0.85f, center.y - topHubR * 0.70f);
        topWing.closeSubPath();

        {
            juce::Path combinedTop;
            combinedTop.addPath(topWing);
            combinedTop.addEllipse(center.x - topHubR, center.y - topHubR, topHubR * 2.0f, topHubR * 2.0f);

            g.saveState();
            g.reduceClipRegion(combinedTop);

            juce::ColourGradient topPlasticGrad(juce::Colour(0xff424146), center.x - topHubR, center.y - ptrLen * 0.6f,
                juce::Colour(0xff222124), center.x + topHubR, center.y + tailLen * 0.6f, false);
            topPlasticGrad.addColour(0.5, juce::Colour(0xff302f33));
            g.setGradientFill(topPlasticGrad);
            g.fillPath(combinedTop);

            if (cachedPlasticGrain.isValid())
            {
                g.setTiledImageFill(cachedPlasticGrain, int(center.x - radius), int(center.y - radius), 0.032f);
                g.fillPath(combinedTop);
            }
            g.restoreState();

            // Rim light morbido sullo spigolo superiore dell'aletta e del mozzo
            g.setColour(juce::Colour(0xff6b6970).withAlpha(0.35f));
            g.strokePath(topWing, juce::PathStrokeType(0.75f));
            g.drawEllipse(center.x - topHubR, center.y - topHubR, topHubR * 2.0f, topHubR * 2.0f, 0.75f);
        }

        // 4. LINEA BIANCA DI PUNTAMENTO INCISA
        float stripeStart = radius * 0.47f;
        float stripeEnd = ptrLen - bevelW * 0.8f;
        g.setColour(juce::Colours::black.withAlpha(0.65f));
        g.fillRoundedRectangle(center.x - 1.75f, center.y - stripeEnd - 0.3f, 3.5f, (stripeEnd - stripeStart) + 0.6f, 1.1f);

        g.setColour(juce::Colour(0xfff5f3ed));
        g.fillRoundedRectangle(center.x - 1.55f, center.y - stripeEnd, 3.1f, stripeEnd - stripeStart, 0.95f);

        g.restoreState();

        // 5. GOLA SCURA (OCCLUSIONE) + CAPPUCCIO IN ALLUMINIO TORNITO CONICO (360° std::atan2)
        float grooveR = radius * 0.47f;
        g.setColour(juce::Colour(0xff0b0b0d));
        g.fillEllipse(center.x - grooveR, center.y - grooveR, grooveR * 2.0f, grooveR * 2.0f);

        g.setColour(juce::Colour(0xff3b3940).withAlpha(0.55f));
        g.drawEllipse(center.x - grooveR + 0.4f, center.y - grooveR + 0.4f, (grooveR - 0.4f) * 2.0f, (grooveR - 0.4f) * 2.0f, 0.65f);

        float capR = radius * 0.42f;
        auto capBounds = juce::Rectangle<float>(center.x - capR, center.y - capR, capR * 2.0f, capR * 2.0f);

        // Livello 1: Occlusione sotto il disco in alluminio
        g.setColour(juce::Colours::black.withAlpha(0.90f));
        g.fillEllipse(capBounds.expanded(0.6f));

        // Livello 2: Cappuccio in alluminio tornito con gradiente conico morbido a 360°
        int capImgSize = juce::jmax(28, int(std::ceil(capR * 4.0f)));
        ensureConicAluminiumImage(capImgSize);
        g.drawImage(cachedConicCap, capBounds, juce::RectanglePlacement::stretchToFit);

        // Livello 3: Smusso lucido perimetrale (Rim Light direzionale delicato)
        {
            juce::ColourGradient capRimGrad(
                juce::Colour(0xfff5f3ed).withAlpha(0.80f), capBounds.getX(), capBounds.getY(),
                juce::Colour(0xff524f4b).withAlpha(0.75f), capBounds.getRight(), capBounds.getBottom(), false);
            capRimGrad.addColour(0.5, juce::Colour(0xffcfccc4).withAlpha(0.65f));
            g.setGradientFill(capRimGrad);
            g.drawEllipse(capBounds.reduced(0.4f), 0.9f);
        }
    }

private:
    juce::Image cachedPlasticGrain;
    juce::Image cachedConicCap;
    int cachedCapDiameter = 0;

    void ensurePlasticGrainImage()
    {
        if (cachedPlasticGrain.isValid())
            return;

        const int size = 64;
        cachedPlasticGrain = juce::Image(juce::Image::ARGB, size, size, true);
        juce::Image::BitmapData data(cachedPlasticGrain, juce::Image::BitmapData::writeOnly);

        juce::Random rng(1337);
        for (int y = 0; y < size; ++y)
        {
            uint8_t* row = data.getLinePointer(y);
            for (int x = 0; x < size; ++x)
            {
                float n = rng.nextFloat();
                uint8_t v = (n > 0.5f) ? 255 : 0;
                uint8_t a = (uint8_t)(std::abs(n - 0.5f) * 2.0f * 160.0f);

                juce::PixelARGB* px = reinterpret_cast<juce::PixelARGB*>(row + x * data.pixelStride);
                px->setARGB(a, v, v, v);
            }
        }
    }

    void ensureConicAluminiumImage(int diameter)
    {
        if (cachedConicCap.isValid() && cachedCapDiameter == diameter)
            return;

        cachedCapDiameter = diameter;
        cachedConicCap = juce::Image(juce::Image::ARGB, diameter, diameter, true);
        juce::Image::BitmapData data(cachedConicCap, juce::Image::BitmapData::writeOnly);

        float center = (diameter - 1) * 0.5f;
        float maxR = diameter * 0.5f;
        const float lightAngle = -2.356194f; // Luce dall'alto-sinistra (-135 deg)
        juce::Random rng(888);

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
                    float conic = 0.34f + 0.36f * lobePrimary + 0.18f * lobeDir;

                    float normR = dist / maxR;
                    float latheRings = std::sin(dist * 1.6f) * 0.015f;
                    float radialBrush = std::sin(angle * 64.0f) * 0.005f;
                    float microNoise = (rng.nextFloat() - 0.5f) * 0.009f;

                    float bevelShade = (normR > 0.94f) ? (1.0f - (normR - 0.94f) * 1.5f) : 1.0f;
                    float lum = juce::jlimit(0.22f, 0.94f, (conic + latheRings + radialBrush + microNoise) * bevelShade);

                    uint8_t r = (uint8_t)juce::jlimit(0, 255, int(lum * 244.0f));
                    uint8_t g = (uint8_t)juce::jlimit(0, 255, int(lum * 241.0f));
                    uint8_t b = (uint8_t)juce::jlimit(0, 255, int(lum * 234.0f));

                    float edgeAA = juce::jlimit(0.0f, 1.0f, (maxR - dist) * 1.5f);
                    uint8_t alpha = (uint8_t)(edgeAA * 255.0f);

                    juce::PixelARGB* px = reinterpret_cast<juce::PixelARGB*>(row + x * data.pixelStride);
                    px->setARGB(alpha, r, g, b);
                }
            }
        }
    }
};
