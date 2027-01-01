#include <JuceHeader.h>
#include "MainComponent.h"

class YtStemAudioProcessor final : public juce::AudioProcessor
{
public:
    YtStemAudioProcessor()
        : juce::AudioProcessor(BusesProperties()
            .withInput("Input", juce::AudioChannelSet::stereo(), true)
            .withOutput("Output", juce::AudioChannelSet::stereo(), true))
    {
    }

    void prepareToPlay(double, int) override {}
    void releaseResources() override {}

    bool isBusesLayoutSupported(const BusesLayout& layouts) const override
    {
        return layouts.getMainInputChannelSet() == juce::AudioChannelSet::stereo()
            && layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
    }

    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override
    {
        juce::ScopedNoDenormals noDenormals;
        const auto inputChannels = getTotalNumInputChannels();
        const auto outputChannels = getTotalNumOutputChannels();

        for (int channel = inputChannels; channel < outputChannels; ++channel)
            buffer.clear(channel, 0, buffer.getNumSamples());
    }

    juce::AudioProcessorEditor* createEditor() override
    {
        return new MainComponent(*this);
    }

    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "YtStem VST"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return "Default"; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override {}
    void setStateInformation(const void*, int) override {}
};

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new YtStemAudioProcessor();
}
