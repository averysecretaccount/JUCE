#pragma once

#include <JuceHeader.h>
#include "GreyRoundedUI.h"

class MainComponent final : public juce::AudioProcessorEditor
{
public:
    explicit MainComponent(juce::AudioProcessor& processor);
    ~MainComponent() override;

    void paint(juce::Graphics& graphics) override;
    void resized() override;

private:
    void chooseAudioFile();
    void chooseInstallFolder();

    GreyRoundedUI lookAndFeel;
    juce::AudioFormatManager formatManager;
    juce::AudioThumbnailCache thumbnailCache { 5 };
    juce::AudioThumbnail thumbnail;
    std::unique_ptr<juce::FileChooser> fileChooser;
    juce::File installFolder;

    juce::Label titleLabel;
    juce::Label timelineLabel;
    juce::TextButton importButton { "Import Audio" };
    juce::Label audioNameLabel;

    juce::Label libraryLabel;
    juce::Label sizeLabel;
    juce::TextEditor sizeLimitEditor;
    juce::TextButton browseButton { "Browse Free Plugins" };
    juce::Label installPathLabel;
    juce::TextButton choosePathButton { "Choose Install Folder" };
#if JUCE_WEB_BROWSER
    juce::WebBrowserComponent browser;
    bool browserVisible = false;
    bool browserLoaded = false;
#endif

    juce::Label statusLabel;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};
