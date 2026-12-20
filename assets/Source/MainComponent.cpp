#include "MainComponent.h"

MainComponent::MainComponent()
{
    themeLabel.setText("THEME:", juce::dontSendNotification);
    themeLabel.setFont(juce::FontOptions(13.0f, juce::Font::bold));
    themeLabel.setColour(juce::Label::textColourId, juce::Colour(0xffe6e1d6));
    themeLabel.setJustificationType(juce::Justification::centredRight);
    addAndMakeVisible(themeLabel);

    themeSelector.addItem("Moog PBR", 1);
    themeSelector.addItem("Buchla 200 / Music Easel", 2);
    themeSelector.onChange = [this]()
        {
            int id = themeSelector.getSelectedId();
            applyTheme(id == 2 ? SynthTheme::Buchla : SynthTheme::Moog);
        };
    addAndMakeVisible(themeSelector);

    addAndMakeVisible(oscPanel);
    addAndMakeVisible(filterPanel);
    addAndMakeVisible(faderPanel);
    addAndMakeVisible(controlsPanel);

    rangeSelector.setSelectedIndex(2, juce::dontSendNotification); // Posizione "16'"
    rangeSelector.setBuchlaCapColor(BuchlaCapColor::Yellow);
    waveSelector.setBuchlaCapColor(BuchlaCapColor::Blue);
    oscPanel.addControl(rangeSelector);
    oscPanel.addControl(waveSelector);

    cutoffKnob.setBuchlaCapColor(BuchlaCapColor::Red);
    emphasisKnob.setBuchlaCapColor(BuchlaCapColor::Orange);
    filterPanel.addControl(cutoffKnob);
    filterPanel.addControl(emphasisKnob);

    attackFader.getSlider().setValue(7.0, juce::sendNotificationSync);
    decayFader.getSlider().setValue(4.5, juce::sendNotificationSync);
    faderPanel.addControl(attackFader);
    faderPanel.addControl(decayFader);


    controlsPanel.addControl(onOffSwitch);
    controlsPanel.addControl(octaveSwitch);

    orangeButton.setToggleState(true, juce::dontSendNotification);
    orangeButton.setBuchlaColor(BuchlaSwitchColor::Orange);
    controlsPanel.addControl(orangeButton);

    controlsPanel.addControl(amberLed);
    controlsPanel.addControl(redLed);
    controlsPanel.addControl(greenLed);

    // Avvia direttamente con il tema Buchla selezionato per la verifica visiva
    themeSelector.setSelectedId(2, juce::sendNotificationSync);

    setSize(1340, 430);
}

void MainComponent::applyTheme(SynthTheme newTheme)
{
    oscPanel.setTheme(newTheme);
    filterPanel.setTheme(newTheme);
    faderPanel.setTheme(newTheme);
    controlsPanel.setTheme(newTheme);

    rangeSelector.setTheme(newTheme);
    waveSelector.setTheme(newTheme);

    cutoffKnob.setTheme(newTheme);
    emphasisKnob.setTheme(newTheme);

    attackFader.setTheme(newTheme);
    decayFader.setTheme(newTheme);

    onOffSwitch.setTheme(newTheme);
    octaveSwitch.setTheme(newTheme);
    orangeButton.setTheme(newTheme);

    amberLed.setTheme(newTheme);
    redLed.setTheme(newTheme);
    greenLed.setTheme(newTheme);

    repaint();
}

void MainComponent::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff191817));
}

void MainComponent::resized()
{
    auto area = getLocalBounds().reduced(16);

    auto topBar = area.removeFromTop(30);
    themeLabel.setBounds(topBar.removeFromLeft(65));
    topBar.removeFromLeft(6);
    themeSelector.setBounds(topBar.removeFromLeft(220).reduced(0, 2));

    area.removeFromTop(10);

    int panelW = area.getWidth() / 4;

    oscPanel.setBounds(area.removeFromLeft(panelW).reduced(4));
    filterPanel.setBounds(area.removeFromLeft(panelW).reduced(4));
    faderPanel.setBounds(area.removeFromLeft(panelW).reduced(4));
    controlsPanel.setBounds(area.reduced(4));
}
