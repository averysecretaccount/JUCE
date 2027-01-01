#include "MainComponent.h"

MainComponent::MainComponent(juce::AudioProcessor& processor)
    : juce::AudioProcessorEditor(&processor)
{
    setLookAndFeel(&lookAndFeel);

    searchLabel.setText("Search Song...", juce::dontSendNotification);
    searchLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(searchLabel);

    searchBox.setTextToShowWhenEmpty("Enter YouTube URL or Song Title...", juce::Colours::grey);
    searchBox.setFont(juce::Font(14.0f));
    addAndMakeVisible(searchBox);

    downloadButton.onClick = [this] { triggerDownload(); };
    addAndMakeVisible(downloadButton);

    statusLabel.setText("Ready", juce::dontSendNotification);
    statusLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(statusLabel);

    setSize(400, 200);
}

MainComponent::~MainComponent()
{
    setLookAndFeel(nullptr);
}

void MainComponent::paint(juce::Graphics& graphics)
{
    graphics.fillAll(juce::Colour(0xff1e1e1e));
    graphics.setColour(juce::Colour(0xff333333));
    graphics.drawRect(getLocalBounds().reduced(1), 1);
}

void MainComponent::resized()
{
    auto area = getLocalBounds().reduced(20);
    searchLabel.setBounds(area.removeFromTop(20));
    area.removeFromTop(5);
    searchBox.setBounds(area.removeFromTop(30));
    area.removeFromTop(10);
    downloadButton.setBounds(area.removeFromTop(32).removeFromLeft(140));
    area.removeFromTop(8);
    statusLabel.setBounds(area.removeFromTop(22));
}

void MainComponent::triggerDownload()
{
    const auto query = searchBox.getText().trim();
    if (query.isEmpty())
    {
        statusLabel.setText("Enter a URL or song title first.", juce::dontSendNotification);
        return;
    }

    statusLabel.setText("Stem extraction is not implemented yet.", juce::dontSendNotification);
}
