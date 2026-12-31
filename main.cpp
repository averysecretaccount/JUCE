#include <JuceHeader.h>
#include "MainComponent.h"

class YtStemAudioProcessor : public juce::AudioProcessor
{
public:
    YtStemAudioProcessor() 
        : AudioProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)) 
    {
    }

    void prepareToPlay(double sampleRate, int samplesPerBlock) override {}
    void releaseResources() override {}
    
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override 
    {
        return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
    }

    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages) override 
    {
        juce::ScopedNoDenormals noDenormals;
        auto totalNumInputChannels = getTotalNumInputChannels();
        auto totalNumOutputChannels = getTotalNumOutputChannels();

        for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
            buffer.clear(i, 0, buffer.getNumSamples());

        for (int channel = 0; channel < totalNumInputChannels; ++channel)
        {
            auto* channelData = buffer.getWritePointer(channel);
            // Simple pass-through for now
            if (channelData != nullptr)
            {
                // Just copy input to output if stereo
                if (channel < 2 && buffer.getNumChannels() >= 2)
                {
                    // Optional: Add processing logic here
                }
            }
        }
    }

    juce::AudioProcessorEditor* createEditor() override 
    {
        return new MainComponent(*this);
    }

    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "YtStem VST"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int index) override {}
    const juce::String getProgramName(int index) override { return "Default"; }
    void changeProgramName(int index, const juce::String& newName) override {}

    void getStateInformation(juce::MemoryBlock& data) override {}
    void setStateInformation(const char* data, int sizeInBytes) override {}

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(YtStemAudioProcessor)
};

BEGIN_JUCE_PLUGIN_REGISTRATION(processors)
    juce::registerCustomAudioProcessor(new YtStemAudioProcessor());
END_JUCE_PLUGIN_REGISTRATION

// Alternative standard registration method if above fails:
/*
JUCE_BEGIN_INITIALISE_SINGLETONE (YtStemAudioProcessorFactory)
    addType ("YtStem VST");
JUCE_END_INITIALISE_SINGLETONE
*/