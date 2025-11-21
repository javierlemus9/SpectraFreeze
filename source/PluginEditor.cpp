#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
SpectraFreezeAudioProcessorEditor::SpectraFreezeAudioProcessorEditor (SpectraFreezeAudioProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p)
{
    // Set the window size
    setSize (600, 400);
}

SpectraFreezeAudioProcessorEditor::~SpectraFreezeAudioProcessorEditor()
{
}

//==============================================================================
void SpectraFreezeAudioProcessorEditor::paint (juce::Graphics& g)
{
    // Fill background
    g.fillAll (juce::Colours::black);

    // Draw text
    g.setColour (juce::Colours::white);
    g.setFont (24.0f);
    g.drawFittedText ("SpectraFreeze", getLocalBounds(), juce::Justification::centred, 1);
    
    g.setFont (14.0f);
    auto bounds = getLocalBounds();
    bounds.removeFromTop(bounds.getHeight() / 2 + 20);
    g.drawFittedText ("build day 2 - fft analysis", bounds, juce::Justification::centred, 1);
}

void SpectraFreezeAudioProcessorEditor::resized()
{
    // Layout components here (we'll add controls later)
}
