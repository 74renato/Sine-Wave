#pragma once
#include <JuceHeader.h>
#include <cmath>
#include "SynthTheme.h"

class MoogToggleSwitch : public juce::Component
{
public:
    enum class SwitchMode
    {
        TwoWay,     // 2 posizioni: UP (1) / DOWN (0)
        ThreeWay    // 3 posizioni: UP (2) / MID (1) / DOWN (0)
    };

    enum class SwitchSize
    {
        Small,
        Medium,
        Large
    };

    MoogToggleSwitch(SwitchMode mode = SwitchMode::TwoWay,
        const juce::String& labelTop = "ON",
        const juce::String& labelBottom = "OFF",
        const juce::String& labelMid = "",
        SwitchSize sizePreset = SwitchSize::Medium,
        SynthTheme initialTheme = SynthTheme::Moog)
        : switchMode(mode),
        topText(labelTop),
        bottomText(labelBottom),
        midText(labelMid),
        preset(sizePreset),
        currentTheme(initialTheme)
    {
        currentPosition = (switchMode == SwitchMode::ThreeWay) ? 2 : 1;
        setRepaintsOnMouseActivity(true);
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

    int getPosition() const { return currentPosition; }
    bool isOn() const { return currentPosition > 0; }

    void setPosition(int newPos, juce::NotificationType notification = juce::sendNotification)
    {
        int maxPos = (switchMode == SwitchMode::ThreeWay) ? 2 : 1;
        int clamped = juce::jlimit(0, maxPos, newPos);
        if (currentPosition != clamped)
        {
            currentPosition = clamped;
            repaint();
            if (notification != juce::dontSendNotification && onStateChange)
                onStateChange(currentPosition);
        }
    }

    std::function<void(int)> onStateChange;

    juce::Point<int> getPreferredSize() const
    {
        switch (preset)
        {
        case SwitchSize::Small:  return { 76, 106 };
        case SwitchSize::Large:  return { 108, 148 };
        case SwitchSize::Medium:
        default:                  return { 92, 126 };
        }
    }

    void mouseDown(const juce::MouseEvent&) override
    {
        if (switchMode == SwitchMode::TwoWay)
            setPosition(currentPosition == 0 ? 1 : 0);
        else
            setPosition((currentPosition == 0) ? 2 : (currentPosition - 1));
    }

    void paint(juce::Graphics& g) override
    {
        auto pref = getPreferredSize();
        int activeW = juce::jmin(getWidth(), pref.x);
        int activeH = juce::jmin(getHeight(), pref.y);
        auto bounds = getLocalBounds().withSizeKeepingCentre(activeW, activeH).toFloat();

        ensureMetalGrainImage();

        const bool isBuchla = (currentTheme == SynthTheme::Buchla);
        auto textColour = isBuchla ? juce::Colour(0xff1a1918) : juce::Colour(0xffe6e1d6);
        g.setFont(juce::FontOptions(12.5f, juce::Font::bold));

        float labelH = 18.0f;
        auto topLabelArea = bounds.removeFromTop(labelH);
        auto bottomLabelArea = bounds.removeFromBottom(labelH);

        if (topText.isNotEmpty())
        {
            g.setColour(textColour);
            g.drawText(topText, topLabelArea.toNearestInt(), juce::Justification::centredTop, false);
        }
        if (bottomText.isNotEmpty())
        {
            g.setColour(textColour);
            g.drawText(bottomText, bottomLabelArea.toNearestInt(), juce::Justification::centredBottom, false);
        }

        bounds.reduce(0.0f, 3.0f);
        auto center = bounds.getCentre();
        float baseR = juce::jmin(bounds.getWidth(), bounds.getHeight()) * 0.39f;

        if (midText.isNotEmpty())
        {
            g.setColour(textColour);
            g.drawText(midText, int(center.x - baseR - 26.0f), int(center.y - 8.0f), 22, 16, juce::Justification::centredRight, false);
        }

        if (isBuchla)
        {
            paintBuchlaSwitch(g, center, baseR);
            return;
        }
        // LIVELLO 1: RONDELLA DI RIALZO DAL PANNELLO (OCCLUSIONE + BASE SPAZZOLATA + RIM LIGHT)
        {
            juce::DropShadow padShadow(juce::Colours::black.withAlpha(0.90f), 6, { 2, 3 });
            juce::Path padPath;
            padPath.addEllipse(center.x - baseR, center.y - baseR, baseR * 2.0f, baseR * 2.0f);
            padShadow.drawForPath(g, padPath);

            g.setColour(juce::Colours::black.withAlpha(0.85f));
            g.drawEllipse(center.x - baseR - 0.5f, center.y - baseR - 0.5f, (baseR + 0.5f) * 2.0f, (baseR + 0.5f) * 2.0f, 1.0f);

            g.saveState();
            g.reduceClipRegion(padPath);

            juce::ColourGradient padGrad(juce::Colour(0xff2c2a28), center.x - baseR * 0.6f, center.y - baseR * 0.6f,
                juce::Colour(0xff121110), center.x + baseR * 0.7f, center.y + baseR * 0.7f, false);
            g.setGradientFill(padGrad);
            g.fillPath(padPath);

            if (cachedMetalGrain.isValid())
            {
                g.setTiledImageFill(cachedMetalGrain, int(center.x - baseR), int(center.y - baseR), 0.03f);
                g.fillPath(padPath);
            }
            g.restoreState();

            juce::ColourGradient padRim(juce::Colour(0xff5e5b56).withAlpha(0.65f), center.x - baseR, center.y - baseR,
                juce::Colour(0xff141312).withAlpha(0.70f), center.x + baseR, center.y + baseR, false);
            g.setGradientFill(padRim);
            g.drawEllipse(center.x - baseR + 0.5f, center.y - baseR + 0.5f, (baseR - 0.5f) * 2.0f, (baseR - 0.5f) * 2.0f, 0.9f);
        }

        // LIVELLO 2: DADO ESAGONALE CROMATO CHIARO (3 LIVELLI PBR)
        float hexOuterR = baseR * 0.86f;
        float hexInnerR = baseR * 0.70f;
        juce::Point<float> outerPts[6], innerPts[6];

        for (int i = 0; i < 6; ++i)
        {
            float angle = juce::MathConstants<float>::pi * (i / 3.0f - 0.5f);
            outerPts[i] = { center.x + std::cos(angle) * hexOuterR, center.y + std::sin(angle) * hexOuterR };
            innerPts[i] = { center.x + std::cos(angle) * hexInnerR, center.y + std::sin(angle) * hexInnerR };
        }

        juce::Path fullHex;
        fullHex.startNewSubPath(outerPts[0]);
        for (int i = 1; i < 6; ++i) fullHex.lineTo(outerPts[i]);
        fullHex.closeSubPath();

        {
            juce::DropShadow hexShadow(juce::Colours::black.withAlpha(0.95f), 4, { 1, 2 });
            hexShadow.drawForPath(g, fullHex);

            g.setColour(juce::Colours::black.withAlpha(0.80f));
            g.strokePath(fullHex, juce::PathStrokeType(1.1f));
        }

        const juce::Colour facetColours[6] = {
            juce::Colour(0xffd6d3cc),
            juce::Colour(0xff6b6863),
            juce::Colour(0xff3d3b38),
            juce::Colour(0xff87847e),
            juce::Colour(0xffd9d6cf),
            juce::Colour(0xfffaf8f2)
        };

        for (int i = 0; i < 6; ++i)
        {
            int next = (i + 1) % 6;
            juce::Path facet;
            facet.startNewSubPath(outerPts[i]);
            facet.lineTo(outerPts[next]);
            facet.lineTo(innerPts[next]);
            facet.lineTo(innerPts[i]);
            facet.closeSubPath();

            g.setColour(facetColours[i]);
            g.fillPath(facet);

            g.setColour(juce::Colour(0xff242321).withAlpha(0.55f));
            g.drawLine(outerPts[i].x, outerPts[i].y, innerPts[i].x, innerPts[i].y, 0.8f);
        }

        {
            juce::Path topHex;
            topHex.startNewSubPath(innerPts[0]);
            for (int i = 1; i < 6; ++i) topHex.lineTo(innerPts[i]);
            topHex.closeSubPath();

            g.saveState();
            g.reduceClipRegion(topHex);

            juce::ColourGradient topGrad(juce::Colour(0xfff0ede6), center.x - hexInnerR * 0.8f, center.y - hexInnerR * 0.8f,
                juce::Colour(0xff8a8781), center.x + hexInnerR * 0.8f, center.y + hexInnerR * 0.8f, false);
            g.setGradientFill(topGrad);
            g.fillPath(topHex);

            if (cachedMetalGrain.isValid())
            {
                g.setTiledImageFill(cachedMetalGrain, int(center.x - hexInnerR), int(center.y - hexInnerR), 0.025f);
                g.fillPath(topHex);
            }
            g.restoreState();

            juce::ColourGradient hexRim(juce::Colour(0xffffffff).withAlpha(0.65f), center.x - hexInnerR, center.y - hexInnerR,
                juce::Colour(0xff42403d).withAlpha(0.55f), center.x + hexInnerR, center.y + hexInnerR, false);
            g.setGradientFill(hexRim);
            g.strokePath(topHex, juce::PathStrokeType(0.75f));
        }

        // LIVELLO 3: CILINDRO CIRCOLARE SCURO (OCCLUSIONE + METALLO TORNITO CONICO + RIM LIGHT)
        float darkBushingR = hexInnerR * 0.86f;
        {
            g.setColour(juce::Colours::black.withAlpha(0.88f));
            g.fillEllipse(center.x - darkBushingR - 0.8f, center.y - darkBushingR - 0.8f,
                (darkBushingR + 0.8f) * 2.0f, (darkBushingR + 0.8f) * 2.0f);

            int bushImgSize = juce::jmax(24, int(std::ceil(darkBushingR * 4.0f)));
            ensureDarkBushingImage(bushImgSize);
            auto bushBounds = juce::Rectangle<float>(center.x - darkBushingR, center.y - darkBushingR,
                darkBushingR * 2.0f, darkBushingR * 2.0f);
            g.drawImage(cachedDarkBushing, bushBounds, juce::RectanglePlacement::stretchToFit);

            juce::ColourGradient bushRim(juce::Colour(0xff9e9b93).withAlpha(0.55f), center.x - darkBushingR, center.y - darkBushingR,
                juce::Colour(0xff1a1918).withAlpha(0.60f), center.x + darkBushingR, center.y + darkBushingR, false);
            g.setGradientFill(bushRim);
            g.drawEllipse(bushBounds.reduced(0.4f), 0.75f);
        }

        // LIVELLO 4: ANELLO TRIDIMENSIONALE + SFERA + LEVA CROMATA MOOG
        float ringOuterR = darkBushingR * 0.78f;
        float ringInnerR = ringOuterR * 0.68f;
        {
            juce::ColourGradient ringGrad(juce::Colour(0xfffaf8f2), center.x - ringOuterR * 0.7f, center.y - ringOuterR * 0.7f,
                juce::Colour(0xff383633), center.x + ringOuterR * 0.7f, center.y + ringOuterR * 0.7f, false);
            ringGrad.addColour(0.45, juce::Colour(0xffcfccc4));
            ringGrad.addColour(0.75, juce::Colour(0xff787570));
            g.setGradientFill(ringGrad);
            g.fillEllipse(center.x - ringOuterR, center.y - ringOuterR, ringOuterR * 2.0f, ringOuterR * 2.0f);

            g.setColour(juce::Colour(0xffffffff).withAlpha(0.45f));
            g.drawEllipse(center.x - ringOuterR + 0.35f, center.y - ringOuterR + 0.35f,
                (ringOuterR - 0.35f) * 2.0f, (ringOuterR - 0.35f) * 2.0f, 0.65f);

            juce::ColourGradient innerWallGrad(juce::Colour(0xff080807), center.x - ringInnerR * 0.6f, center.y - ringInnerR * 0.6f,
                juce::Colour(0xff3b3936), center.x + ringInnerR * 0.7f, center.y + ringInnerR * 0.7f, false);
            g.setGradientFill(innerWallGrad);
            g.fillEllipse(center.x - ringInnerR, center.y - ringInnerR, ringInnerR * 2.0f, ringInnerR * 2.0f);

            float pitR = ringInnerR * 0.82f;
            g.setColour(juce::Colour(0xff050505));
            g.fillEllipse(center.x - pitR, center.y - pitR, pitR * 2.0f, pitR * 2.0f);
        }

        float sphereR = ringInnerR * 0.76f;
        {
            juce::ColourGradient sphereGrad(juce::Colour(0xffffffff), center.x - sphereR * 0.45f, center.y - sphereR * 0.45f,
                juce::Colour(0xff141312), center.x + sphereR * 0.65f, center.y + sphereR * 0.65f, true);
            sphereGrad.addColour(0.35, juce::Colour(0xffd6d3cc));
            sphereGrad.addColour(0.70, juce::Colour(0xff4a4844));
            g.setGradientFill(sphereGrad);
            g.fillEllipse(center.x - sphereR, center.y - sphereR, sphereR * 2.0f, sphereR * 2.0f);

            g.setColour(juce::Colour(0xff0d0c0b).withAlpha(0.8f));
            g.drawEllipse(center.x - sphereR, center.y - sphereR, sphereR * 2.0f, sphereR * 2.0f, 0.75f);
        }

        drawChromeLever(g, center, baseR * 0.94f, sphereR * 0.72f, sphereR * 1.12f, false);
    }
private:
    SwitchMode switchMode;
    juce::String topText;
    juce::String bottomText;
    juce::String midText;
    SwitchSize preset;
    SynthTheme currentTheme = SynthTheme::Moog;
    int currentPosition = 1;

    juce::Image cachedMetalGrain;
    juce::Image cachedDarkBushing;
    int cachedBushingDiameter = 0;

    void paintBuchlaSwitch(juce::Graphics& g, juce::Point<float> center, float baseR)
    {
        // 1. RONDELLA METALLICA ZIGRINATA (KNURLED WASHER) CALIBRATA SU ALLUMINIO CHIARO
        float washerR = baseR * 0.96f;
        {
            juce::DropShadow washerShadow(juce::Colours::black.withAlpha(0.55f), 5, { 2, 3 });
            juce::Path washerPath;
            washerPath.addEllipse(center.x - washerR, center.y - washerR, washerR * 2.0f, washerR * 2.0f);
            washerShadow.drawForPath(g, washerPath);

            g.setColour(juce::Colour(0xff1f1e1c).withAlpha(0.85f));
            g.drawEllipse(center.x - washerR - 0.5f, center.y - washerR - 0.5f,
                (washerR + 0.5f) * 2.0f, (washerR + 0.5f) * 2.0f, 0.95f);

            g.saveState();
            g.reduceClipRegion(washerPath);

            juce::ColourGradient washerGrad(
                juce::Colour(0xfff5f3ed), center.x - washerR * 0.7f, center.y - washerR * 0.7f,
                juce::Colour(0xff52504b), center.x + washerR * 0.7f, center.y + washerR * 0.7f, false);
            washerGrad.addColour(0.45, juce::Colour(0xffc9c6be));
            washerGrad.addColour(0.80, juce::Colour(0xff7d7a73));
            g.setGradientFill(washerGrad);
            g.fillPath(washerPath);

            // Zigrinatura radiale fine con strokePath sub-pixel
            juce::Path washerTeeth;
            const int numTeeth = 36;
            for (int i = 0; i < numTeeth; ++i)
            {
                float a = (float(i) / float(numTeeth)) * juce::MathConstants<float>::twoPi;
                float r1 = washerR * 0.76f;
                float r2 = washerR;
                washerTeeth.startNewSubPath(center.x + std::cos(a) * r1, center.y + std::sin(a) * r1);
                washerTeeth.lineTo(center.x + std::cos(a) * r2, center.y + std::sin(a) * r2);
            }
            g.setColour(juce::Colour(0xff292825).withAlpha(0.34f));
            g.strokePath(washerTeeth, juce::PathStrokeType(0.75f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
            g.restoreState();



            juce::ColourGradient washerRim(
                juce::Colour(0xffffffff).withAlpha(0.85f), center.x - washerR, center.y - washerR,
                juce::Colour(0xff383632).withAlpha(0.80f), center.x + washerR, center.y + washerR, false);
            g.setGradientFill(washerRim);
            g.drawEllipse(center.x - washerR + 0.4f, center.y - washerR + 0.4f,
                (washerR - 0.4f) * 2.0f, (washerR - 0.4f) * 2.0f, 0.85f);
        }

        // 2. DADO ESAGONALE CROMATO
        float hexOuterR = washerR * 0.80f;
        float hexInnerR = washerR * 0.64f;
        juce::Point<float> outerPts[6], innerPts[6];

        for (int i = 0; i < 6; ++i)
        {
            float angle = juce::MathConstants<float>::pi * (i / 3.0f - 0.5f);
            outerPts[i] = { center.x + std::cos(angle) * hexOuterR, center.y + std::sin(angle) * hexOuterR };
            innerPts[i] = { center.x + std::cos(angle) * hexInnerR, center.y + std::sin(angle) * hexInnerR };
        }

        juce::Path fullHex;
        fullHex.startNewSubPath(outerPts[0]);
        for (int i = 1; i < 6; ++i) fullHex.lineTo(outerPts[i]);
        fullHex.closeSubPath();

        {
            juce::DropShadow hexShadow(juce::Colours::black.withAlpha(0.75f), 4, { 1, 2 });
            hexShadow.drawForPath(g, fullHex);

            g.setColour(juce::Colour(0xff1f1e1c).withAlpha(0.85f));
            g.strokePath(fullHex, juce::PathStrokeType(1.0f));
        }

        const juce::Colour facetColours[6] = {
            juce::Colour(0xffdedbd4),
            juce::Colour(0xff73706a),
            juce::Colour(0xff42403c),
            juce::Colour(0xff918e87),
            juce::Colour(0xffe3e0d8),
            juce::Colour(0xffffffff)
        };

        for (int i = 0; i < 6; ++i)
        {
            int next = (i + 1) % 6;
            juce::Path facet;
            facet.startNewSubPath(outerPts[i]);
            facet.lineTo(outerPts[next]);
            facet.lineTo(innerPts[next]);
            facet.lineTo(innerPts[i]);
            facet.closeSubPath();

            g.setColour(facetColours[i]);
            g.fillPath(facet);

            g.setColour(juce::Colour(0xff292825).withAlpha(0.50f));
            g.drawLine(outerPts[i].x, outerPts[i].y, innerPts[i].x, innerPts[i].y, 0.75f);
        }

        {
            juce::Path topHex;
            topHex.startNewSubPath(innerPts[0]);
            for (int i = 1; i < 6; ++i) topHex.lineTo(innerPts[i]);
            topHex.closeSubPath();

            juce::ColourGradient topGrad(
                juce::Colour(0xfffaf8f2), center.x - hexInnerR * 0.8f, center.y - hexInnerR * 0.8f,
                juce::Colour(0xff94918a), center.x + hexInnerR * 0.8f, center.y + hexInnerR * 0.8f, false);
            g.setGradientFill(topGrad);
            g.fillPath(topHex);
        }

        // 3. BOCCOLA FILETTATA + SFERA SNODO + LEVETTA SOTTILE (SLENDER BAT-HANDLE)
        float bushingR = hexInnerR * 0.78f;
        {
            juce::ColourGradient bushGrad(
                juce::Colour(0xffe6e3dc), center.x - bushingR * 0.7f, center.y - bushingR * 0.7f,
                juce::Colour(0xff42403c), center.x + bushingR * 0.7f, center.y + bushingR * 0.7f, false);
            g.setGradientFill(bushGrad);
            g.fillEllipse(center.x - bushingR, center.y - bushingR, bushingR * 2.0f, bushingR * 2.0f);

            float pitR = bushingR * 0.46f;
            g.setColour(juce::Colour(0xff171615));
            g.fillEllipse(center.x - pitR, center.y - pitR, pitR * 2.0f, pitR * 2.0f);

            float pivotR = pitR * 0.78f;
            juce::ColourGradient pivotGrad(
                juce::Colour(0xffffffff), center.x - pivotR * 0.4f, center.y - pivotR * 0.4f,
                juce::Colour(0xff292826), center.x + pivotR * 0.6f, center.y + pivotR * 0.6f, true);
            g.setGradientFill(pivotGrad);
            g.fillEllipse(center.x - pivotR, center.y - pivotR, pivotR * 2.0f, pivotR * 2.0f);
        }

        float slenderBaseR = bushingR * 0.24f;
        float slenderTipR = bushingR * 0.38f;
        drawChromeLever(g, center, baseR * 0.94f, slenderBaseR, slenderTipR, true);

    }
    void drawChromeLever(juce::Graphics& g, juce::Point<float> center,
        float leverLength, float baseShaftR, float tipBallR, bool isBuchla)
    {
        float dirY = 0.0f;
        if (switchMode == SwitchMode::TwoWay)
            dirY = (currentPosition == 1) ? -1.0f : 1.0f;
        else
            dirY = (currentPosition == 2) ? -1.0f : (currentPosition == 1 ? 0.0f : 1.0f);

        if (std::abs(dirY) < 0.01f)
        {
            float midR = tipBallR * 1.18f;
            g.setColour(juce::Colours::black.withAlpha(isBuchla ? 0.65f : 0.90f));
            g.fillEllipse(center.x - midR + 2.5f, center.y - midR + 3.5f, midR * 2.0f, midR * 2.0f);

            juce::ColourGradient ballGrad(juce::Colour(0xffffffff), center.x - midR * 0.35f, center.y - midR * 0.35f,
                juce::Colour(0xff141312), center.x + midR * 0.75f, center.y + midR * 0.75f, true);
            ballGrad.addColour(0.42, juce::Colour(0xffcfccc4));
            ballGrad.addColour(0.72, juce::Colour(0xff2e2c29));
            g.setGradientFill(ballGrad);
            g.fillEllipse(center.x - midR, center.y - midR, midR * 2.0f, midR * 2.0f);

            g.setColour(juce::Colour(0xfff5f3ed).withAlpha(0.50f));
            g.drawEllipse(center.x - midR + 0.4f, center.y - midR + 0.4f, (midR - 0.4f) * 2.0f, (midR - 0.4f) * 2.0f, 0.75f);
            return;
        }

        float tipX = center.x;
        float tipY = center.y + dirY * leverLength;

        juce::Path shaftTrapezoid;
        shaftTrapezoid.startNewSubPath(center.x - baseShaftR, center.y);
        shaftTrapezoid.lineTo(tipX - tipBallR, tipY);
        shaftTrapezoid.lineTo(tipX + tipBallR, tipY);
        shaftTrapezoid.lineTo(center.x + baseShaftR, center.y);
        shaftTrapezoid.closeSubPath();

        juce::Path fullLever;
        fullLever.addPath(shaftTrapezoid);
        fullLever.addEllipse(center.x - baseShaftR, center.y - baseShaftR, baseShaftR * 2.0f, baseShaftR * 2.0f);
        fullLever.addEllipse(tipX - tipBallR, tipY - tipBallR, tipBallR * 2.0f, tipBallR * 2.0f);

        {
            juce::DropShadow contactShadow(juce::Colours::black.withAlpha(isBuchla ? 0.65f : 0.95f), 3, { 2, 2 });
            contactShadow.drawForPath(g, fullLever);

            juce::DropShadow castShadow(juce::Colours::black.withAlpha(isBuchla ? 0.45f : 0.70f), 6, { 5, dirY < 0 ? 4 : 5 });
            castShadow.drawForPath(g, fullLever);
        }

        juce::ColourGradient chromeGrad(juce::Colour(0xff474541), center.x - tipBallR, center.y,
            juce::Colour(0xff383633), center.x + tipBallR, center.y, false);
        chromeGrad.addColour(0.24, juce::Colour(0xffffffff));
        chromeGrad.addColour(0.48, juce::Colour(0xffb8b5ae));
        chromeGrad.addColour(0.74, juce::Colour(0xff141312));
        chromeGrad.addColour(0.93, juce::Colour(0xffe6e3dc));
        g.setGradientFill(chromeGrad);

        g.fillEllipse(center.x - baseShaftR, center.y - baseShaftR, baseShaftR * 2.0f, baseShaftR * 2.0f);
        g.fillPath(shaftTrapezoid);
        g.fillEllipse(tipX - tipBallR, tipY - tipBallR, tipBallR * 2.0f, tipBallR * 2.0f);

        g.setColour(juce::Colour(0xffffffff).withAlpha(0.55f));
        g.drawLine(center.x - baseShaftR + 0.45f, center.y, tipX - tipBallR + 0.45f, tipY, 0.75f);

        g.saveState();
        juce::Path tipClip;
        tipClip.addEllipse(tipX - tipBallR, tipY - tipBallR, tipBallR * 2.0f, tipBallR * 2.0f);
        g.reduceClipRegion(tipClip);

        juce::ColourGradient horizonGrad(juce::Colour(0xff1f1e1c), tipX, tipY - tipBallR,
            juce::Colour(0xff242321), tipX, tipY + tipBallR, false);
        horizonGrad.addColour(0.32, juce::Colour(0xffffffff));
        horizonGrad.addColour(0.55, juce::Colour(0xffb5b2ab));
        horizonGrad.addColour(0.76, juce::Colour(0xff121110));
        horizonGrad.addColour(0.92, juce::Colour(0xffe6e3dc));
        g.setGradientFill(horizonGrad);
        g.fillEllipse(tipX - tipBallR, tipY - tipBallR, tipBallR * 2.0f, tipBallR * 2.0f);

        juce::ColourGradient specDot(juce::Colour(0xffffffff),
            tipX - tipBallR * 0.35f, tipY - tipBallR * 0.35f,
            juce::Colours::transparentWhite,
            tipX + tipBallR * 0.30f, tipY + tipBallR * 0.30f, true);
        g.setGradientFill(specDot);
        g.fillEllipse(tipX - tipBallR, tipY - tipBallR, tipBallR * 2.0f, tipBallR * 2.0f);
        g.restoreState();

        g.setColour(juce::Colour(0xff121110).withAlpha(0.85f));
        g.drawEllipse(tipX - tipBallR, tipY - tipBallR, tipBallR * 2.0f, tipBallR * 2.0f, 0.75f);
    }

    void ensureMetalGrainImage()
    {
        if (cachedMetalGrain.isValid())
            return;

        const int size = 64;
        cachedMetalGrain = juce::Image(juce::Image::ARGB, size, size, true);
        juce::Image::BitmapData data(cachedMetalGrain, juce::Image::BitmapData::writeOnly);

        juce::Random rng(505);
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

    void ensureDarkBushingImage(int diameter)
    {
        if (cachedDarkBushing.isValid() && cachedBushingDiameter == diameter)
            return;

        cachedBushingDiameter = diameter;
        cachedDarkBushing = juce::Image(juce::Image::ARGB, diameter, diameter, true);
        juce::Image::BitmapData data(cachedDarkBushing, juce::Image::BitmapData::writeOnly);

        float center = (diameter - 1) * 0.5f;
        float maxR = diameter * 0.5f;
        const float lightAngle = -2.356194f;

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

                    float conic = 0.22f + 0.14f * (0.5f + 0.5f * std::cos(relAngle * 2.0f))
                        + 0.08f * (0.5f + 0.5f * std::cos(relAngle));
                    float lathe = std::sin(dist * 1.8f) * 0.012f;
                    float lum = juce::jlimit(0.10f, 0.45f, conic + lathe);

                    uint8_t r = (uint8_t)(lum * 220.0f);
                    uint8_t g = (uint8_t)(lum * 216.0f);
                    uint8_t b = (uint8_t)(lum * 210.0f);

                    float edgeAA = juce::jlimit(0.0f, 1.0f, (maxR - dist) * 1.5f);
                    juce::PixelARGB* px = reinterpret_cast<juce::PixelARGB*>(row + x * data.pixelStride);
                    px->setARGB((uint8_t)(edgeAA * 255.0f), r, g, b);
                }
            }
        }
    }

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MoogToggleSwitch)
};
