#pragma once
#include <JuceHeader.h>
#include <cmath>
#include "SynthTheme.h"

class SynthModulePanel : public juce::Component
{
public:
    SynthModulePanel(const juce::String& sectionTitle = "SECTION TITLE",
        int numColumns = 2,
        bool showCornerScrews = true,
        SynthTheme initialTheme = SynthTheme::Moog)
        : title(sectionTitle),
        columns(juce::jmax(1, numColumns)),
        hasScrews(showCornerScrews),
        currentTheme(initialTheme)
    {
        setInterceptsMouseClicks(false, true);
    }

    void setTheme(SynthTheme newTheme)
    {
        if (currentTheme != newTheme)
        {
            currentTheme = newTheme;
            cachedTexture = juce::Image();
            cachedScrewCap = juce::Image();
            cachedScrewDiameter = 0;

            if (getWidth() > 0 && getHeight() > 0)
                generatePanelTexture(getWidth(), getHeight());

            resized();
            repaint();
        }
    }

    SynthTheme getTheme() const noexcept { return currentTheme; }

    // false: niente cornice serigrafata ne' titolo (le etichette stanno su tutto il pannello)
    void setFrameVisible(bool visible) { frameVisible = visible; repaint(); }

    void setSectionTitle(const juce::String& newTitle)
    {
        title = newTitle;
        repaint();
    }

    void setColumns(int numColumns)
    {
        columns = juce::jmax(1, numColumns);
        resized();
    }

    void addControl(juce::Component& control)
    {
        controls.add(&control);
        addAndMakeVisible(control);
        resized();
    }

    void clearControls()
    {
        for (auto* c : controls)
            removeChildComponent(c);
        controls.clear();
        resized();
    }

    juce::Rectangle<int> getContentBounds() const
    {
        auto b = getLocalBounds();
        int sideMargin = hasScrews ? 26 : 10;

        if (currentTheme == SynthTheme::Buchla)
        {
            int topArea = title.isNotEmpty() ? 32 : (hasScrews ? 22 : 10);
            int bottomMargin = hasScrews ? 22 : 10;
            return b.withTrimmedLeft(sideMargin)
                .withTrimmedRight(sideMargin)
                .withTrimmedTop(topArea)
                .withTrimmedBottom(bottomMargin);
        }

        int topMargin = hasScrews ? 22 : 10;
        int bottomArea = title.isNotEmpty() ? 38 : 10;

        return b.withTrimmedLeft(sideMargin)
            .withTrimmedRight(sideMargin)
            .withTrimmedTop(topMargin)
            .withTrimmedBottom(bottomArea + (hasScrews ? 12 : 0));
    }

    void resized() override
    {
        if (getWidth() > 0 && getHeight() > 0)
        {
            if (!cachedTexture.isValid() || cachedTexture.getWidth() != getWidth() || cachedTexture.getHeight() != getHeight())
                generatePanelTexture(getWidth(), getHeight());
        }

        layoutControlsAutomatically();
    }

    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        if (bounds.isEmpty()) return;

        auto panelRect = bounds.reduced(2.0f);
        const bool isBuchla = (currentTheme == SynthTheme::Buchla);

        // 1. LIVELLO OCCLUSIONE + OMBRA PORTATA DEL PANNELLO SULLO CHASSIS
        {
            juce::DropShadow panelShadow(juce::Colours::black.withAlpha(isBuchla ? 0.65f : 0.85f), 10, { 3, 5 });
            juce::Path panelPath;
            panelPath.addRoundedRectangle(panelRect, isBuchla ? 3.5f : 4.5f);
            panelShadow.drawForPath(g, panelPath);

            g.setColour(juce::Colours::black.withAlpha(isBuchla ? 0.55f : 0.90f));
            g.drawRoundedRectangle(panelRect.expanded(0.5f), isBuchla ? 3.8f : 4.8f, 1.1f);
        }

        // 2. SUPERFICIE BASE CON MICRO-TEXTURE CACHEATA (VINILE MOOG / ALLUMINIO SPAZZOLATO BUCHLA)
        {
            g.saveState();
            juce::Path clipPath;
            clipPath.addRoundedRectangle(panelRect, isBuchla ? 3.5f : 4.5f);
            g.reduceClipRegion(clipPath);

            if (cachedTexture.isValid())
                g.drawImageAt(cachedTexture, 0, 0);
            else
            {
                g.setColour(isBuchla ? juce::Colour(0xffd8d5ce) : juce::Colour(0xff2b2926));
                g.fillRoundedRectangle(panelRect, isBuchla ? 3.5f : 4.5f);
            }
            // Vignettatura direzionale PBR calibrata su alluminio anodizzato chiaro (-45°)
            if (isBuchla)
            {
                juce::ColourGradient ambientGrad(
                    juce::Colour(0xffffffff).withAlpha(0.24f), panelRect.getX(), panelRect.getY(),
                    juce::Colour(0xff6b675e).withAlpha(0.14f), panelRect.getRight(), panelRect.getBottom(), false);
                ambientGrad.addColour(0.55, juce::Colour(0x00ffffff));
                g.setGradientFill(ambientGrad);
                g.fillRect(panelRect);
            }

            else
            {
                juce::ColourGradient ambientGrad(
                    juce::Colour(0xffffffff).withAlpha(0.045f), panelRect.getX(), panelRect.getY(),
                    juce::Colour(0xff000000).withAlpha(0.22f), panelRect.getRight(), panelRect.getBottom(), false);
                g.setGradientFill(ambientGrad);
                g.fillRect(panelRect);
            }

            g.restoreState();
        }

        // 3. SMUSSO PERIMETRALE A DOPPIO CONTRASTO (RIM LIGHT + RIENTRO SCURO)
        if (isBuchla)
        {
            juce::ColourGradient rimGrad(
                juce::Colour(0xffffffff).withAlpha(0.92f), panelRect.getX(), panelRect.getY(),
                juce::Colour(0xff6b6860).withAlpha(0.85f), panelRect.getRight(), panelRect.getBottom(), false);
            rimGrad.addColour(0.48, juce::Colour(0xffd0cdc5).withAlpha(0.55f));
            g.setGradientFill(rimGrad);
            g.drawRoundedRectangle(panelRect.reduced(0.5f), 3.2f, 1.15f);

            g.setColour(juce::Colour(0xff8c887e).withAlpha(0.45f));
            g.drawRoundedRectangle(panelRect.reduced(1.5f), 2.8f, 0.75f);
        }
        else
        {
            juce::ColourGradient rimGrad(
                juce::Colour(0xff75716a).withAlpha(0.85f), panelRect.getX(), panelRect.getY(),
                juce::Colour(0xff141312).withAlpha(0.90f), panelRect.getRight(), panelRect.getBottom(), false);
            rimGrad.addColour(0.45, juce::Colour(0xff423f3b).withAlpha(0.65f));
            g.setGradientFill(rimGrad);
            g.drawRoundedRectangle(panelRect.reduced(0.5f), 4.2f, 1.1f);

            g.setColour(juce::Colour(0xff121110).withAlpha(0.75f));
            g.drawRoundedRectangle(panelRect.reduced(1.5f), 3.6f, 0.8f);
        }

        // 4. SERIGRAFIA (MOOG: BIANCO CALDO IN BASSO / BUCHLA: ANTRACITE 0xff1a1918 INTERROTTA IN ALTO)
        float frameInset = hasScrews ? juce::jmin(24.0f, bounds.getWidth() * 0.12f) : 8.0f;
        float frameLeft = frameInset;
        float frameRight = bounds.getWidth() - frameInset;
        float frameTop = hasScrews ? 18.0f : 8.0f;
        float frameBottom = bounds.getHeight() - (hasScrews ? 18.0f : 8.0f);

        auto silkRect = juce::Rectangle<float>(frameLeft, frameTop,
            juce::jmax(10.0f, frameRight - frameLeft),
            juce::jmax(10.0f, frameBottom - frameTop));

        if (isBuchla && frameVisible)
        {
            const auto inkColour = juce::Colour(0xff1a1918);
            const float cornerR = 6.5f;
            const float strokeW = 1.45f;

            if (title.isNotEmpty() && silkRect.getWidth() > 60.0f)
            {
                juce::Font titleFont(juce::FontOptions(13.5f, juce::Font::bold));
                g.setFont(titleFont);

                float textW = juce::GlyphArrangement::getStringWidth(titleFont, title);
                float gapHalf = juce::jmin(silkRect.getWidth() * 0.36f, textW * 0.5f + 10.0f);
                float cx = silkRect.getCentreX();


                juce::Path openFrame;
                openFrame.startNewSubPath(cx - gapHalf, silkRect.getY());
                openFrame.lineTo(silkRect.getX() + cornerR, silkRect.getY());
                openFrame.addArc(silkRect.getX(), silkRect.getY(), cornerR * 2.0f, cornerR * 2.0f,
                    juce::MathConstants<float>::twoPi, juce::MathConstants<float>::pi * 1.5f);
                openFrame.lineTo(silkRect.getX(), silkRect.getBottom() - cornerR);
                openFrame.addArc(silkRect.getX(), silkRect.getBottom() - cornerR * 2.0f, cornerR * 2.0f, cornerR * 2.0f,
                    juce::MathConstants<float>::pi * 1.5f, juce::MathConstants<float>::pi);
                openFrame.lineTo(silkRect.getRight() - cornerR, silkRect.getBottom());
                openFrame.addArc(silkRect.getRight() - cornerR * 2.0f, silkRect.getBottom() - cornerR * 2.0f, cornerR * 2.0f, cornerR * 2.0f,
                    juce::MathConstants<float>::pi, juce::MathConstants<float>::halfPi);
                openFrame.lineTo(silkRect.getRight(), silkRect.getY() + cornerR);
                openFrame.addArc(silkRect.getRight() - cornerR * 2.0f, silkRect.getY(), cornerR * 2.0f, cornerR * 2.0f,
                    juce::MathConstants<float>::halfPi, 0.0f);
                openFrame.lineTo(cx + gapHalf, silkRect.getY());

                g.setColour(juce::Colours::white.withAlpha(0.32f));
                g.strokePath(openFrame, juce::PathStrokeType(strokeW), juce::AffineTransform::translation(0.0f, 0.65f));

                g.setColour(inkColour);
                g.strokePath(openFrame, juce::PathStrokeType(strokeW));

                auto titleBox = juce::Rectangle<float>(cx - gapHalf, silkRect.getY() - 10.0f, gapHalf * 2.0f, 20.0f);
                g.drawText(title, titleBox.toNearestInt(), juce::Justification::centred, true);
            }
            else
            {
                g.setColour(juce::Colours::white.withAlpha(0.32f));
                g.drawRoundedRectangle(silkRect.translated(0.0f, 0.65f), cornerR, strokeW);

                g.setColour(inkColour);
                g.drawRoundedRectangle(silkRect, cornerR, strokeW);
            }
        }
        else if (! isBuchla)
        {
            auto silkColour = juce::Colour(0xffe6e1d6);

            g.setColour(juce::Colours::black.withAlpha(0.45f));
            g.drawRoundedRectangle(silkRect.translated(0.6f, 0.8f), 3.5f, 1.6f);

            g.setColour(silkColour);
            g.drawRoundedRectangle(silkRect, 3.5f, 1.6f);

            if (title.isNotEmpty() && silkRect.getHeight() > 45.0f)
            {
                float headerH = 26.0f;
                float dividerY = silkRect.getBottom() - headerH;

                g.setColour(juce::Colours::black.withAlpha(0.45f));
                g.drawLine(silkRect.getX(), dividerY + 0.8f, silkRect.getRight(), dividerY + 0.8f, 1.6f);

                g.setColour(silkColour);
                g.drawLine(silkRect.getX(), dividerY, silkRect.getRight(), dividerY, 1.6f);

                auto titleBounds = juce::Rectangle<float>(silkRect.getX(), dividerY, silkRect.getWidth(), headerH);
                g.setFont(juce::FontOptions(14.0f, juce::Font::bold));
                g.drawText(title, titleBounds.toNearestInt(), juce::Justification::centred, true);
            }
        }
        // 5. VITI DI FISSAGGIO METALLICHE CON GRADIENTE CONICO REALE (360°)
        if (hasScrews)
        {
            float screwOffset = 12.0f;
            float screwRadius = 5.6f;

            drawScrew(g, screwOffset, screwOffset, screwRadius, 0.35f);
            drawScrew(g, bounds.getWidth() - screwOffset, screwOffset, screwRadius, 1.15f);
            drawScrew(g, screwOffset, bounds.getHeight() - screwOffset, screwRadius, 2.10f);
            drawScrew(g, bounds.getWidth() - screwOffset, bounds.getHeight() - screwOffset, screwRadius, 0.80f);
        }
    }

private:
    juce::String title;
    int columns;
    bool hasScrews;
    bool frameVisible = true;
    SynthTheme currentTheme = SynthTheme::Moog;
    juce::Image cachedTexture;
    juce::Image cachedScrewCap;
    int cachedScrewDiameter = 0;
    juce::Array<juce::Component*> controls;

    void layoutControlsAutomatically()
    {
        if (controls.isEmpty())
            return;

        auto area = getContentBounds().reduced(6);
        if (area.isEmpty())
            return;

        int numItems = controls.size();
        int cols = juce::jmin(columns, numItems);
        int rows = (numItems + cols - 1) / cols;

        const int gapX = 10;
        const int gapY = 8;

        int cellW = (area.getWidth() - gapX * (cols - 1)) / cols;
        int cellH = (area.getHeight() - gapY * (rows - 1)) / rows;

        for (int i = 0; i < numItems; ++i)
        {
            int r = i / cols;
            int c = i % cols;

            int x = area.getX() + c * (cellW + gapX);
            int y = area.getY() + r * (cellH + gapY);

            controls[i]->setBounds(juce::Rectangle<int>(x, y, cellW, cellH));
        }
    }

    void generatePanelTexture(int w, int h)
    {
        cachedTexture = juce::Image(juce::Image::RGB, w, h, false);
        juce::Image::BitmapData data(cachedTexture, juce::Image::BitmapData::writeOnly);

        if (currentTheme == SynthTheme::Buchla)
        {
            // Alluminio anodizzato spazzolato orizzontalmente (0xffd8d5ce) con micro-texture calibrata
            juce::Random rng(200);
            const float baseR = 216.0f;
            const float baseG = 213.0f;
            const float baseB = 206.0f;

            for (int y = 0; y < h; ++y)
            {
                uint8_t* row = data.getLinePointer(y);
                float lineStreak = (rng.nextFloat() - 0.5f) * 3.8f;
                float fineWave = std::sin(y * 1.45f) * 1.2f;

                for (int x = 0; x < w; ++x)
                {
                    float horizMod = std::sin(x * 0.045f + y * 0.7f) * 0.8f;
                    float microGrain = (rng.nextFloat() - 0.5f) * 2.2f;
                    float delta = lineStreak + fineWave + horizMod + microGrain;

                    uint8_t r = (uint8_t)juce::jlimit(0, 255, int(baseR + delta));
                    uint8_t g = (uint8_t)juce::jlimit(0, 255, int(baseG + delta));
                    uint8_t b = (uint8_t)juce::jlimit(0, 255, int(baseB + delta * 0.96f));

                    juce::PixelRGB* px = reinterpret_cast<juce::PixelRGB*>(row + x * data.pixelStride);
                    px->setARGB(255, r, g, b);
                }
            }
            return;
        }

        // Tema Moog: vinile/tolex organico
        juce::Random rng(42);
        int gridW = (w / 3) + 2;
        int gridH = (h / 3) + 2;
        juce::Array<float> macroNoise;
        macroNoise.resize(gridW * gridH);

        for (int i = 0; i < macroNoise.size(); ++i)
            macroNoise.setUnchecked(i, rng.nextFloat() * 2.0f - 1.0f);

        const float baseR = 44.0f;
        const float baseG = 42.0f;
        const float baseB = 39.0f;

        for (int y = 0; y < h; ++y)
        {
            uint8_t* row = data.getLinePointer(y);
            int gy = y / 3;
            float fy = (y % 3) / 3.0f;

            for (int x = 0; x < w; ++x)
            {
                int gx = x / 3;
                float fx = (x % 3) / 3.0f;

                float n00 = macroNoise.getUnchecked(gy * gridW + gx);
                float n10 = macroNoise.getUnchecked(gy * gridW + gx + 1);
                float n01 = macroNoise.getUnchecked((gy + 1) * gridW + gx);
                float n11 = macroNoise.getUnchecked((gy + 1) * gridW + gx + 1);

                float nx0 = n00 + (n10 - n00) * fx;
                float nx1 = n01 + (n11 - n01) * fx;
                float pebble = nx0 + (nx1 - nx0) * fy;

                float bumpSlope = (n00 - n11) * 3.8f;
                float fineGrain = (rng.nextFloat() - 0.5f) * 3.2f;
                float delta = pebble * 3.2f + bumpSlope + fineGrain;

                uint8_t r = (uint8_t)juce::jlimit(0, 255, int(baseR + delta));
                uint8_t g = (uint8_t)juce::jlimit(0, 255, int(baseG + delta));
                uint8_t b = (uint8_t)juce::jlimit(0, 255, int(baseB + delta * 0.95f));

                juce::PixelRGB* px = reinterpret_cast<juce::PixelRGB*>(row + x * data.pixelStride);
                px->setARGB(255, r, g, b);
            }
        }
    }

    void ensureScrewCapImage(int diameter)
    {
        if (cachedScrewCap.isValid() && cachedScrewDiameter == diameter)
            return;

        cachedScrewDiameter = diameter;
        cachedScrewCap = juce::Image(juce::Image::ARGB, diameter, diameter, true);
        juce::Image::BitmapData data(cachedScrewCap, juce::Image::BitmapData::writeOnly);

        float center = (diameter - 1) * 0.5f;
        float maxR = diameter * 0.5f;
        const float lightAngle = -2.356194f;
        const bool isBuchla = (currentTheme == SynthTheme::Buchla);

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
                    float lobe1 = std::cos(angle - lightAngle);
                    float lobe2 = std::cos((angle - lightAngle) * 2.0f);
                    float conic = (isBuchla ? 0.56f : 0.52f) + 0.28f * lobe1 + 0.16f * lobe2;

                    float lathe = std::sin(dist * 2.6f) * 0.035f;
                    float dome = 1.0f - 0.20f * std::pow(dist / maxR, 2.0f);

                    float lum = juce::jlimit(isBuchla ? 0.22f : 0.12f, 0.96f, (conic + lathe) * dome);
                    uint8_t r = (uint8_t)juce::jlimit(0, 255, int(lum * 232.0f));
                    uint8_t g = (uint8_t)juce::jlimit(0, 255, int(lum * 228.0f));
                    uint8_t b = (uint8_t)juce::jlimit(0, 255, int(lum * 220.0f));

                    float edgeAA = juce::jlimit(0.0f, 1.0f, (maxR - dist) * 1.5f);
                    uint8_t alpha = (uint8_t)(edgeAA * 255.0f);

                    juce::PixelARGB* px = reinterpret_cast<juce::PixelARGB*>(row + x * data.pixelStride);
                    px->setARGB(alpha, r, g, b);
                }
            }
        }
    }

    void drawScrew(juce::Graphics& g, float cx, float cy, float r, float slotAngleRad)
    {
        auto screwBounds = juce::Rectangle<float>(cx - r, cy - r, r * 2.0f, r * 2.0f);
        const bool isBuchla = (currentTheme == SynthTheme::Buchla);

        if (isBuchla)
        {
            juce::DropShadow screwCast(juce::Colours::black.withAlpha(0.45f), 4, { 2, 2 });
            juce::Path p;
            p.addEllipse(screwBounds);
            screwCast.drawForPath(g, p);

            g.setColour(juce::Colour(0xff3d3b36).withAlpha(0.85f));
            g.fillEllipse(screwBounds.expanded(0.75f).translated(0.25f, 0.45f));
        }
        else
        {
            g.setColour(juce::Colours::black.withAlpha(0.88f));
            g.fillEllipse(screwBounds.expanded(1.1f).translated(0.4f, 0.7f));
        }

        int imgDiam = juce::jmax(12, int(std::ceil(r * 4.0f)));
        ensureScrewCapImage(imgDiam);
        g.drawImage(cachedScrewCap, screwBounds, juce::RectanglePlacement::stretchToFit);

        juce::Path rimArc;
        rimArc.addCentredArc(cx, cy, r - 0.35f, r - 0.35f, 0.0f,
            juce::degreesToRadians(-155.0f), juce::degreesToRadians(-25.0f), true);
        g.setColour(juce::Colour(0xfffaf8f2).withAlpha(isBuchla ? 0.85f : 0.70f));
        g.strokePath(rimArc, juce::PathStrokeType(0.75f));

        g.saveState();
        g.addTransform(juce::AffineTransform::rotation(slotAngleRad, cx, cy));

        float slotLen = r * 1.18f;
        float slotThick = 1.45f;

        g.setColour(juce::Colour(0xffe6e3dc).withAlpha(0.50f));
        g.fillRect(cx - slotLen * 0.5f, cy - slotThick * 0.5f + 0.5f, slotLen, slotThick);
        g.fillRect(cx - slotThick * 0.5f + 0.5f, cy - slotLen * 0.5f, slotThick, slotLen);

        g.setColour(juce::Colour(0xff141312));
        g.fillRect(cx - slotLen * 0.5f, cy - slotThick * 0.5f, slotLen, slotThick);
        g.fillRect(cx - slotThick * 0.5f, cy - slotLen * 0.5f, slotThick, slotLen);

        g.restoreState();
    }

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SynthModulePanel)
};
