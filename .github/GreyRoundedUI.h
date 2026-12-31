#pragma once
#include <JuceHeader.h>

class GreyRoundedUI : public juce::LookAndFeel_V4
{
public:
    GreyRoundedUI()
    {
        // Set global colors
        setColour(juce::Label::textColourId, juce::Colours::white);
        setColour(juce::TextButton::buttonOnColourId, juce::Colour(0x555555));
        setColour(juce::TextButton::buttonColourId, juce::Colour(0x404040));
        setColour(juce::Slider::thumbColourId, juce::Colours::white);
        setColour(juce::Slider::trackColourId, juce::Colour(0x606060));
        setColour(juce::ComboBox::backgroundColourId, juce::Colour(0x333333));
        setColour(juce::ComboBox::textColourId, juce::Colours::white);
        
        // Disable native look to force our custom drawing
        setUsingNativeMessageBoxes(false);
    }

    void drawRoundButton(juce::Graphics& g, const juce::Rectangle<int>& bounds, 
                         bool isMouseOver, bool isMouseDown) override
    {
        auto radius = std::min(bounds.getWidth(), bounds.getHeight()) / 2.0f;
        juce::Path buttonShape;
        buttonShape.addRoundedRectangle(bounds.getX(), bounds.getY(), 
                                        bounds.getWidth(), bounds.getHeight(), 
                                        radius);
        
        g.setColour(isMouseDown ? juce::Colours::darkgrey : 
                    isMouseOver ? juce::Colours::lightgrey : juce::Colours::grey);
        g.fillPath(buttonShape);
        
        g.setColour(juce::Colours::white);
        g.strokePath(buttonShape, juce::PathStrokeType(1.0f));
    }

    void drawTextBox(juce::Graphics& g, juce::TextEditor& editor, 
                     const juce::Rectangle<int>& area, 
                     const juce::Rectangle<int>& labelArea) override
    {
        // Draw rounded background
        juce::Path path;
        path.addRoundedRectangle(area.getX(), area.getY(), 
                                 area.getWidth(), area.getHeight(), 
                                 8.0f); // 8px corner radius
        
        g.setColour(juce::Colour(0x2A2A2A)); // Dark Grey Background
        g.fillPath(path);
        
        g.setColour(juce::Colours::white);
        g.strokePath(path, juce::PathStrokeType(1.0f));
        
        // Call default to keep text input functionality
        LookAndFeel_V4::drawTextBox(g, editor, area, labelArea);
    }

    void drawLinearSlider(juce::Graphics& g, int x, int y, int width, int height, 
                          int sliderWidth, int sliderHeight, 
                          juce::Slider::SliderStyle style, 
                          const juce::Slider::SliderPosition& pos, 
                          juce::Slider& slider) override
    {
        // Custom slider drawing with rounded ends
        juce::Rectangle<int> trackRect(x, y + sliderHeight/2 - 2, width, 4);
        
        juce::Path trackPath;
        trackPath.addRoundedRectangle(trackRect.getX(), trackRect.getY(), 
                                      trackRect.getWidth(), trackRect.getHeight(), 
                                      2.0f);
        
        g.setColour(juce::Colour(0x404040));
        g.fillPath(trackPath);
        
        if (pos == juce::Slider::SliderPosition::NotDragging)
        {
            // Thumb
            juce::Rectangle<int> thumbRect(x + sliderWidth/2 - 5, y + sliderHeight/2 - 5, 10, 10);
            g.setColour(juce::Colours::white);
            g.fillEllipse(thumbRect);
        }
    }
};