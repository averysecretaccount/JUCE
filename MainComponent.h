#pragma once
#include <JuceHeader.h>

class MainComponent : public juce::AudioProcessorEditor
{
public:
    MainComponent() : AudioProcessorEditor(nullptr) 
    {
        // Apply the custom Grey/Rounded LookAndFeel
        setLookAndFeel(&lookAndFeel);

        // UI Elements
        searchLabel.setText("Search Song...", juce::dontSendNotification);
        addAndMakeVisible(searchLabel);

        searchBox.setPlaceholderText("Enter YouTube URL or Song Title...");
        searchBox.setFont(juce::Font(14.0f));
        addAndMakeVisible(searchBox);

        downloadBtn.setButtonText("Download Stems");
        downloadBtn.onClick = [this] { triggerDownload(); };
        addAndMakeVisible(downloadBtn);

        statusLabel.setText("Ready", juce::dontSendNotification);
        addAndMakeVisible(statusLabel);

        // Layout constraints
        searchLabel.setBounds(20, 20, 100, 20);
        searchBox.setBounds(20, 45, 300, 30);
        downloadBtn.setBounds(20, 85, 100, 30);
        statusLabel.setBounds(20, 125, 300, 20);

        setSize(400, 200);
    }

    ~MainComponent()
    {
        setLookAndFeel(nullptr);
    }

    void paint(juce::Graphics& g) override
    {
        // Dark Grey Background
        g.fillAll(juce::Colour(0x1E1E1E));
        
        // Optional: Add a subtle border
        g.setColour(juce::Colour(0x333333));
        g.drawRect(getLocalBounds().reduced(1), 1);
    }

private:
    juce::TextButton downloadBtn;
    juce::Label searchLabel;
    juce::Label statusLabel;
    juce::TextEditor searchBox;
    GreyRoundedUI lookAndFeel;

    void triggerDownload()
    {
        statusLabel.setText("Downloading...", juce::dontSendNotification);
        // Logic to call YtDownloader would go here
        jassertfalse; // Placeholder for actual logic
    }

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};