#include <juce_audio_utils/juce_audio_utils.h>

class NordicGain : public juce::AudioProcessor
{
public:
    NordicGain()
        : AudioProcessor(BusesProperties()
            .withInput("Input", juce::AudioChannelSet::stereo(), true)
            .withOutput("Output", juce::AudioChannelSet::stereo(), true))
    {
        addParameter(gain = new juce::AudioParameterFloat(
            juce::ParameterID{"gain", 1},
            "Gain",
            -24.0f, 24.0f, 0.0f));
    }

    void prepareToPlay(double, int) override {}
    void releaseResources() override {}

    void processBlock(juce::AudioBuffer<float>& buffer,
                      juce::MidiBuffer&) override
    {
        buffer.applyGain(
            juce::Decibels::decibelsToGain(gain->get()));
    }

    juce::AudioProcessorEditor* createEditor() override
    {
        return new juce::GenericAudioProcessorEditor(*this);
    }

    bool hasEditor() const override { return true; }

    const juce::String getName() const override
    {
        return "Nordic Gain";
    }

    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}

    const juce::String getProgramName(int) override
    {
        return {};
    }

    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& dest) override
    {
        juce::MemoryOutputStream stream(dest, false);
        stream.writeFloat(gain->get());
    }

    void setStateInformation(const void* data, int size) override
    {
        if (size >= 4)
        {
            juce::MemoryInputStream stream(data, size, false);
            *gain = stream.readFloat();
        }
    }

private:
    juce::AudioParameterFloat* gain;
};

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new NordicGain();
}
