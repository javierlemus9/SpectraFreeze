#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
SpectraFreezeAudioProcessor::SpectraFreezeAudioProcessor()
     : AudioProcessor (BusesProperties()
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                       )
{
}

SpectraFreezeAudioProcessor::~SpectraFreezeAudioProcessor()
{
}

//==============================================================================
const juce::String SpectraFreezeAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool SpectraFreezeAudioProcessor::acceptsMidi() const
{
    return false;
}

bool SpectraFreezeAudioProcessor::producesMidi() const
{
    return false;
}

bool SpectraFreezeAudioProcessor::isMidiEffect() const
{
    return false;
}

double SpectraFreezeAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int SpectraFreezeAudioProcessor::getNumPrograms()
{
    return 1;
}

int SpectraFreezeAudioProcessor::getCurrentProgram()
{
    return 0;
}

void SpectraFreezeAudioProcessor::setCurrentProgram (int index)
{
    juce::ignoreUnused (index);
}

const juce::String SpectraFreezeAudioProcessor::getProgramName (int index)
{
    juce::ignoreUnused (index);
    return {};
}

void SpectraFreezeAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
    juce::ignoreUnused (index, newName);
}

//==============================================================================
void SpectraFreezeAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    // This is called before playback starts
    // We'll use this later to initialize our FFT
    juce::ignoreUnused (sampleRate, samplesPerBlock);
}

void SpectraFreezeAudioProcessor::releaseResources()
{
    // Called when playback stops
}

bool SpectraFreezeAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    // We support stereo input and stereo output
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    if (layouts.getMainInputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    return true;
}

void SpectraFreezeAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                                juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused (midiMessages);

    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    // Clear any output channels that don't have input data
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    // ===== OUR PROCESSING WILL GO HERE =====
    
    // For now, let's add a debug message
    auto numSamples = buffer.getNumSamples();
    
    static int blockCounter = 0;
    blockCounter++;
    
    if (blockCounter % 1000 == 0)
    {
        DBG("Processing block #" + juce::String(blockCounter) +
            " with " + juce::String(numSamples) + " samples");
    }
    
    // Audio passes through unchanged for now
}

//==============================================================================
bool SpectraFreezeAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* SpectraFreezeAudioProcessor::createEditor()
{
    return new SpectraFreezeAudioProcessorEditor (*this);
}

//==============================================================================
void SpectraFreezeAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // Save plugin state here (we'll implement this later for presets)
    juce::ignoreUnused (destData);
}

void SpectraFreezeAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // Restore plugin state here
    juce::ignoreUnused (data, sizeInBytes);
}

//==============================================================================
// This creates new instances of the plugin
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new SpectraFreezeAudioProcessor();
}
