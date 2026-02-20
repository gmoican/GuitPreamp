#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "punk_dsp/punk_dsp.h"
#include "ff_meters/ff_meters.h"

#if (MSVC)
#include "ipps.h"
#endif

namespace Parameters
{
    // ======= UTILITY PARAMETERS ========
    constexpr auto inId = "in_gain";
    constexpr auto inName = "Input Gain (dB)";
    constexpr auto inDefault = 0.0f;
    constexpr auto inMin = -24.0f;
    constexpr auto inMax = 24.0f;

    constexpr auto gateId = "gate_thresh";
    constexpr auto gateName = "Gate (dB)";
    constexpr auto gateDefault = -80.f;
    constexpr auto gateMin = -90.0f;
    constexpr auto gateMax = 0.0f;

    constexpr auto mixId = "mix";
    constexpr auto mixName = "Mix (%)";
    constexpr auto mixDefault = 100.f;
    constexpr auto mixMin = 0.0f;
    constexpr auto mixMax = 100.0f;

    constexpr auto outId = "out_gain";
    constexpr auto outName = "Output Gain (dB)";
    constexpr auto outDefault = 0.f;
    constexpr auto outMin = -24.0f;
    constexpr auto outMax = 24.0f;

    // ====== PROCESSOR PARAMETERS ===========
    // Character - One-knob for adjusting the input eq-curve
    constexpr auto characterId = "character";
    constexpr auto characterName = "Character";
    constexpr auto characterDefault = 0.5f;
    constexpr auto characterMin = 0.0f;
    constexpr auto characterMax = 1.0f;

    // Emphasis: List of different EQ-curves for pre-emphasis and post-emphasis
    constexpr auto emphasisId = "emphasis";
    constexpr auto emphasisName = "Emphasis";
    constexpr auto emphasisDefault = 0;
    constexpr auto emphasisMin = 0;
    constexpr auto emphasisMax = 9;

    // Drive: Adjust the input-gain and mix of a tube saturator
    constexpr auto driveId = "drive";
    constexpr auto driveName = "Drive";
    constexpr auto driveDefault = 0.0f;
    constexpr auto driveMin = -15.0f;
    constexpr auto driveMax = 30.0f;

    // Smack: Compressor running in series
    constexpr auto crankId = "crank";
    constexpr auto crankName = "Crank";
    constexpr auto crankDefault = 0.5f;
    constexpr auto crankMin = 0.0f;
    constexpr auto crankMax = 1.0f;

    // Pump: Compressor running in parallel
    constexpr auto pumpId = "pump";
    constexpr auto pumpName = "Pump";
    constexpr auto pumpDefault = 0.5f;
    constexpr auto pumpMin = 0.0f;
    constexpr auto pumpMax = 1.0f;

    // Tilt: Low-shelf + High-shelf equalizer
    constexpr auto tiltId = "tilt";
    constexpr auto tiltName = "Tilt";
    constexpr auto tiltDefault = 0.5f;
    constexpr auto tiltMin = 0.0f;
    constexpr auto tiltMax = 1.0f;

    // Lo-Cut: Hi-pass filter at the end of the chain
    constexpr auto locutId = "locut";
    constexpr auto locutName = "Lo-Cut";
    constexpr auto locutDefault = 0.5f;
    constexpr auto locutMin = 0.0f;
    constexpr auto locutMax = 1.0f;
}

class GuitPreampProcessor : public juce::AudioProcessor
{
public:
    GuitPreampProcessor();
    ~GuitPreampProcessor() override;

    // DEFAULT STUFF ===============================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;
    
    // ===== MY STUFF ===============================================================
    juce::AudioProcessorValueTreeState apvts;
    
    void updateParameters();
    
    foleys::LevelMeterSource& getInputMeter() { return inputMeter; }
    foleys::LevelMeterSource& getOutputMeter() { return outputMeter; }

private:
    juce::AudioProcessorValueTreeState::ParameterLayout createParams();
    
    juce::AudioBuffer<float> parallelBuffer;
    
    using IIRFilter = juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>>;
    using Mix = juce::dsp::DryWetMixer<float>;
    
    // --- INTERNAL PARAMETER HANDLING ---
    // Utilities
    float inGain = 1.0f;
    float outGain = 1.0f;
    punk_dsp::Gate gate;
    Mix dryWetMixer;
    punk_dsp::Waveshaper outputClipper;
    
    // --- PREAMP PROCESSORS ---
    punk_dsp::TubeModel tube;
    punk_dsp::Compressor smack, pump;
    
    juce::dsp::ProcessorChain<IIRFilter, IIRFilter, IIRFilter, IIRFilter, IIRFilter, IIRFilter> characterEq;
    juce::dsp::ProcessorChain<IIRFilter, IIRFilter, IIRFilter, IIRFilter, IIRFilter> emphasisEQ;
    juce::dsp::ProcessorChain<IIRFilter, IIRFilter, IIRFilter> postEq;  // Tilt + LoCut
    
    // --- FOLEYS METERS ---
    foleys::LevelMeterSource inputMeter, outputMeter;

    // =============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (GuitPreampProcessor)
};
