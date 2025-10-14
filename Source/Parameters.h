/*
  ==============================================================================

    Parameters.h
    Created: 28 Dec 2024 3:43:10pm
    Author:  Silas Wang

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "ParameterWrapper.h"

#define DECLARE_FLOAT_PARAM_WRAPPER(name, paramID, strName, range, defaultValue, attributes) \
    params.paramWrappers.push_back(FloatParamWrapper::create(layout, paramID, strName, range, defaultValue, attributes)); \
    params.name = static_cast<FloatParamWrapper*>(params.paramWrappers.back().get());

#define DECLARE_FLOAT_PARAM_WRAPPER_MULT(name, paramID, strName, range, defaultValue, attributes, mult) \
    params.paramWrappers.push_back(FloatParamWrapper::create(layout, paramID, strName, range, defaultValue, attributes, mult)); \
    params.name = static_cast<FloatParamWrapper*>(params.paramWrappers.back().get());

#define DECLARE_FLOAT_GAIN_PARAM_WRAPPER(name, paramID, strName, range, defaultValue, attributes) \
    params.paramWrappers.push_back(FloatGainParamWrapper::create(layout, paramID, strName, range, defaultValue, attributes)); \
    params.name = static_cast<FloatGainParamWrapper*>(params.paramWrappers.back().get());

#define DECLARE_FLOAT_GAIN_PARAM_WRAPPER_MULT(name, paramID, strName, range, defaultValue, attributes, mult) \
    params.paramWrappers.push_back(FloatGainParamWrapper::create(layout, paramID, strName, range, defaultValue, attributes, mult)); \
    params.name = static_cast<FloatGainParamWrapper*>(params.paramWrappers.back().get());

#define DECLARE_FLOAT_EXP_PARAM_WRAPPER(name, paramID, strName, range, defaultValue, target, coeff, attributes) \
    params.paramWrappers.push_back(FloatExpParamWrapper::create(layout, paramID, strName, range, defaultValue, target, coeff, attributes)); \
    params.name = static_cast<FloatExpParamWrapper*>(params.paramWrappers.back().get());

#define DECLARE_FLOAT_EXP_PARAM_WRAPPER_MULT(name, paramID, strName, range, defaultValue, target, coeff, attributes, mult) \
    params.paramWrappers.push_back(FloatExpParamWrapper::create(layout, paramID, strName, range, defaultValue, target, coeff, attributes, mult)); \
    params.name = static_cast<FloatExpParamWrapper*>(params.paramWrappers.back().get());

#define DECLARE_INT_PARAM_WRAPPER(name, paramID, strName, min, max, default_value, attributes) \
    params.paramWrappers.push_back(IntParamWrapper::create(layout, paramID, strName, min, max, default_value, attributes)); \
    params.name = static_cast<IntParamWrapper*>(params.paramWrappers.back().get());

#define DECLARE_BOOL_PARAM_WRAPPER(name, paramID, strName, default_value, attributes) \
    params.paramWrappers.push_back(BoolParamWrapper::create(layout, paramID, strName, default_value, attributes)); \
    params.name = static_cast<BoolParamWrapper*>(params.paramWrappers.back().get());

#define DECLARE_CHOICE_PARAM_WRAPPER(name, paramID, strName, choices, default_index, attributes) \
    params.paramWrappers.push_back(ChoiceParamWrapper::create(layout, paramID, strName, choices, default_index, attributes)); \
    params.name = static_cast<ChoiceParamWrapper*>(params.paramWrappers.back().get());


namespace PARAM_IDS
{
    //Relates to Delay line and Feedback Network
    namespace DELAY
    {
        
        const juce::ParameterID tempoSyncParamID {"tempoSync", 1};
        const juce::ParameterID inertiaSecondsParamID {"inertiaSeconds", 1};
    
        const juce::ParameterID inertiaNotesParamID {"inertiaNotes", 1};
        const juce::ParameterID noteLeftParamID {"noteLeft", 1};
        const juce::ParameterID noteRightParamID {"noteRight", 1};
        const juce::ParameterID delayTimeLeftParamID {"delayTimeL", 1};
        const juce::ParameterID delayTimeRightParamID {"delayTimeR", 1};
        
        const juce::ParameterID feedbackParamID {"feedback", 1};
        const juce::ParameterID stereoParamID {"stereo", 1};
        const juce::ParameterID lowCutParamID {"lowCut", 1};
        const juce::ParameterID highCutParamID {"highCut", 1};
        const juce::ParameterID fxSelectParamID {"fxType", 1};
        const juce::ParameterID filterButtonParamID {"filterButton", 1};
        
        const juce::ParameterID delayModeParamID {"delayMode", 1};
        const juce::ParameterID spreadParamID {"spread", 1};
        
        const juce::ParameterID fxLocationButtonParamID {"fxLocation", 1};
        const juce::ParameterID delayQualityButtonParamID {"delayQuality", 1};
    
    
    }

    //Misc. Plugin Parameters
    namespace UTILS
    {
        const juce::ParameterID bypassParamID {"bypass", 1};
        const juce::ParameterID inGainParamID {"inGain", 1};
        const juce::ParameterID outGainParamID { "outGain", 1 };
        const juce::ParameterID mixParamID {"mix", 1};
        const juce::ParameterID clipperButtonParamID {"clipperButton", 1};
        const juce::ParameterID autoGainParamID {"autoGain", 1};
    }

    
    namespace DISTORTION
    {
        namespace TAPE_TUBE
        {
            const juce::ParameterID tapeTubeDriveParamID {"tapeTubeDrive", 1};
            const juce::ParameterID tapeTubeMixParamID {"tapeTubeMix", 1};
            const juce::ParameterID tapeTubeCurveParamID {"tapeTubeCurve", 1};
            const juce::ParameterID tapeTubeBiasParamID {"tapeTubeBias", 1};
        const juce::ParameterID tapeTubeInGainParamID {"tapeTubeInGain", 1};
        const juce::ParameterID tapeTubeOutGainParamID {"tapeTubeOutGain", 1};
        }
        namespace ODD_EVEN
        {
            const juce::ParameterID oddEvenDriveParamID {"oddEvenDrive", 1};
            const juce::ParameterID oddEvenMixParamID {"oddEvenMix", 1};
            const juce::ParameterID oddEvenCurveParamID {"oddEvenCurve", 1};
            const juce::ParameterID oddEvenBiasParamID {"oddEvenBias", 1};
        const juce::ParameterID oddEvenInGainParamID {"oddEvenInGain", 1};
        const juce::ParameterID oddEvenOutGainParamID {"oddEvenOutGain", 1};
        }
    }
    namespace TIME_FX
    {

    }

}

enum class WRAPPER_INDICES
{
  leftDelayNote = 11, feedback = 5, outputGain = 1, mix = 5
    
};

enum class CLIPPER_MODE
{
    BYPASS = 0, SOFT_CLIP = 1, HARD_CLIP = 2
};

enum class  FX_LOCATION
{
    DRY_ONLY = 0, FEEDBACK_LOOP = 1, DRY_WET = 2
};

enum class DELAY_INTERPOLATION
{
    LINEAR = 0, LAGRANGE = 1, CUBIC = 2, HERMITE = 3
};

enum FX_SELECT
{
    
};

//    enum class FILTER_BUTTONS
//    {
//        PRE = true,
//        POST = false
//    };
//
//    enum class TEMPO_SYNC
//    {
//        ON = true,
//        OFF = false
//    };

class Parameters
{

public:
    Parameters(juce::AudioProcessorValueTreeState& apvts);
    
    static std::pair<juce::AudioProcessorValueTreeState::ParameterLayout, Parameters> createParamLayoutAndWrappers();
    
    void prepareToPlay(double sampleRate) noexcept;
    void reset() noexcept;
    void update() noexcept;
    void smoothen() noexcept;
    
    std::vector<std::unique_ptr<BaseParamWrapper>>& getParamWrappers() {return paramWrappers;}
    
    FloatGainParamWrapper* inGainParam;
    FloatGainParamWrapper* outGainParam;
    FloatExpParamWrapper* delayTimeLeftParam;
    FloatExpParamWrapper* delayTimeRightParam;
    FloatParamWrapper* mixParam;
    FloatParamWrapper* feedbackParam;
    FloatParamWrapper* spreadParam;
    FloatParamWrapper* stereoParam;
    FloatParamWrapper* lowCutParam;
    FloatParamWrapper* highCutParam;
    BoolParamWrapper* tempoSyncParam;
    ChoiceParamWrapper* noteLeftParam;
    ChoiceParamWrapper* noteRightParam;
    BoolParamWrapper* bypassParam;
    BoolParamWrapper* delayModeParam;
    IntParamWrapper* clipperModeParam;
    ChoiceParamWrapper* fxSelectParam;
    BoolParamWrapper* filterButtonParam;
    BoolParamWrapper* autoGainParam;
    IntParamWrapper* delayQualityParam;
    
    FloatGainParamWrapper* tapeTubeInGainParam;
    FloatGainParamWrapper* tapeTubeOutGainParam;
    FloatGainParamWrapper* tapeTubeDriveParam;
    FloatParamWrapper* tapeTubeCurveParam;
    FloatParamWrapper* tapeTubeBiasParam;
    FloatParamWrapper* tapeTubeMixParam;
    
    FloatGainParamWrapper* oddEvenInGainParam;
    FloatGainParamWrapper* oddEvenOutGainParam;
    FloatGainParamWrapper* oddEvenDriveParam;
    FloatParamWrapper* oddEvenCurveParam;
    FloatParamWrapper* oddEvenBiasParam;
    FloatParamWrapper* oddEvenMixParam;

    
    static constexpr float minDelayTime = 5.0f;
    static constexpr float maxDelayTime = 5000.0f;
//    std::unique_ptr<BaseParamWrapper<juce::AudioParameterFloat, float>> inGainParamWrapper;
//    std::unique_ptr<BaseParamWrapper<juce::AudioParameterFloat, float>> outGainParamWrapper;
//    std::unique_ptr<BaseParamWrapper<juce::AudioParameterFloat, float>> delayTimeLeftParamWrapper;
//    std::unique_ptr<BaseParamWrapper<juce::AudioParameterFloat, float>> delayTimeRightParamWrapper;
//    std::unique_ptr<BaseParamWrapper<juce::AudioParameterFloat, float>> mixParamWrapper;
//    std::unique_ptr<BaseParamWrapper<juce::AudioParameterFloat, float>> feedbackParamWrapper;
//    std::unique_ptr<BaseParamWrapper<juce::AudioParameterFloat, float>> spreadParamWrapper;
//    std::unique_ptr<BaseParamWrapper<juce::AudioParameterFloat, float>> stereoParamWrapper;
//    std::unique_ptr<BaseParamWrapper<juce::AudioParameterFloat, float>> lowCutParamWrapper;
//    std::unique_ptr<BaseParamWrapper<juce::AudioParameterFloat, float>> highCutParamWrapper;
    
//    FloatGainParamWrapper* outGainParam;

//    struct Delay
//    {
    float inGain = 0.0f;
    float outGain = 0.0f;
    float panL = 0.0f;
    float panR = 0.0f;
    
    float delayTimeLeft = 0.0f;
    float delayTimeRight = 0.0f;
    float feedbackLeft = 0.0f;
    float feedbackRight = 0.0f;
    int delayNoteLeft = 0;
    int delayNoteRight = 0;
            
    float spread = 0.0f;
    float mix = 0.4f;
    float lowCut = 20.0f;
    float highCut = 20000.0f;
//    };
    
    int clipperMode = static_cast<int>(CLIPPER_MODE::BYPASS); //for clipperButton, 0 == OFF, 1 == Soft Clipping, 2 == Hard Clipping

    int fxLocation = static_cast<int>(FX_LOCATION::FEEDBACK_LOOP); //0 = fx processes dry signal only. 1 = fx is in feedback loop. 2 = fx processes dry and wet signal
    int delayQuality = static_cast<int>(DELAY_INTERPOLATION::LAGRANGE); //0 = linear, 1 = lagrange, 2 = cubic, 3 = hermite. This is a ComboBox
    int fxSelect = 0; //This is a ComboBox
    
    bool filterButton = false; //false == PRE filter, TRUE == POST filter
    
    bool bypassed = false;
    int delayMode = 0; //0 == varispeed, 1 == crossfade
    
    bool tempoSync = false;
    
    int distortionSelect = 0; //0 = tapeTube, 1 = Odd/Even, 2 = Swell, 3 = Deci/Crush
    
    bool autoGain = false;
    float tapeTubeDrive = 0.0f;
    float tapeTubeMix = 0.0f;
    float tapeTubeCurve = 0.0f;
    float tapeTubeBias = 0.0f;
    
    float oddEvenDrive = 0.0f;
    float oddEvenMix = 0.0f;
    float oddEvenCurve = 0.0f;
    float oddEvenBias = 0.0f;
    
   
    std::vector<std::string> all_effects { "Tape/Tube", "Odd/Even", "Swell", "", "",  };
    
    juce::StringArray noteLengths = {"1/32", "1/16 trip", "1/32 dot", "1/16", "1/8 trip", "1/16 dot", "1/8", "1/4 trip",
        "1/8 dot", "1/4", "1/2 trip", "1/4 dot", "1/2", "1/1 trip", "1/2 dot", "1/1"};

private:
    Parameters() = default;
    std::vector<std::unique_ptr<BaseParamWrapper>> paramWrappers;
//    float targetDelayTimeLeft = 0.0f; //value the 1-pole filter is trying to reach
//    float targetDelayTimeRight = 0.0f;
//    float coeffLeft = 0.0f; //determines how fast the exponential smoothing happens
//    float coeffRight = 0.0f;
//    
//    
//    
//    
//    
//    
//    
//    juce::AudioParameterFloat* feedbackParam;
//    juce::LinearSmoothedValue<float> feedbackSmoother;
//  
//    juce::AudioParameterFloat* spreadParam;
//    juce::LinearSmoothedValue<float> spreadSmoother;
//    
//    juce::AudioParameterFloat* stereoParam;
//    juce::LinearSmoothedValue<float> stereoSmoother;
//    
//    juce::AudioParameterFloat* lowCutParam;
//    juce::LinearSmoothedValue<float> lowCutSmoother;
//    
//    juce::AudioParameterFloat* highCutParam;
//    juce::LinearSmoothedValue<float> highCutSmoother;
//    
//    
//    juce::AudioParameterInt* fxLocationButtonParam;
    
//    juce::AudioParameterFloat* fxAmountParam;
//    juce::LinearSmoothedValue<float> fxAmountSmoother;
    
    //need params: pre/post button
    //need params: soft hard no clip button
    //need params: pitch shifting stuff (so it's bipolar)
    //need params: listener and knobs for every distortion
JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Parameters)
};
