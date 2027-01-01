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
    void triggerDownload();

    GreyRoundedUI lookAndFeel;
    juce::Label searchLabel;
    juce::TextEditor searchBox;
    juce::TextButton downloadButton { "Download Stems" };
    juce::Label statusLabel;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};
