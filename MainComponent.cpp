#include "MainComponent.h"

MainComponent::MainComponent(juce::AudioProcessor& processor)
    : juce::AudioProcessorEditor(&processor),
      thumbnail(512, formatManager, thumbnailCache)
{
    formatManager.registerBasicFormats();
    setLookAndFeel(&lookAndFeel);

    titleLabel.setText("YT STEM STUDIO", juce::dontSendNotification);
    titleLabel.setFont(juce::Font(20.0f, juce::Font::bold));
    titleLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(titleLabel);

    timelineLabel.setText("AUDIO TIMELINE", juce::dontSendNotification);
    timelineLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(timelineLabel);

    importButton.setButtonText("Import Audio");
    importButton.onClick = [this] { chooseAudioFile(); };
    addAndMakeVisible(importButton);

    audioNameLabel.setText("No audio loaded. Import an audio file to display its real waveform.", juce::dontSendNotification);
    audioNameLabel.setColour(juce::Label::textColourId, juce::Colours::lightgrey);
    addAndMakeVisible(audioNameLabel);

    libraryLabel.setText("FREE PLUGIN LIBRARY", juce::dontSendNotification);
    libraryLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(libraryLabel);

    sizeLabel.setText("Maximum package size (GB):", juce::dontSendNotification);
    sizeLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(sizeLabel);

    sizeLimitEditor.setText("5");
    sizeLimitEditor.setInputRestrictions(6, "0123456789.");
    sizeLimitEditor.setColour(juce::TextEditor::backgroundColourId, juce::Colour(0xff292929));
    sizeLimitEditor.setColour(juce::TextEditor::textColourId, juce::Colours::white);
    addAndMakeVisible(sizeLimitEditor);

    browseButton.setButtonText("Browse Free Plugins");
    browseButton.onClick = [this] {
#if JUCE_WEB_BROWSER
        browserVisible = !browserVisible;
        browser.setVisible(browserVisible);
        if (browserVisible && !browserLoaded) {
            browser.goToURL("https://www.kvraudio.com/plugins");
            browserLoaded = true;
        }
        resized();
#else
        statusLabel.setText("The plugin browser is available in the Windows build.", juce::dontSendNotification);
#endif
    };
    addAndMakeVisible(browseButton);

    installPathLabel.setText("Install folder: not selected", juce::dontSendNotification);
    installPathLabel.setColour(juce::Label::textColourId, juce::Colours::lightgrey);
    addAndMakeVisible(installPathLabel);

    choosePathButton.setButtonText("Choose Install Folder");
    choosePathButton.onClick = [this] { chooseInstallFolder(); };
    addAndMakeVisible(choosePathButton);

    statusLabel.setText("Ready. Audio import displays a real waveform; stem separation and package installation still need their backends.", juce::dontSendNotification);
    statusLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(statusLabel);

#if JUCE_WEB_BROWSER
    browser.setVisible(false);
    addAndMakeVisible(browser);
#endif
    setSize(900, 700);
}

MainComponent::~MainComponent()
{
    setLookAndFeel(nullptr);
}

void MainComponent::paint(juce::Graphics& graphics)
{
    graphics.fillAll(juce::Colour(0xff17191f));
    graphics.setColour(juce::Colour(0xff343944));
    graphics.drawRoundedRectangle(getLocalBounds().toFloat().reduced(1.0f), 8.0f, 1.0f);

    auto waveformArea = getLocalBounds().withTrimmedTop(150).withTrimmedBottom(430).reduced(22);
    graphics.setColour(juce::Colour(0xff252a33));
    graphics.fillRoundedRectangle(waveformArea.toFloat(), 6.0f);
    if (thumbnail.getTotalLength() > 0.0)
    {
        graphics.setColour(juce::Colour(0xff8bd5ca));
        thumbnail.drawChannels(graphics, waveformArea.reduced(8), 0.0, thumbnail.getTotalLength(), 1.0f);
    }
    else
    {
        graphics.setColour(juce::Colours::grey);
        graphics.drawText("Waveform appears here after importing audio", waveformArea, juce::Justification::centred);
    }
}

void MainComponent::resized()
{
    auto area = getLocalBounds().reduced(22);
    titleLabel.setBounds(area.removeFromTop(32));
    area.removeFromTop(10);
    timelineLabel.setBounds(area.removeFromTop(22));
    area.removeFromTop(6);
    importButton.setBounds(area.removeFromTop(30).removeFromLeft(130));
    area.removeFromTop(4);
    audioNameLabel.setBounds(area.removeFromTop(22));
    area.removeFromTop(12);

#if JUCE_WEB_BROWSER
    auto lower = area.removeFromBottom(browserVisible ? 260 : 145);
#else
    auto lower = area.removeFromBottom(145);
#endif
    libraryLabel.setBounds(lower.removeFromTop(22));
    lower.removeFromTop(5);
    auto row = lower.removeFromTop(30);
    sizeLabel.setBounds(row.removeFromLeft(185));
    sizeLimitEditor.setBounds(row.removeFromLeft(70));
    row.removeFromLeft(10);
    browseButton.setBounds(row.removeFromLeft(170));
    lower.removeFromTop(7);
    installPathLabel.setBounds(lower.removeFromTop(22));
    choosePathButton.setBounds(lower.removeFromTop(30).removeFromLeft(190));

#if JUCE_WEB_BROWSER
    if (browserVisible)
        browser.setBounds(lower.withHeight(260));
    else
        browser.setBounds(0, 0, 0, 0);
#endif

    statusLabel.setBounds(area.removeFromBottom(30));
}

void MainComponent::chooseAudioFile()
{
    fileChooser = std::make_unique<juce::FileChooser>(
        "Choose an audio file", juce::File{}, "*.wav;*.mp3;*.aiff;*.flac;*.ogg;*.m4a");
    fileChooser->launchAsync(juce::FileBrowserComponent::openMode
        | juce::FileBrowserComponent::canSelectFiles,
        [safeThis = juce::Component::SafePointer<MainComponent>(this)](const juce::FileChooser& chooser) {
            if (safeThis == nullptr)
                return;
            const auto file = chooser.getResult();
            if (file.existsAsFile() && safeThis->thumbnail.setSource(new juce::FileInputSource(file))) {
                safeThis->audioNameLabel.setText(file.getFileName(), juce::dontSendNotification);
                safeThis->statusLabel.setText("Waveform loaded. Playback and stem separation are not connected yet.", juce::dontSendNotification);
                safeThis->repaint();
            } else if (file.existsAsFile()) {
                safeThis->statusLabel.setText("Could not read this audio format.", juce::dontSendNotification);
            }
        });
}

void MainComponent::chooseInstallFolder()
{
    fileChooser = std::make_unique<juce::FileChooser>("Choose plugin installation folder", juce::File::getSpecialLocation(juce::File::userHomeDirectory));
    fileChooser->launchAsync(juce::FileBrowserComponent::openMode
        | juce::FileBrowserComponent::canSelectDirectories,
        [safeThis = juce::Component::SafePointer<MainComponent>(this)](const juce::FileChooser& chooser) {
            if (safeThis == nullptr)
                return;
            const auto folder = chooser.getResult();
            if (folder.isDirectory()) {
                safeThis->installFolder = folder;
                safeThis->installPathLabel.setText("Install folder: " + folder.getFullPathName(), juce::dontSendNotification);
                safeThis->statusLabel.setText("Folder selected. Automated package installation is not connected yet.", juce::dontSendNotification);
            }
        });
}
