#pragma once

#include "PluginProcessor.h"

//==============================================================================
class SpectraFreezeAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit SpectraFreezeAudioProcessorEditor (SpectraFreezeAudioProcessor&);
    ~SpectraFreezeAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    SpectraFreezeAudioProcessor& processorRef;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SpectraFreezeAudioProcessorEditor)
};
