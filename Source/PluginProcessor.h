#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include "StageHub.h"
#include <atomic>

class AutoMixStageStudioAudioProcessor : public juce::AudioProcessor,
                                         private juce::AsyncUpdater
{
public:
    AutoMixStageStudioAudioProcessor();
    ~AutoMixStageStudioAudioProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    void updateTrackProperties(const TrackProperties& properties) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 1.8; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    uint64_t getInstanceId() const { return instanceId; }
    StageHub& getStageHub() { return *stageHub; }

    juce::SharedResourcePointer<StageHub> stageHub;
    juce::AudioProcessorValueTreeState apvts;

    std::atomic<float> inPeakL { 0.0f };
    std::atomic<float> inPeakR { 0.0f };
    std::atomic<float> outPeakL { 0.0f };
    std::atomic<float> outPeakR { 0.0f };

private:
    void handleAsyncUpdate() override;
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    void updateEqCoefficients(float eqLow, float eqMid, float eqHigh);

    uint64_t instanceId = 0;
    bool hasAutoDetected = false;
    bool stateRestoredFromDaw = false;
    double currentSampleRate = 44100.0;

    juce::dsp::IIR::Filter<float> lowEqL, lowEqR;
    juce::dsp::IIR::Filter<float> midEqL, midEqR;
    juce::dsp::IIR::Filter<float> highEqL, highEqR;

    float lastEqLow = -999.0f;
    float lastEqMid = -999.0f;
    float lastEqHigh = -999.0f;

    juce::Reverb reverb;
    juce::AudioBuffer<float> wetBuffer;

    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothPan;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothGain;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothReverb;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothMute;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AutoMixStageStudioAudioProcessor)
};