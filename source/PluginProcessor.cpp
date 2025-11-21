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

    auto* channelData = buffer.getReadPointer(0);
    auto numSamples = buffer.getNumSamples();
    
    for (int i = 0; i < numSamples; ++i) {
        pushNextSampleIntoFifo(channelData[i]);
        
        if (nextFFTBlockReady) {
            performFFTAnalysis();
            nextFFTBlockReady = false;
        }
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

void SpectraFreezeAudioProcessor::pushNextSampleIntoFifo(float sample) noexcept {
    
    fftData[fifoIndex] = sample;
    fifoIndex++;
    
    if (fifoIndex == fftSize) {
        fifoIndex = 0;
        nextFFTBlockReady = true;
    }
    
}

void SpectraFreezeAudioProcessor::performFFTAnalysis() {
    
    juce::dsp::WindowingFunction<float> window(fftSize, juce::dsp::WindowingFunction<float>::hann);
    window.multiplyWithWindowingTable(fftData.data(), fftSize);
    
    forwardFFT.performFrequencyOnlyForwardTransform(fftData.data());
    
    for (int bin = 0; bin < fftSize / 2; ++bin) {
        spectrumData[bin] = fftData[bin];
    }
    
    float maxMagnitude = 0.0f;
    int maxBin = 0;
    
    for (int bin = 1; bin < fftSize / 2; ++bin) {
        float magnitude = fftData[bin];
        
        if (magnitude > maxMagnitude) {
            maxMagnitude = magnitude;
            maxBin = bin;
        }
    }
    
    float frequency = (float)maxBin * getSampleRate() / (float)fftSize;
    
    float totalEnergy = 0.0f;
    
    for (int bin = 0; bin < fftSize / 2; ++bin) {
        totalEnergy += spectrumData[bin];
    }
    
    DBG("Loudest Frequency: " + juce::String(frequency, 1) + " Hz (bin " + juce::String(maxBin) + ") | total spectrum energy: " + juce::String(totalEnergy, 0));
    
}

//==============================================================================
// This creates new instances of the plugin
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new SpectraFreezeAudioProcessor();
}
