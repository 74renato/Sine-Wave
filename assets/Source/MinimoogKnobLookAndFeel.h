#pragma once
#include <JuceHeader.h>
#include <cmath>

class MinimoogKnobLookAndFeel : public juce::LookAndFeel_V4
{
public:
    MinimoogKnobLookAndFeel() = default;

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
            juce::DropShadow shadow(juce::Colours::black.withAlpha(0.92f), int(radius * 0.28f),
                { int(radius * 0.11f), int(radius * 0.16f) });
            juce::Path shadowPath;
            shadowPath.addEllipse(bounds);
            shadow.drawForPath(g, shadowPath);

            // Anello stretto di occlusione ambientale alla base della gonna
            g.setColour(juce::Colours::black.withAlpha(0.95f));
            g.drawEllipse(bounds.expanded(0.6f), 1.4f);
        }

        // 2. BASE CIRCOLARE CONICA BOMBATA E CONVESSA (PLASTICA SATINATA MULTI-LAYER)
        {
            g.saveState();
            juce::Path skirtClip;
            skirtClip.addEllipse(bounds);
            g.reduceClipRegion(skirtClip);

            // Layer Base: gradiente conico convesso (luce alto-sinistra -45°, riflesso di rimbalzo basso-destra)
            juce::ColourGradient skirtGrad(juce::Colour(0xff636169), center.x - radius * 0.65f, center.y - radius * 0.65f,
                juce::Colour(0xff100f12), center.x + radius * 0.72f, center.y + radius * 0.72f, false);
            skirtGrad.addColour(0.28, juce::Colour(0xff3e3d42));
            skirtGrad.addColour(0.62, juce::Colour(0xff1a191d));
            skirtGrad.addColour(0.90, juce::Colour(0xff36353a));
            g.setGradientFill(skirtGrad);
            g.fillEllipse(bounds);

            // Layer Bombatura: luce diffusa sulla curvatura superiore
            auto domeBounds = bounds.reduced(radius * 0.06f);
            juce::ColourGradient domeGrad(juce::Colour(0xff78767d).withAlpha(0.55f), center.x - radius * 0.55f, center.y - radius * 0.55f,
                juce::Colours::transparentBlack, center.x + radius * 0.25f, center.y + radius * 0.25f, true);
            g.setGradientFill(domeGrad);
            g.fillEllipse(domeBounds);

            // Layer Micro-Texture Plastica Satinata (intervento quasi impercettibile)
            if (cachedPlasticGrain.isValid())
            {
                g.setTiledImageFill(cachedPlasticGrain, int(bounds.getX()), int(bounds.getY()), 0.035f);
                g.fillEllipse(bounds);
            }



            // Tornitura circolare fine sulla gonna
            for (float rTex = radius * 0.85f; rTex < radius; rTex += 1.5f)
            {
                g.setColour(juce::Colours::white.withAlpha(0.03f));
                g.drawEllipse(center.x - rTex, center.y - rTex, rTex * 2.0f, rTex * 2.0f, 0.65f);
            }

            // Layer Rim Light: riflesso speculare curvo sulla bombatura in alto a sinistra
            juce::Path highlightArc;
            highlightArc.addCentredArc(center.x, center.y, radius * 0.91f, radius * 0.91f, 0.0f,
                juce::degreesToRadians(-148.0f), juce::degreesToRadians(-32.0f), true);
            g.setColour(juce::Colour(0xffb8b5bd).withAlpha(0.55f));
            g.strokePath(highlightArc, juce::PathStrokeType(1.6f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

            g.restoreState();

            // Smusso perimetrale della base con gradiente direzionale
            juce::ColourGradient lipGrad(juce::Colour(0xff85828a).withAlpha(0.80f), center.x - radius, center.y - radius,
                juce::Colour(0xff141317).withAlpha(0.85f), center.x + radius, center.y + radius, false);
            g.setGradientFill(lipGrad);
            g.drawEllipse(bounds.reduced(0.5f), 1.0f);
        }

        // Solco profondo di separazione tra gonna bombata e corpo scanalato (Occlusione)
        float grooveR = radius * 0.84f;
        g.setColour(juce::Colour(0xff060607));
        g.fillEllipse(center.x - grooveR, center.y - grooveR, grooveR * 2.0f, grooveR * 2.0f);

        // 3. CORPO SCANALATO 3D A 8 LOBI IN PLASTICA SATINATA (3 LIVELLI PBR)
        float bodyOuterR = radius * 0.82f;
        float bodyInnerR = radius * 0.71f;
        float bevelInset = radius * 0.045f;
        int numFlutes = 8;

        auto buildFlutedPath = [&](float rOut, float rIn)
            {
                juce::Path p;
                int steps = 160;
                for (int i = 0; i <= steps; ++i)
                {
                    float theta = (float(i) / float(steps)) * juce::MathConstants<float>::twoPi;
                    float wave = 0.5f + 0.5f * std::cos(theta * numFlutes);
                    float r = juce::jmap(std::pow(wave, 1.35f), rIn, rOut);

                    float px = center.x + std::cos(theta + angle) * r;
                    float py = center.y + std::sin(theta + angle) * r;

                    if (i == 0) p.startNewSubPath(px, py);
                    else        p.lineTo(px, py);
                }
                p.closeSubPath();
                return p;
            };

        auto outerFlute = buildFlutedPath(bodyOuterR, bodyInnerR);
        auto topFlute = buildFlutedPath(bodyOuterR - bevelInset, bodyInnerR - bevelInset * 0.8f);

        // Livello 1: Ombra di contatto profonda del corpo scanalato sulla gonna
        {
            juce::DropShadow bodyShadow(juce::Colours::black.withAlpha(0.95f), 6, { 2, 4 });
            bodyShadow.drawForPath(g, outerFlute);
        }

        // Livello 2: Fianco smussato + micro-texture plastica
        {
            g.saveState();
            g.reduceClipRegion(outerFlute);

            juce::ColourGradient sideGrad(juce::Colour(0xff636069), center.x - bodyOuterR * 0.7f, center.y - bodyOuterR * 0.7f,
                juce::Colour(0xff19181c), center.x + bodyOuterR * 0.7f, center.y + bodyOuterR * 0.7f, false);
            g.setGradientFill(sideGrad);
            g.fillPath(outerFlute);

            if (cachedPlasticGrain.isValid())
            {
                g.setTiledImageFill(cachedPlasticGrain, int(center.x - bodyOuterR), int(center.y - bodyOuterR), 0.03f);
                g.fillPath(outerFlute);
            }
            g.restoreState();

            // Rim light delicato lungo il perimetro esterno delle scanalature
            juce::ColourGradient outerRim(juce::Colour(0xff73707a).withAlpha(0.35f), center.x - bodyOuterR, center.y - bodyOuterR,
                juce::Colour(0xff121114).withAlpha(0.45f), center.x + bodyOuterR, center.y + bodyOuterR, false);
            g.setGradientFill(outerRim);
            g.strokePath(outerFlute, juce::PathStrokeType(0.75f));
        }

        // Livello 3: Piano superiore del corpo scanalato + Rim Light morbido sullo spigolo
        {
            g.saveState();
            g.reduceClipRegion(topFlute);

            juce::ColourGradient topGrad(juce::Colour(0xff424047), center.x - bodyOuterR * 0.6f, center.y - bodyOuterR * 0.6f,
                juce::Colour(0xff1c1b1f), center.x + bodyOuterR * 0.6f, center.y + bodyOuterR * 0.6f, false);
            topGrad.addColour(0.5, juce::Colour(0xff2f2d33));
            g.setGradientFill(topGrad);
            g.fillPath(topFlute);

            if (cachedPlasticGrain.isValid())
            {
                g.setTiledImageFill(cachedPlasticGrain, int(center.x - bodyOuterR), int(center.y - bodyOuterR), 0.035f);
                g.fillPath(topFlute);
            }
            g.restoreState();

            juce::ColourGradient bevelRim(juce::Colour(0xff636069).withAlpha(0.32f), center.x - bodyOuterR * 0.8f, center.y - bodyOuterR * 0.8f,
                juce::Colour(0xff151417).withAlpha(0.40f), center.x + bodyOuterR * 0.8f, center.y + bodyOuterR * 0.8f, false);
            g.setGradientFill(bevelRim);
            g.strokePath(topFlute, juce::PathStrokeType(0.7f));
        }



        // 4. INDICATORE BIANCO INCISO (TACCA SULLA GONNA + PUNTINO SUL CORPO)
        {
            g.saveState();
            g.addTransform(juce::AffineTransform::rotation(angle, center.x, center.y));

            float lineStart = radius * 0.81f;
            float lineEnd = radius * 0.97f;

            // Micro-ombra di incasso della vernice bianca
            g.setColour(juce::Colours::black.withAlpha(0.75f));
            g.fillRoundedRectangle(center.x - 1.5f, center.y - lineEnd - 0.4f, 3.0f, (lineEnd - lineStart) + 0.8f, 1.1f);

            g.setColour(juce::Colour(0xfff7f5ef));
            g.fillRoundedRectangle(center.x - 1.35f, center.y - lineEnd, 2.7f, lineEnd - lineStart, 0.95f);

            float dotR = radius * 0.048f;
            float dotY = center.y - (radius * 0.67f);
            g.setColour(juce::Colours::black.withAlpha(0.75f));
            g.fillEllipse(center.x - dotR - 0.3f, dotY - dotR - 0.3f, (dotR + 0.3f) * 2.0f, (dotR + 0.3f) * 2.0f);

            g.setColour(juce::Colour(0xfff7f5ef));
            g.fillEllipse(center.x - dotR, dotY - dotR, dotR * 2.0f, dotR * 2.0f);

            g.restoreState();
        }

        // 5. GOLA SCURA (OCCLUSIONE) + CAPPUCCIO IN ALLUMINIO TORNITO CONICO (360° std::atan2)
        float bevelR = radius * 0.58f;
        g.setColour(juce::Colour(0xff08080a));
        g.fillEllipse(center.x - bevelR, center.y - bevelR, bevelR * 2.0f, bevelR * 2.0f);

        // Sottile anello di rimbalzo interno nella gola
        g.setColour(juce::Colour(0xff3b3940).withAlpha(0.65f));
        g.drawEllipse(center.x - bevelR + 0.5f, center.y - bevelR + 0.5f, (bevelR - 0.5f) * 2.0f, (bevelR - 0.5f) * 2.0f, 0.7f);

        float capR = radius * 0.52f;
        auto capBounds = juce::Rectangle<float>(center.x - capR, center.y - capR, capR * 2.0f, capR * 2.0f);

        // Livello 1: Occlusione sotto il disco in alluminio
        g.setColour(juce::Colours::black.withAlpha(0.95f));
        g.fillEllipse(capBounds.expanded(0.8f));

        // Livello 2: Immagine cacheata del disco tornito pixel-by-pixel (gradiente conico continuo)
        int capImgSize = juce::jmax(32, int(std::ceil(capR * 4.0f))); // Oversampling 2x
        ensureConicAluminiumImage(capImgSize);
        g.drawImage(cachedConicCap, capBounds, juce::RectanglePlacement::stretchToFit);

        // Livello 3: Smusso lucido perimetrale (Rim Light direzionale sul bordo del cappuccio)
        {
            juce::ColourGradient capRimGrad(
                juce::Colour(0xffffffff).withAlpha(0.90f), capBounds.getX(), capBounds.getY(),
                juce::Colour(0xff4a4844).withAlpha(0.85f), capBounds.getRight(), capBounds.getBottom(), false);
            capRimGrad.addColour(0.5, juce::Colour(0xffd6d3cc).withAlpha(0.75f));
            g.setGradientFill(capRimGrad);
            g.drawEllipse(capBounds.reduced(0.45f), 1.05f);
        }
    }

private:
    juce::Image cachedPlasticGrain;
    juce::Image cachedConicCap;
    int cachedCapDiameter = 0;

    // Genera una tile 64x64 di micro-grana per plastica stampata satinata (una sola volta)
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

    // Genera il cappuccio in alluminio spazzolato con calcolo angolare continuo (std::atan2)
    void ensureConicAluminiumImage(int diameter)
    {
        if (cachedConicCap.isValid() && cachedCapDiameter == diameter)
            return;

        cachedCapDiameter = diameter;
        cachedConicCap = juce::Image(juce::Image::ARGB, diameter, diameter, true);
        juce::Image::BitmapData data(cachedConicCap, juce::Image::BitmapData::writeOnly);

        float center = (diameter - 1) * 0.5f;
        float maxR = diameter * 0.5f;
        const float lightAngle = -2.356194f; // Luce principale da alto-sinistra (-135 deg)
        juce::Random rng(777);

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

                    // Riflessione conica setosa e continua a 360° (transizioni morbide)
                    float lobePrimary = 0.5f + 0.5f * std::cos(relAngle * 2.0f);
                    float lobeDir = 0.5f + 0.5f * std::cos(relAngle);

                    float conic = 0.34f + 0.36f * lobePrimary + 0.18f * lobeDir;

                    // Micro-tornitura concentrica appena percettibile
                    float normR = dist / maxR;
                    float latheRings = std::sin(dist * 1.6f) * 0.016f;
                    float radialBrush = std::sin(angle * 64.0f) * 0.006f;
                    float microNoise = (rng.nextFloat() - 0.5f) * 0.010f;

                    // Leggera smussatura perimetrale
                    float bevelShade = (normR > 0.94f) ? (1.0f - (normR - 0.94f) * 1.5f) : 1.0f;

                    float lum = juce::jlimit(0.22f, 0.94f, (conic + latheRings + radialBrush + microNoise) * bevelShade);



                    // Tinta alluminio naturale leggermente calda
                    uint8_t r = (uint8_t)juce::jlimit(0, 255, int(lum * 244.0f));
                    uint8_t g = (uint8_t)juce::jlimit(0, 255, int(lum * 241.0f));
                    uint8_t b = (uint8_t)juce::jlimit(0, 255, int(lum * 234.0f));

                    // Antialiasing morbido sul bordo esterno del cerchio
                    float edgeAA = juce::jlimit(0.0f, 1.0f, (maxR - dist) * 1.5f);
                    uint8_t alpha = (uint8_t)(edgeAA * 255.0f);

                    juce::PixelARGB* px = reinterpret_cast<juce::PixelARGB*>(row + x * data.pixelStride);
                    px->setARGB(alpha, r, g, b);
                }
            }
        }
    }
};

