/*
  ==============================================================================

    Parameters.cpp
    Created: 28 Dec 2024 3:43:10pm
    Author:  Silas Wang

  ==============================================================================
*/

#include "Parameters.h"
#include "PluginEditor.h"
#include "DSP.h"
#include "Distortion.h"

using namespace PARAM_IDS::UTILS;
using namespace PARAM_IDS::DELAY;
using namespace PARAM_IDS::DISTORTION::TAPE_TUBE;
using namespace PARAM_IDS::DISTORTION::ODD_EVEN;

template<typename T>
static void castParameter(juce::AudioProcessorValueTreeState& apvts,
                          const juce::ParameterID& id, T& destination)
{
    destination = dynamic_cast<T>(apvts.getParameter(id.getParamID()));
    jassert(destination);  // parameter does not exist or wrong type
}

//converts a parameter time value into text, storing it in a juce::String object and returning it
//to the caller.
static juce::String stringFromMilliseconds(float value, int)
{
    if (value < 10.0f) {
        return juce::String(value, 2) + " ms";
    } else if (value < 100.0f) {
        return juce::String(value, 1) + " ms";
    } else if (value < 1000.0f) {
        return juce::String(int(value)) + " ms";
    } else {
        return juce::String(value * 0.001f, 2) + " s";
    }
}

static juce::String stringFromDecibels(float value, int)
{
    return juce::String(value, 1) + " dB";
}

static juce::String stringFromSemitones(float value, int)
{
    return juce::String(value, 1) + " st";
}

static juce::String stringFromPercent(float value, int)
{
    return juce::String(int(value)) + " %";
}
static juce::String stringFromPercentOddEven(float value, int)
{
    //at 0 (12:00), 50% odd, 50% even
    //at -100, we have 100% odd, 0% even
    //at 100, we have 0% odd, 100% even
    //value > 0, more even
    float odd = 100.0f - value;
    float even = value;
    
    return juce::String((int) odd) + " / " + juce::String((int) even) + " %";
    
}
static juce::String stringFromPercentTapeTube(float value, int)
{
    //at value == 100, we have 0/100
    //at value == 0, we have 100/0
    float tape = 100.0f - value;
    float tube = value;
    
    return juce::String((int) tape) + " / " + juce::String((int) tube) + " %";
}

static juce::String stringFromPercentFloat(float value, int)
{
    return juce::String(value, 2) + " %";
}

//converts milliseconds float value to a juce::String value
static float millisecondsFromString(const juce::String& text)
{
    float value = text.getFloatValue();
    if(!text.endsWithIgnoreCase("ms")) {
        if(text.endsWithIgnoreCase("s") || value < Parameters::minDelayTime) {
            return value * 1000.0f;
        }
    }
    return value;
}

static juce::String stringFromHz(float value, int)
{
    if(value < 1000.0f) {
        return juce::String(int(value)) + "Hz";
    } else if (value < 10000.0f) {
        return juce::String(value / 1000.0f, 2) + " kHz";
    } else {
        return juce::String(value / 1000.0f, 1) + " kHz";
    }
}
static float hzFromString(const juce::String& str)
{
    float value = str.getFloatValue();
    if(value < 20.0f) {
        return value * 1000.0f;
    }
    return value;
}

std::pair<juce::AudioProcessorValueTreeState::ParameterLayout, Parameters> Parameters::createParamLayoutAndWrappers()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    Parameters params;
//    Parameters& params
    DECLARE_FLOAT_GAIN_PARAM_WRAPPER(inGainParam, inGainParamID, "Input Gain", (juce::NormalisableRange<float>{-12.0f, 12.0f}), 0.0f, juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromDecibels));
    
    DECLARE_FLOAT_GAIN_PARAM_WRAPPER(outGainParam, outGainParamID, "Output Gain", (juce::NormalisableRange<float>{-12.0f, 12.0f}), 0.0f, juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromDecibels));
    
    DECLARE_FLOAT_EXP_PARAM_WRAPPER(delayTimeLeftParam, delayTimeLeftParamID, "Delay Left (ms)", (juce::NormalisableRange<float> {minDelayTime, maxDelayTime, 0.001f, 0.25f}), 100.0f, 0.0f, 0.0f, juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromMilliseconds).withValueFromStringFunction(millisecondsFromString));
    
    DECLARE_FLOAT_EXP_PARAM_WRAPPER(delayTimeRightParam, delayTimeRightParamID, "Delay Right (ms)", (juce::NormalisableRange<float>{minDelayTime, maxDelayTime, 0.001f, 0.25f}), 100.0f, 0.0f, 0.0f, juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromMilliseconds).withValueFromStringFunction(millisecondsFromString));
    
    DECLARE_FLOAT_PARAM_WRAPPER_MULT(mixParam, mixParamID, "Mix", (juce::NormalisableRange<float>{0.0f, 100.0f, 1.0f}), 40.0f, juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromPercent), 0.01f);
    
    DECLARE_FLOAT_PARAM_WRAPPER_MULT(feedbackParam, feedbackParamID, "Feedback", (juce::NormalisableRange<float>{-100.0f, 100.0f, 1.0f}), 0.0f, juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromPercent), 0.01f);
    
    DECLARE_FLOAT_PARAM_WRAPPER_MULT(spreadParam, spreadParamID, "Spread", (juce::NormalisableRange<float> {-100.0f, 100.0f, 1.0f}), 0.0f, juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromMilliseconds), 0.01f);
    
    DECLARE_FLOAT_PARAM_WRAPPER_MULT(stereoParam, stereoParamID, "Stereo", (juce::NormalisableRange<float>{-100.0f, 100.0f, 1.0f}), 0.0f, juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromPercent), 0.01f);
//
    DECLARE_FLOAT_PARAM_WRAPPER(lowCutParam, lowCutParamID, "Low Cut", (juce::NormalisableRange<float> {20.0f, 20000.0f, 1.0f}), 20.0f, juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromHz).withValueFromStringFunction(hzFromString));
//
    DECLARE_FLOAT_PARAM_WRAPPER(highCutParam, highCutParamID, "High Cut", (juce::NormalisableRange<float> {20.0f, 20000.0f, 1.0f}), 20000.0f, juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromHz).withValueFromStringFunction(hzFromString));
//
    DECLARE_BOOL_PARAM_WRAPPER(tempoSyncParam, tempoSyncParamID, "Tempo Sync", false, juce::AudioParameterBoolAttributes());
//
    juce::StringArray noteLengths = {"1/32", "1/16 trip", "1/32 dot", "1/16", "1/8 trip", "1/16 dot", "1/8", "1/4 trip",
        "1/8 dot", "1/4", "1/2 trip", "1/4 dot", "1/2", "1/1 trip", "1/2 dot", "1/1"};
    
    DECLARE_CHOICE_PARAM_WRAPPER(noteLeftParam, noteLeftParamID, "Delay Left (note)", noteLengths, 9, juce::AudioParameterChoiceAttributes());
    DECLARE_CHOICE_PARAM_WRAPPER(noteRightParam, noteRightParamID, "Delay Right (note)", noteLengths, 9, juce::AudioParameterChoiceAttributes());
    
    DECLARE_BOOL_PARAM_WRAPPER(bypassParam, bypassParamID, "Bypass", false, juce::AudioParameterBoolAttributes());

    DECLARE_BOOL_PARAM_WRAPPER(delayModeParam, delayModeParamID, "Delay Mode", false, juce::AudioParameterBoolAttributes());

    DECLARE_INT_PARAM_WRAPPER(clipperModeParam, clipperButtonParamID, "Clipper", 0, 2, 0, juce::AudioParameterIntAttributes());
    
    juce::StringArray fxTypes = {"Tape/Tube", "Odd/Even", "Swell", "Deci/Crush", "Convolution", "FM/AM/RM", "Reverb", "CWO", "Pitch", "Chorus/Flanger", "Ext. Out"};
    
    DECLARE_CHOICE_PARAM_WRAPPER(fxSelectParam, fxSelectParamID, "FX Select", fxTypes, 0, juce::AudioParameterChoiceAttributes());
    
    DECLARE_BOOL_PARAM_WRAPPER(filterButtonParam, filterButtonParamID, "Filter Pre/Post", false, juce::AudioParameterBoolAttributes());
    
    DECLARE_BOOL_PARAM_WRAPPER(autoGainParam, autoGainParamID, "Auto Gain", false, juce::AudioParameterBoolAttributes());
    
    DECLARE_INT_PARAM_WRAPPER(delayQualityParam, delayQualityButtonParamID, "Interpolation", 0, 3, 1, juce::AudioParameterIntAttributes());
    
    // TAPE TUBE
    DECLARE_FLOAT_GAIN_PARAM_WRAPPER(tapeTubeInGainParam, tapeTubeInGainParamID, "Input Gain", (juce::NormalisableRange<float> {-12.0f, 12.0f, 0.1f}), 0.0f, juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromDecibels));
    
    DECLARE_FLOAT_GAIN_PARAM_WRAPPER(tapeTubeOutGainParam, tapeTubeOutGainParamID, "Output Gain", (juce::NormalisableRange<float> {-12.0f, 12.0f, 0.1f}), 0.0f, juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromDecibels));
    
    wrappers.push_back(FloatGainParamWrapper::create(layout, tapeTubeDriveParamID, "Drive", juce::NormalisableRange<float> {0.0f, 24.0f}, 0.0f, juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromDecibels)));
    
    wrappers.push_back(FloatParamWrapper::create(layout, tapeTubeCurveParamID, "Tape / Tube", juce::NormalisableRange<float>{0.0f, 100.0f}, 50.0f, juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromPercentTapeTube), 0.01f));
    
    wrappers.push_back(FloatParamWrapper::create(layout, tapeTubeBiasParamID, "Bias", juce::NormalisableRange<float>{-100.0f, 100.0f}, 0.0f, juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromPercent), 0.01f));
    
    wrappers.push_back(FloatParamWrapper::create(layout, tapeTubeMixParamID, "Mix", juce::NormalisableRange<float>{0.0f, 100.0f, 1.0f}, 100.0f, juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromPercent), 0.01f));
    
    //ODD EVEN
    wrappers.push_back(FloatGainParamWrapper::create(layout, oddEvenInGainParamID, "Input Gain", juce::NormalisableRange<float> {-12.0f, 12.0f, 0.01f}, 0.0f, juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromDecibels)));
    
    wrappers.push_back(FloatGainParamWrapper::create(layout, oddEvenOutGainParamID, "Output Gain", juce::NormalisableRange<float> {-12.0f, 12.0f, 0.01f}, 0.0f, juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromDecibels)));
    
    wrappers.push_back(FloatGainParamWrapper::create(layout, oddEvenDriveParamID, "Drive", juce::NormalisableRange<float> {0.0f, 24.0f}, 0.0f, juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromDecibels)));
    
    wrappers.push_back(FloatParamWrapper::create(layout, oddEvenCurveParamID, "Odd / Even", juce::NormalisableRange<float>{0.0f, 100.0f}, 50.0f, juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromPercentOddEven), 0.01f));
    
    wrappers.push_back(FloatParamWrapper::create(layout, oddEvenBiasParamID, "Bias", juce::NormalisableRange<float>{-100.0f, 100.0f}, 0.0f, juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromPercent), 0.01f));
    
    wrappers.push_back(FloatParamWrapper::create(layout, oddEvenMixParamID, "Mix", juce::NormalisableRange<float>{0.0f, 100.0f, 1.0f}, 100.0f, juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromPercent), 0.01f));
    
    return {std::move(layout), std::move(params)};
}

template <typename T>
T* castWrapper(std::unique_ptr<BaseParamWrapper> toCast) {
    return static_cast<T>(toCast);
}

Parameters::Parameters()
{
}
//only do this for automatable parameters

void Parameters::prepareToPlay(double sampleRate) noexcept
{
    for(size_t i = 0; i < paramWrappers.size(); i++) {
        paramWrappers.at(i)->prepareToPlay(sampleRate, 0.05);
    }
//    double duration = 0.05;
//    fxSelect = 0;
//    gainSmoother.reset(sampleRate, duration);
//    
//    //to adjust how fast the delay time reacts, change the number multiplied by the float
//    //to a value that is smaller (to make it faster) and visa versa.
//    
//    coeff = 1.0f - std::exp(-1.0f / (0.2f * float(sampleRate)));
//    
//    mixSmoother.reset(sampleRate, duration);
////    fxSelectParam.reset(sampleRate, duration);
//    
//    feedbackSmoother.reset(sampleRate, duration);
//    
//    spreadSmoother.reset(sampleRate, duration);
//    
//    stereoSmoother.reset(sampleRate, duration);
//    
//    lowCutSmoother.reset(sampleRate, duration);
//    highCutSmoother.reset(sampleRate, duration);
//    
//    tapeTubeMixSmoother.reset(sampleRate, duration);
//    tapeTubeDriveSmoother.reset(sampleRate, duration);
//    tapeTubeBiasSmoother.reset(sampleRate, duration);
//    tapeTubeCurveSmoother.reset(sampleRate, duration);
//    
//    oddEvenDriveSmoother.reset(sampleRate, duration);
//    oddEvenMixSmoother.reset(sampleRate, duration);
//    oddEvenBiasSmoother.reset(sampleRate, duration);
//    oddEvenCurveSmoother.reset(sampleRate, duration);
}

void Parameters::reset() noexcept
{
    for(size_t i = 0; i < paramWrappers.size(); i++) {
        paramWrappers.at(i)->reset();
    }
//    gain = 0.0f;
//    gainSmoother.setCurrentAndTargetValue(juce::Decibels::decibelsToGain(gainParam->get()));
//    
//    delayTime = 0.0f;
//    
//    mix = 0.4f;
//    mixSmoother.setCurrentAndTargetValue(mixParam->get() * 0.01f);
//    
//    feedback = 0.0f;
//    feedbackSmoother.setCurrentAndTargetValue(feedbackParam->get() * 0.01f);
//    
//    spread = 0.0f;
//    spreadSmoother.setCurrentAndTargetValue(spreadParam->get() * 0.01f);
//    
//    panL = 0.0f;
//    panR = 1.0f;
//    
//    stereoSmoother.setCurrentAndTargetValue(stereoParam->get() * 0.01f);
//    
//    fxSelect = 0;
//    
//    lowCut = 20.0f;
//    lowCutSmoother.setCurrentAndTargetValue(lowCutParam->get());
//    
//    highCut = 20000.0f;
//    highCutSmoother.setCurrentAndTargetValue(highCutParam->get());
//    
//    //based on what mode we are in, we should have a different set of parameters set the distortion controls
//    //where does that belong? 
//    
//    tapeTubeDrive = 0.0f;
//    tapeTubeDriveSmoother.setCurrentAndTargetValue(juce::Decibels::decibelsToGain(tapeTubeDriveParam->get()));
//    tapeTubeMix = 1.0f;
//    tapeTubeMixSmoother.setCurrentAndTargetValue(tapeTubeMixParam->get());
//    tapeTubeBias = 0.0f;
//    tapeTubeCurve = 0.0f;
//    tapeTubeBiasSmoother.setCurrentAndTargetValue(tapeTubeBiasParam->get());
//    tapeTubeCurveSmoother.setCurrentAndTargetValue(tapeTubeCurveParam->get());
//    
//    oddEvenDrive = 0.0f;
//    oddEvenDriveSmoother.setCurrentAndTargetValue(juce::Decibels::decibelsToGain(oddEvenDriveParam->get()));
//    oddEvenMix = 1.0f;
//    oddEvenMixSmoother.setCurrentAndTargetValue(oddEvenMixParam->get());
//    oddEvenBias = 0.0f;
//    oddEvenBiasSmoother.setCurrentAndTargetValue(oddEvenBiasParam->get());
//    oddEvenCurve = 0.0f;
//    oddEvenCurveSmoother.setCurrentAndTargetValue(oddEvenCurveParam->get());
////    distortionDriveSmoother.setCurrentAndTargetValue(distortionDriveParam->get());
//    
//    autoGain = false;
//    filterButton = false;
//    delayMode = 0;
//    distortionSelect = 0;
}

void Parameters::update() noexcept
{
    for(size_t i = 0; i < paramWrappers.size(); i++) {
        paramWrappers.at(i)->update();
    }
//    gainSmoother.setTargetValue(juce::Decibels::decibelsToGain(gainParam->get()));
//    
//    targetDelayTime = delayTimeParam->get();
//    if(delayTime == 0.0f) {
//        delayTime = targetDelayTime;
//    }
//    
//    fxSelect = fxSelectParam->getIndex();
//    
//    mixSmoother.setTargetValue(mixParam->get() * 0.01f);
//    
//    feedbackSmoother.setTargetValue(feedbackParam->get() * 0.01f);
//    
//    stereoSmoother.setTargetValue(stereoParam->get() * 0.01f);
//    
//    lowCutSmoother.setTargetValue(lowCutParam->get());
//    highCutSmoother.setTargetValue(highCutParam->get());
//    
//    delayNote = delayNoteParam->getIndex();
//    tempoSync = tempoSyncParam->get();
//    
//    bypassed = bypassParam->get();
//    
////    distortionDriveSmoother.setTargetValue(distortionDriveParam->get());
////    spreadSmoother.setTargetValue(spreadParam->get());
//    spreadSmoother.setTargetValue(spreadParam->get());
////    spread = spreadSmoother.getNextValue();
//    
//    delayMode = delayModeParam->get();
//    filterButton = filterButtonParam->get();
//    
//    clipperMode = clipperButtonParam->get();
//    
//    
//    autoGain = autoGainParam->get();
//
//    tapeTubeDriveSmoother.setTargetValue(juce::Decibels::decibelsToGain(tapeTubeDriveParam->get()));
//    tapeTubeMixSmoother.setTargetValue(tapeTubeMixParam->get() * 0.01f);
//    tapeTubeCurveSmoother.setTargetValue(tapeTubeCurveParam->get() * 0.01f);
//    tapeTubeBiasSmoother.setTargetValue(tapeTubeBiasParam->get() * 0.01f);
//    
//    oddEvenDriveSmoother.setTargetValue(juce::Decibels::decibelsToGain(oddEvenDriveParam->get()));
//    oddEvenMixSmoother.setTargetValue(oddEvenMixParam->get() * 0.01f);
//    oddEvenCurveSmoother.setTargetValue(oddEvenCurveParam->get() * 0.01f);
//    oddEvenBiasSmoother.setTargetValue(oddEvenBiasParam->get() * 0.01f);
//    delayMode = apvts.getRawParameterValue(delayModeParamID)->load();
}

void Parameters::smoothen() noexcept
{
    for(size_t i = 0; i < paramWrappers.size(); i++) {
        paramWrappers.at(i)->smoothen();
    }
//    gain = gainSmoother.getNextValue();
//    
//    delayTime += (targetDelayTime - delayTime) * coeff;
//    
//    mix = mixSmoother.getNextValue();
//    
//    feedback = feedbackSmoother.getNextValue();
//    
//    spread = spreadSmoother.getNextValue();
//    
//    panningEqualPower(stereoSmoother.getNextValue(), panL, panR);
//    
//    lowCut = lowCutSmoother.getNextValue();
//    highCut = highCutSmoother.getNextValue();
//    
//    tapeTubeMix = tapeTubeMixSmoother.getNextValue();
//    tapeTubeBias = tapeTubeBiasSmoother.getNextValue();
//    tapeTubeCurve = tapeTubeCurveSmoother.getNextValue();
//    tapeTubeDrive = tapeTubeDriveSmoother.getNextValue();
//    
//    oddEvenMix = oddEvenMixSmoother.getNextValue();
//    oddEvenBias = oddEvenBiasSmoother.getNextValue();
//    oddEvenCurve = oddEvenCurveSmoother.getNextValue();
//    oddEvenDrive = oddEvenDriveSmoother.getNextValue();
//    distortionDrive = distortionDriveSmoother.getNextValue();
}
