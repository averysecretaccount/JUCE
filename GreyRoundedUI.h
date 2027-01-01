#pragma once

#include <JuceHeader.h>

class GreyRoundedUI final : public juce::LookAndFeel_V4
{
public:
    GreyRoundedUI()
    {
        setColour(juce::Label::textColourId, juce::Colours::white);
        setColour(juce::TextButton::buttonColourId, juce::Colour(0xff404040));
        setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xff555555));
        setColour(juce::TextButton::textColourOffId, juce::Colours::white);
        setColour(juce::TextButton::textColourOnId, juce::Colours::white);
        setColour(juce::TextEditor::backgroundColourId, juce::Colour(0xff2a2a2a));
        setColour(juce::TextEditor::textColourId, juce::Colours::white);
        setColour(juce::TextEditor::outlineColourId, juce::Colour(0xff606060));
        setColour(juce::TextEditor::focusedOutlineColourId, juce::Colours::white);
    }
};
