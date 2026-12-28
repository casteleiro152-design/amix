#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

AutoMixStageStudioAudioProcessor::AutoMixStageStudioAudioProcessor()
    : AudioProcessor(BusesProperties()
          .withInput("Input", juce::AudioChannelSet::stereo(), true)
          .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "PARAMETERS", createParameterLayout())
{
    instanceId = stageHub->registerInstance(&apvts, &outPeakL, &outPeakR);
}

AutoMixStageStudioAudioProcessor::~AutoMixStageStudioAudioProcessor()
{
    cancelPendingUpdate();
    stageHub->unregisterInstance(instanceId);
}

juce::AudioProcessorValueTreeState::ParameterLayout
AutoMixStageStudioAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { "pan", 1 }, "Pan",
        juce::NormalisableRange<float>(-100.0f, 100.0f, 1.0f), 0.0f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { "gain", 1 }, "Gain",
        juce::NormalisableRange<float>(-24.0f, 6.0f, 0.1f), 0.0f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { "eqLow", 1 }, "EQ Low",
        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.0f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { "eqMid", 1 }, "EQ Mid",
        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.0f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { "eqHigh", 1 }, "EQ High",
        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.0f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { "reverb", 1 }, "Reverb",
        juce::NormalisableRange<float>(0.0f, 85.0f, 1.0f), 20.0f));

    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID { "mute", 1 }, "Mute", false));

    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID { "genre", 1 }, "Genre",
        juce::StringArray { "Rock Latino", "Rock", "Pop", "Balada", "Acustico", "Electronica" }, 0));

    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID { "role", 1 }, "Role",
        juce::StringArray {
            "Voz Principal", "Coros", "Guitarra Solo", "Guitarra Ritmica",
            "Guitarra Acustica", "Bajo", "Bombo (Kick)", "Tarola / Caja",
            "Overheads", "Teclado / Piano", "Sintetizador", "Percusion", "General"
        }, 12));

    return { params.begin(), params.end() };
}

void AutoMixStageStudioAudioProcessor::updateTrackProperties(const TrackProperties& properties)
{
    juce::String newName;
    juce::Colour newCol;
    if (properties.name.has_value())
        newName = *properties.name;
    if (properties.colour.has_value())
        newCol = *properties.colour;

    stageHub->updateTrackInfo(instanceId, newName, newCol);
    if (newName.isNotEmpty() && !hasAutoDetected && !stateRestoredFromDaw)
        triggerAsyncUpdate();
}

void AutoMixStageStudioAudioProcessor::handleAsyncUpdate()
{
    if (hasAutoDetected || stateRestoredFromDaw)
        return;

    const auto name = stageHub->getTrackName(instanceId);
    if (name.isEmpty())
        return;

    hasAutoDetected = true;
    const int detectedRole = detectInstrumentRoleIndex(name);
    const int genreIdx = stageHub->getGlobalGenre();
    applyPresetToApvts(apvts, genreIdx, detectedRole);
}

void AutoMixStageStudioAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate > 0.0 ? sampleRate : 44100.0;

    juce::dsp::ProcessSpec spec;
    spec.sampleRate = currentSampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32>(juce::jmax(1, samplesPerBlock));
    spec.numChannels = 1;

    lowEqL.prepare(spec);  lowEqR.prepare(spec);
    midEqL.prepare(spec);  midEqR.prepare(spec);
    highEqL.prepare(spec); highEqR.prepare(spec);

    lowEqL.reset();  lowEqR.reset();
    midEqL.reset();  midEqR.reset();
    highEqL.reset(); highEqR.reset();

    lastEqLow = -999.0f;
    lastEqMid = -999.0f;
    lastEqHigh = -999.0f;

    updateEqCoefficients(
        apvts.getRawParameterValue("eqLow")->load(),
        apvts.getRawParameterValue("eqMid")->load(),
        apvts.getRawParameterValue("eqHigh")->load()
    );

    reverb.setSampleRate(currentSampleRate);
    reverb.reset();
    juce::Reverb::Parameters revParams;
    revParams.roomSize = 0.68f;
    revParams.damping = 0.48f;
    revParams.wetLevel = 1.0f;
    revParams.dryLevel = 0.0f;
    revParams.width = 1.0f;
    revParams.freezeMode = 0.0f;
    reverb.setParameters(revParams);

    wetBuffer.setSize(2, juce::jmax(1, samplesPerBlock));
    wetBuffer.clear();

    smoothPan.reset(currentSampleRate, 0.01);
    smoothGain.reset(currentSampleRate, 0.01);
    smoothReverb.reset(currentSampleRate, 0.01);
    smoothMute.reset(currentSampleRate, 0.01);

    smoothPan.setCurrentAndTargetValue(apvts.getRawParameterValue("pan")->load());
    smoothGain.setCurrentAndTargetValue(apvts.getRawParameterValue("gain")->load());
    smoothReverb.setCurrentAndTargetValue(apvts.getRawParameterValue("reverb")->load());
    smoothMute.setCurrentAndTargetValue(apvts.getRawParameterValue("mute")->load() > 0.5f ? 0.0f : 1.0f);
}

void AutoMixStageStudioAudioProcessor::releaseResources()
{
    wetBuffer.setSize(0, 0);
}

bool AutoMixStageStudioAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    const auto outSet = layouts.getMainOutputChannelSet();
    const auto inSet = layouts.getMainInputChannelSet();
    if (outSet != juce::AudioChannelSet::mono() && outSet != juce::AudioChannelSet::stereo())
        return false;
    if (inSet != juce::AudioChannelSet::mono() && inSet != juce::AudioChannelSet::stereo())
        return false;
    return true;
}

void AutoMixStageStudioAudioProcessor::updateEqCoefficients(float eqLow, float eqMid, float eqHigh)
{
    if (std::abs(eqLow - lastEqLow) > 0.01f)
    {
        auto c = juce::dsp::IIR::Coefficients<float>::makeLowShelf(
            currentSampleRate, 150.0f, 0.707f, juce::Decibels::decibelsToGain(eqLow));
        lowEqL.coefficients = c;
        lowEqR.coefficients = c;
        lastEqLow = eqLow;
    }
    if (std::abs(eqMid - lastEqMid) > 0.01f)
    {
        auto c = juce::dsp::IIR::Coefficients<float>::makePeakFilter(
            currentSampleRate, 1200.0f, 1.0f, juce::Decibels::decibelsToGain(eqMid));
        midEqL.coefficients = c;
        midEqR.coefficients = c;
        lastEqMid = eqMid;
    }
    if (std::abs(eqHigh - lastEqHigh) > 0.01f)
    {
        auto c = juce::dsp::IIR::Coefficients<float>::makeHighShelf(
            currentSampleRate, 6000.0f, 0.707f, juce::Decibels::decibelsToGain(eqHigh));
        highEqL.coefficients = c;
        highEqR.coefficients = c;
        lastEqHigh = eqHigh;
    }
}

void AutoMixStageStudioAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const int numSamples = buffer.getNumSamples();
    const int numIn = getTotalNumInputChannels();
    const int numOut = getTotalNumOutputChannels();

    for (int ch = numIn; ch < numOut; ++ch)
        buffer.clear(ch, 0, numSamples);

    if (numSamples == 0 || numOut == 0)
        return;

    const float eqLow = juce::jlimit(-12.0f, 12.0f, apvts.getRawParameterValue("eqLow")->load());
    const float eqMid = juce::jlimit(-12.0f, 12.0f, apvts.getRawParameterValue("eqMid")->load());
    const float eqHigh = juce::jlimit(-12.0f, 12.0f, apvts.getRawParameterValue("eqHigh")->load());
    updateEqCoefficients(eqLow, eqMid, eqHigh);

    smoothPan.setTargetValue(juce::jlimit(-100.0f, 100.0f, apvts.getRawParameterValue("pan")->load()));
    smoothGain.setTargetValue(juce::jlimit(-24.0f, 6.0f, apvts.getRawParameterValue("gain")->load()));
    smoothReverb.setTargetValue(juce::jlimit(0.0f, 85.0f, apvts.getRawParameterValue("reverb")->load()));
    smoothMute.setTargetValue(apvts.getRawParameterValue("mute")->load() > 0.5f ? 0.0f : 1.0f);

    if (wetBuffer.getNumSamples() < numSamples)
        wetBuffer.setSize(2, numSamples, false, false, true);

    const bool stereoInput = (numIn > 1);
    const bool stereoOutput = (numOut > 1);

    float* chL = buffer.getWritePointer(0);
    float* chR = stereoOutput ? buffer.getWritePointer(1) : nullptr;
    float* wetL = wetBuffer.getWritePointer(0);
    float* wetR = wetBuffer.getWritePointer(1);

    float pInL = 0.0f, pInR = 0.0f;

    for (int i = 0; i < numSamples; ++i)
    {
        const float rawL = chL[i];
        const float rawR = (stereoInput && chR != nullptr) ? chR[i] : rawL;

        pInL = juce::jmax(pInL, std::abs(rawL));
        pInR = juce::jmax(pInR, std::abs(rawR));

        const float eqdL = highEqL.processSample(midEqL.processSample(lowEqL.processSample(rawL)));
        const float eqdR = highEqR.processSample(midEqR.processSample(lowEqR.processSample(rawR)));

        const float gainLin = juce::Decibels::decibelsToGain(smoothGain.getNextValue());
        const float revSend = smoothReverb.getNextValue() * 0.01f;
        const float muteMul = smoothMute.getNextValue();

        const float preL = eqdL * gainLin * muteMul;
        const float preR = eqdR * gainLin * muteMul;

        wetL[i] = preL * revSend;
        wetR[i] = preR * revSend;

        chL[i] = preL;
        if (chR != nullptr)
            chR[i] = preR;
    }

    reverb.processStereo(wetL, wetR, numSamples);

    float pOutL = 0.0f, pOutR = 0.0f;

    for (int i = 0; i < numSamples; ++i)
    {
        const float panNorm = smoothPan.getNextValue() * 0.01f;
        float gL = 1.0f, gR = 1.0f;

        if (stereoInput)
        {
            if (panNorm < 0.0f) { gL = 1.0f; gR = 1.0f + panNorm; }
            else                { gL = 1.0f - panNorm; gR = 1.0f; }
        }
        else
        {
            const float angle = (panNorm + 1.0f) * 0.25f * juce::MathConstants<float>::pi;
            gL = std::cos(angle) * 1.4142135f;
            gR = std::sin(angle) * 1.4142135f;
        }

        const float dryL = chL[i] * gL;
        const float dryR = (chR != nullptr ? chR[i] : chL[i]) * gR;

        const float outL = juce::jlimit(-1.0f, 1.0f, std::tanh(dryL + wetL[i] * 0.6f));
        const float outR = juce::jlimit(-1.0f, 1.0f, std::tanh(dryR + wetR[i] * 0.6f));

        if (stereoOutput && chR != nullptr)
        {
            chL[i] = outL;
            chR[i] = outR;
        }
        else
        {
            chL[i] = 0.5f * (outL + outR);
        }

        pOutL = juce::jmax(pOutL, std::abs(outL));
        pOutR = juce::jmax(pOutR, std::abs(outR));
    }

    inPeakL.store(pInL);
    inPeakR.store(pInR);
    outPeakL.store(pOutL);
    outPeakR.store(pOutR);
}

juce::AudioProcessorEditor* AutoMixStageStudioAudioProcessor::createEditor()
{
    return new AutoMixStageStudioAudioProcessorEditor(*this);
}

void AutoMixStageStudioAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void AutoMixStageStudioAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));
    if (xmlState != nullptr && xmlState->hasTagName(apvts.state.getType()))
    {
        stateRestoredFromDaw = true;
        apvts.replaceState(juce::ValueTree::fromXml(*xmlState));
    }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new AutoMixStageStudioAudioProcessor();
}