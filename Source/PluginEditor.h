#pragma once

#include "PluginProcessor.h"
#include <functional>

class StageCanvasComponent : public juce::Component
{
public:
    StageCanvasComponent(AutoMixStageStudioAudioProcessor& p,
                         uint64_t& selectedTrackIdRef,
                         std::function<void()> onSelectionChanged);
    void paint(juce::Graphics& g) override;
    void mouseDown(const juce::MouseEvent& e) override;
    void mouseDrag(const juce::MouseEvent& e) override;
    void mouseUp(const juce::MouseEvent& e) override;

private:
    void updateNodeFromMouse(juce::Point<float> pos);

    AutoMixStageStudioAudioProcessor& processor;
    uint64_t& selectedTrackId;
    std::function<void()> selectionChangedCb;
    bool isDragging = false;
};

class AutoMixStageStudioAudioProcessorEditor : public juce::AudioProcessorEditor,
                                               private juce::Timer
{
public:
    AutoMixStageStudioAudioProcessorEditor(AutoMixStageStudioAudioProcessor&);
    ~AutoMixStageStudioAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void syncControlsFromSelectedTrack();
    void setSelectedParam(const char* paramId, float realValue, bool gestureStart, bool gestureEnd);
    void setupKnob(juce::Slider& s, juce::Label& l, const juce::String& text,
                   double minV, double maxV, double step, const char* paramId);

    AutoMixStageStudioAudioProcessor& audioProcessor;
    uint64_t selectedTrackId = 0;
    StageCanvasComponent stageCanvas;

    juce::ComboBox genreBox;
    juce::ComboBox roleBox;
    juce::TextButton autoDetectButton { "Auto" };
    juce::TextButton muteButton { "MUTE" };

    juce::Slider panSlider, gainSlider, reverbSlider;
    juce::Slider eqLowSlider, eqMidSlider, eqHighSlider;
    juce::Label panLabel, gainLabel, reverbLabel;
    juce::Label eqLowLabel, eqMidLabel, eqHighLabel;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AutoMixStageStudioAudioProcessorEditor)
};