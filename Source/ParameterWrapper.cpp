/*
  ==============================================================================

    ParameterWrapper.cpp
    Created: 25 Aug 2025 2:26:37pm
    Author:  Silas Wang

  ==============================================================================
*/

#include "ParameterWrapper.h"

//
//  ==============================================================================
//
//    ParameterWrapper.h
//    Created: 25 Aug 2025 2:26:37pm
//    Author:  Silas Wang
// 
//
//  ==============================================================================
//*/
//
//#include <JuceHeader.h>
//
//#pragma once
//
//
///** A set of classes that encapsulate all parameter components into one unified place to streamline the parameter creation process.*/
//template <typename T>
//class BaseParamWrapper
//{
//    protected:
//    BaseParamWrapper(juce::RangedAudioParameter* _param, const juce::ParameterID& _paramID, T init)
//    : param(_param), paramID(_paramID), initValue (init) {}
//    
//    public:
//    virtual void prepareToPlay(double sampleRate, double duration = 0.05) noexcept = 0;
//    virtual void reset() noexcept = 0;
//    virtual void update() noexcept = 0;
//    virtual void smoothen() = 0;
//    
//    virtual ~BaseParamWrapper() = default;
//    
//    protected:
//    juce::RangedAudioParameter* param;
//    const juce::ParameterID paramID;
//    juce::LinearSmoothedValue<float> smoother;
//    T initValue;
//    T value;
//    
//};
//
//class FloatParamWrapper : public BaseParamWrapper<float>
//{
//    public:
//    static std::unique_ptr<FloatParamWrapper> create(
//      juce::AudioProcessorValueTreeState::ParameterLayout& layout,
//      const juce::ParameterID& _paramID, const juce::String& name,
//      juce::NormalisableRange<float> range, float defaultValue,
//      const juce::AudioParameterFloatAttributes& attributes = {})
//    {
//        auto param = std::make_unique<juce::AudioParameterFloat>(_paramID, name, range, defaultValue, attributes);
//
//        auto* paramPtr = param.get();
//        layout.add(std::move(param));
//
//        return std::make_unique<FloatParamWrapper>(param, _paramID, defaultValue);
//    }
//    
//    void prepareToPlay(double sampleRate, double duration = 0.05) override
//    {
//        duration = 0.05;
//        smoother.reset(sampleRate, duration);
//    }
//    
//    void reset() override
//    {
//        value = initValue;
//        smoother.setCurrentAndTargetValue(param->get());
//    }
//    
//    void update() override {
//        value = param->get();
//    }
//    
//    void smoothen() override {
//        value = smoother.getNextValue();
//    }
//    
//    private:
//    FloatParamWrapper(juce::AudioParameterFloat* param, const juce::ParameterID& paramID)
//    : BaseParamWrapper(param, paramID) {}
//    
//};
//
//class FloatGainParamWrapper : public FloatParamWrapper
//{
//    public:
//    static std::unique_ptr<FloatParamWrapper> create(
//         juce::AudioProcessorValueTreeState::ParameterLayout& layout,
//         const juce::ParameterID& _paramID, const juce::String& name,
//         juce::NormalisableRange<float> range, float defaultValue,
//         const juce::AudioParameterFloatAttributes &attributes = {})
//       {
//           auto param = std::make_unique<juce::AudioParameterFloat>(_paramID, name, range, defaultValue, stringFromValueFunction, valueFromStringFunction);
//
//           auto* paramPtr = param.get();
//           layout.add(std::move(param));
//
//           return std::make_unique<FloatGainParamWrapper>(param, _paramID, defaultValue);
//       }
//    
//    void prepareToPlay(double sampleRate, double duration = 0.05) {
//        smoother.reset(sampleRate, duration);
//    }
//    
//    private:
//    FloatGainParamWrapper(juce::AudioParameterFloat* param, const juce::ParameterID& paramID)
//    : BaseParamWrapper(param, paramID) {}
//};
//
//class FloatExpParamWrapper : public FloatParamWrapper
//{
//    public:
//    
//    void prepareToPlay(double sampleRate, double duration = 0.05)
//    {
//        duration = 0.05;
//        coeff = 1.0f - std::exp(-1.0f / (0.2f * float(sampleRate)));
//    }
//    
//    void reset() {
//        value = initValue;
//    }
//    
//    void update() {
//        target = param->get();
//        if(value == 0.0f) {
//            value = target;
//        }
//    }
//    
//    void smoothen() {
//        value += (target - value) * coeff;
//    }
//    
//    private:
//    FloatExpParamWrapper(juce::AudioParameterFloat* param, const juce::ParameterID& paramID)
//    : BaseParamWrapper(param, paramID) {}
//    float target = 0.0f;
//    float coeff = 0.0f;
//}
//
//class IntParamWrapper : public BaseParamWrapper<int>
//{
//    public:
//    static std::unique_ptr<IntParamWrapper> create(
//       juce::AudioProcessorValueTreeState::ParameterLayout& layout,
//       const juce::ParameterID& _paramID, const juce::String& name,
//       int minVal, int maxVal, int defaultVal, const juce::AudioParameterIntAttributes &attributes = {})
//    {
//        auto param = std::make_unique<juce::AudioParameterInt>(
//        _paramID, name, minVal, maxVal, defaultVal, attributes);
//
//        auto* paramPtr = param.get();
//        layout.add(std::move(param));
//
//        return std::make_unique<FloatParamWrapper>(param, _paramID, defaultVal);
//
//    }
//    
//    void prepareToPlay(double sampleRate, double duration = 0.05) {}
//    
//    void update() {value = param->get(); }
//    
//    void reset() {value initValue; }
//    
//    void smoothen() {}
//    
//    private:
//    IntParamWrapper(juce::AudioParameterInt* param, const juce::ParameterID paramID)
//    : BaseParamWrapper(param, paramID) {}
//    
//};
//
//class BoolParamWrapper : public BaseParamWrapper<bool>
//{
//    public:
//    static std::unique_ptr<BoolParamWrapper> create(
//        juce::AudioProcessorValueTreeState::ParameterLayout& layout,
//        const juce::ParameterID& _paramID,const juce::String& name, bool defaultValue,
//        const juce::AudioParameterBoolAttributes &attributes = {})
//    {
//        auto param = std::make_unique<juce::AudioParameterBool>(_paramID, name, defaultValue, attributes);
//
//        auto* paramPtr = param.get();
//        layout.add(std::move(param));
//
//        return std::make_unique<BoolParamWrapper>(param, _paramID, defaultValue);
//    }
//    
//    void prepareToPlay(double sampleRate, double duration = 0.05) {}
//    void smoothen() {}
//    
//    void reset() {value = initValue;}
//    
//    void update() {value = !value;}
//    
//    private:
//    BoolParamWrapper(juce::AudioParameterBool* param, const juce::ParameterID& paramID)
//    : BaseParamWrapper(param, paramID) {}
//};
//
//class ChoiceParamWrapper : public BaseParamWrapper<int>
//{
//    public:
//    static std::unique_ptr<ChoiceParamWrapper> create(
//          juce::AudioProcessorValueTreeState::ParameterLayout& layout,
//          const juce::ParameterID& _paramID, const juce::String& name, const juce::StringArray &choices,
//          int defaultIndex, const juce::AudioParameterChoiceAttributes &attributes = {})
//    {
//        auto param = std::make_unique<juce::AudioParameterChoice>(_paramID, name, choices, defaultIndex, attributes);
//
//        auto* paramPtr = param.get();
//        layout.add(std::move(param));
//
//        return std::make_unique<ChoiceParamWrapper>(param, _paramID, defaultIndex);
//    }
//    
//    void prepareToPlay(double sampleRate, double duration = 0.05) {}
//    void smoothen() {}
//    void reset() {}
//    
//    void update() {param->getIndex(); }
//    
//    private:
//    ChoiceParamWrapper(juce::AudioParameterChoice* param, const juce::ParameterID& paramID)
//    : BaseParamWrapper(param, paramID) {}
//};
