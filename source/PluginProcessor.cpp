#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
GuitPreampProcessor::GuitPreampProcessor()
: AudioProcessor (BusesProperties()
#if ! JucePlugin_IsMidiEffect
#if ! JucePlugin_IsSynth
                  .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
#endif
                  .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
#endif
                  ), apvts(*this, nullptr, "Parameters", createParams())
{
}

GuitPreampProcessor::~GuitPreampProcessor()
{
}

//==============================================================================
const juce::String GuitPreampProcessor::getName() const
{
    return JucePlugin_Name;
}

bool GuitPreampProcessor::acceptsMidi() const
{
#if JucePlugin_WantsMidiInput
    return true;
#else
    return false;
#endif
}

bool GuitPreampProcessor::producesMidi() const
{
#if JucePlugin_ProducesMidiOutput
    return true;
#else
    return false;
#endif
}

bool GuitPreampProcessor::isMidiEffect() const
{
#if JucePlugin_IsMidiEffect
    return true;
#else
    return false;
#endif
}

double GuitPreampProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int GuitPreampProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
    // so this should be at least 1, even if you're not really implementing programs.
}

int GuitPreampProcessor::getCurrentProgram()
{
    return 0;
}

void GuitPreampProcessor::setCurrentProgram (int index)
{
    juce::ignoreUnused (index);
}

const juce::String GuitPreampProcessor::getProgramName (int index)
{
    juce::ignoreUnused (index);
    return {};
}

void GuitPreampProcessor::changeProgramName (int index, const juce::String& newName)
{
    juce::ignoreUnused (index, newName);
}

// =========== PARAMETER LAYOUT ====================
juce::AudioProcessorValueTreeState::ParameterLayout GuitPreampProcessor::createParams()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    
    // --- Utility Parameters Group ---
    auto utilsGroup = std::make_unique<juce::AudioProcessorParameterGroup>(
                                                                           "utils",       // Group ID (must be unique string)
                                                                           "Utilities",   // Group Name (displayed in host)
                                                                           " | "          // Separator string for hosts that flatten the hierarchy
                                                                           );
    
    // Input Level
    utilsGroup->addChild(std::make_unique<juce::AudioParameterFloat>(
                                                                     Parameters::inId,
                                                                     Parameters::inName,
                                                                     juce::NormalisableRange<float>(Parameters::inMin, Parameters::inMax, 0.1f),
                                                                     Parameters::inDefault
                                                                     )
                         );
    
    // Input Noise Gate
    utilsGroup->addChild(std::make_unique<juce::AudioParameterFloat>(
                                                                     Parameters::gateId,
                                                                     Parameters::gateName,
                                                                     juce::NormalisableRange<float>(Parameters::gateMin, Parameters::gateMax, 0.1f),
                                                                     Parameters::gateDefault
                                                                     )
                         );
    
    // Mix
    utilsGroup->addChild(std::make_unique<juce::AudioParameterFloat>(
                                                                     Parameters::mixId,
                                                                     Parameters::mixName,
                                                                     juce::NormalisableRange<float>(Parameters::mixMin, Parameters::mixMax, 1.0f),
                                                                     Parameters::mixDefault
                                                                     )
                         );
    
    // Output Level
    utilsGroup->addChild(std::make_unique<juce::AudioParameterFloat>(
                                                                     Parameters::outId,
                                                                     Parameters::outName,
                                                                     juce::NormalisableRange<float>(Parameters::outMin, Parameters::outMax, 0.1f),
                                                                     Parameters::outDefault
                                                                     )
                         );
    
    layout.add(std::move(utilsGroup));
    
    // --- Preamp Parameters Group ---
    
    auto preampGroup = std::make_unique<juce::AudioProcessorParameterGroup>(
                                                                            "preamp",         // Group ID (must be unique string)
                                                                            "Preamp",    // Group Name (displayed in host)
                                                                            " | "          // Separator string for hosts that flatten the hierarchy
                                                                            );
    
    // Character - One-knob for adjusting the input eq-curve
    preampGroup->addChild(std::make_unique<juce::AudioParameterFloat>(
                                                                      Parameters::characterId,
                                                                      Parameters::characterName,
                                                                      juce::NormalisableRange<float>(Parameters::characterMin, Parameters::characterMax, 0.01f),
                                                                      Parameters::characterDefault
                                                                      )
                          );
    
    // Emphasis: List of different EQ-curves for pre-emphasis and post-emphasis
    preampGroup->addChild(std::make_unique<juce::AudioParameterFloat>(
                                                                      Parameters::emphasisId,
                                                                      Parameters::emphasisName,
                                                                      juce::NormalisableRange<float>(Parameters::emphasisMin, Parameters::emphasisMax, 0.01f),
                                                                      Parameters::emphasisDefault
                                                                      )
                          );

    // Drive: Adjust the input-gain and mix of a tube saturator
    preampGroup->addChild(std::make_unique<juce::AudioParameterFloat>(
                                                                      Parameters::driveId,
                                                                      Parameters::driveName,
                                                                      juce::NormalisableRange<float>(Parameters::driveMin, Parameters::driveMax, 0.01f),
                                                                      Parameters::driveDefault
                                                                      )
                          );
    
    // Smack: Compressor running in series
    preampGroup->addChild(std::make_unique<juce::AudioParameterFloat>(
                                                                      Parameters::crankId,
                                                                      Parameters::crankName,
                                                                      juce::NormalisableRange<float>(Parameters::crankMin, Parameters::crankMax, 0.001f),
                                                                      Parameters::crankDefault
                                                                      )
                          );
    
    // Pump: Compressor running in parallel
    preampGroup->addChild(std::make_unique<juce::AudioParameterFloat>(
                                                                      Parameters::pumpId,
                                                                      Parameters::pumpName,
                                                                      juce::NormalisableRange<float>(Parameters::pumpMin, Parameters::pumpMax, 0.01f),
                                                                      Parameters::pumpDefault
                                                                      )
                          );
    
    // Tilt: Low-shelf + High-shelf equalizer
    preampGroup->addChild(std::make_unique<juce::AudioParameterFloat>(
                                                                      Parameters::tiltId,
                                                                      Parameters::tiltName,
                                                                      juce::NormalisableRange<float>(Parameters::tiltMin, Parameters::tiltMax, 0.01f),
                                                                      Parameters::tiltDefault
                                                                      )
                          );
    
    // Lo-Cut: Hi-pass filter at the end of the chain
    preampGroup->addChild(std::make_unique<juce::AudioParameterFloat>(
                                                                      Parameters::locutId,
                                                                      Parameters::locutName,
                                                                      juce::NormalisableRange<float>(Parameters::locutMin, Parameters::locutMax, 0.01f),
                                                                      Parameters::locutDefault
                                                                      )
                          );
    
    layout.add(std::move(preampGroup));
    
    return layout;
}

//==============================================================================
void GuitPreampProcessor::updateParameters()
{
    // --- 1. Utilities
    inGain = juce::Decibels::decibelsToGain( apvts.getRawParameterValue(Parameters::inId)->load() );
    
    gate.updateThres( apvts.getRawParameterValue(Parameters::gateId)->load() );
    
    const auto mixValue = apvts.getRawParameterValue(Parameters::mixId)->load();
    dryWetMixer.setWetMixProportion( mixValue / 100.f );
    
    outGain = juce::Decibels::decibelsToGain( apvts.getRawParameterValue(Parameters::outId)->load() );
    
    // --- 2. Pream
    // Character - TODO: Fine tuning
    juce::NormalisableRange<float> charBodyFreqRange(150.0f, 400.0f);
    charBodyFreqRange.setSkewForCentre(200.0f);
    juce::NormalisableRange<float> charThroatFreqRange(720.0f, 1500.0f);
    charThroatFreqRange.setSkewForCentre(1250.0f);
    juce::NormalisableRange<float> charAirFreqRange(2000.0f, 10000.0f);
    charAirFreqRange.setSkewForCentre(4000.0f);
    
    const auto characterValue = apvts.getRawParameterValue(Parameters::characterId)->load();
    const auto charBodyFreq = charBodyFreqRange.convertFrom0to1(characterValue);
    const auto charThroatFreq = charThroatFreqRange.convertFrom0to1(characterValue);
    const auto charAirFreq = charAirFreqRange.convertFrom0to1(characterValue);
    
    const auto emphasisValue = apvts.getRawParameterValue(Parameters::emphasisId)->load();
    const auto charLowGain = juce::jmap(emphasisValue, 0.8f, 1.3f);
    const auto charBodyGain = juce::jmap(emphasisValue, 1.f, 0.4f);
    const auto charThroatGain = juce::jmap(emphasisValue, 1.f, 1.6f);
    const auto charAirGain = juce::jmap(emphasisValue, 1.f, 1.4f);
    
    double sampleRate = getSampleRate();
    
    *characterEq.get<1>().state = *juce::dsp::IIR::Coefficients<float>::makeLowShelf(sampleRate, 90, 0.8f, charLowGain);
    *characterEq.get<2>().state = *juce::dsp::IIR::Coefficients<float>::makePeakFilter(sampleRate, charBodyFreq, 1.f, charBodyGain);
    *characterEq.get<3>().state = *juce::dsp::IIR::Coefficients<float>::makeHighShelf(sampleRate, charThroatFreq, 1.f, charThroatGain);
    *characterEq.get<4>().state = *juce::dsp::IIR::Coefficients<float>::makeHighShelf(sampleRate, charAirFreq, 1.f, charAirGain);
    
    // Saturator
    const auto driveValue = juce::Decibels::decibelsToGain( apvts.getRawParameterValue(Parameters::driveId)->load() );
    tube.setDrive( driveValue );
    
    // Smack Comp
    const auto smackValue = apvts.getRawParameterValue(Parameters::crankId)->load();
    smack.updateRatio( juce::jmap(smackValue, 2.f, 12.f) );
    smack.updateMakeUp( juce::jmap(smackValue, 0.f, 6.f) );
    
    // Pump Comp
    const auto pumpValue = apvts.getRawParameterValue(Parameters::pumpId)->load();
    pump.updateMakeUp( juce::Decibels::gainToDecibels(pumpValue) );
    
    // Tilt - LoCut
    const auto tiltValue = apvts.getRawParameterValue(Parameters::tiltId)->load();
    const auto bassGain = juce::mapToLog10(tiltValue, 4.0f, 0.25f);
    const auto trebleGain = juce::mapToLog10(tiltValue, 0.25f, 4.0f);
    
    const auto locutValue = apvts.getRawParameterValue(Parameters::locutId)->load();
    const auto locutFreq = juce::jmap(locutValue, 60.f, 200.f);
    
    *postEq.get<0>().state = *juce::dsp::IIR::Coefficients<float>::makeLowShelf(sampleRate, 600.f, 0.1f, bassGain);
    *postEq.get<1>().state = *juce::dsp::IIR::Coefficients<float>::makeHighShelf(sampleRate, 600.f, 0.1f, trebleGain);
    *postEq.get<2>().state = *juce::dsp::IIR::Coefficients<float>::makeFirstOrderHighPass(sampleRate, locutFreq);
}

void GuitPreampProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::dsp::ProcessSpec spec;
    spec.maximumBlockSize = samplesPerBlock;
    spec.numChannels = getTotalNumOutputChannels();
    spec.sampleRate = sampleRate;
    
    // Utility classes
    gate.prepare(spec);
    gate.updateAttack(100.f);
    gate.updateRelease(30.f);
    gate.updateMix(90.f);
    
    outputClipper.setOutGain(1.3f);
    
    dryWetMixer.prepare(spec);
    
    // Character EQ
    characterEq.prepare(spec);
    characterEq.reset();
    *characterEq.get<0>().state = *juce::dsp::IIR::Coefficients<float>::makeFirstOrderHighPass(sampleRate, 60.f);
    *characterEq.get<5>().state = *juce::dsp::IIR::Coefficients<float>::makeLowPass(sampleRate, 12000.f);
    
    // Drive
    tube.setOutGain(2.0f);
    tube.setHarmonicGain(0.25f);
    tube.setHarmonicBalance(1.0f);
    
    // Tilt + LoCut
    postEq.prepare(spec);
    postEq.reset();
    
    // Smack & Pump Compressors + Parallel buffer
    smack.prepare(spec);
    smack.updateThres(-30.0f);
    smack.updateKnee(1.0f);
    smack.updateAttack(15.0f);
    smack.updateRelease(10.0f);
    smack.updateFeedForward(true);
    
    pump.prepare(spec);
    pump.updateThres(-30.f);
    pump.updateRatio(12.0f);
    pump.updateKnee(1.f);
    pump.updateAttack(30.0f);
    pump.updateRelease(100.f);
    pump.updateFeedForward(false);
    
    parallelBuffer.setSize(spec.numChannels, samplesPerBlock);
    
    // this prepares the meterSource to measure all output blocks and average over 100ms to allow smooth movements
    inputMeter.resize (getTotalNumOutputChannels(), (int) (sampleRate * 0.1 / samplesPerBlock));
    outputMeter.resize (getTotalNumOutputChannels(), (int) (sampleRate * 0.1 / samplesPerBlock));
    
    updateParameters();
}

void GuitPreampProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

bool GuitPreampProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
#if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
#else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
        && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;
    
    // This checks if the input layout matches the output layout
#if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
#endif
    
    return true;
#endif
}

void GuitPreampProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                     juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused (midiMessages);
    
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();
    const int numSamples = buffer.getNumSamples();
    const int numChannels = buffer.getNumChannels();

    // Clear any unused output channel
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());
    
    // Update params
    updateParameters();
    
    juce::dsp::AudioBlock<float> audioBlock = juce::dsp::AudioBlock<float>(buffer);
    
    // LEVEL METERS - INPUT
    inputMeter.measureBlock (buffer);
    
    // 1. UTILITIES - INPUT GAIN & GATE
    dryWetMixer.pushDrySamples(audioBlock);

    buffer.applyGain(inGain);
    gate.process(buffer);
    
    // 2.1. Preamp - Character
    characterEq.process( juce::dsp::ProcessContextReplacing<float>(audioBlock) );
    
    // 2.4.2. Pump - Parallel compressor
    for (int ch = 0; ch < numChannels; ++ch)
        parallelBuffer.copyFrom(ch, 0, buffer, ch, 0, numSamples);

    pump.process(parallelBuffer);
    
    // 2.3. Preamp - Drive
    tube.processBuffer(buffer);
    
    // 2.4.1. Smack - Series compressor
    smack.process(buffer);
    
    //2.4.3. Sum parallel buffers together
    for (int ch = 0; ch < numChannels; ++ch)
        buffer.addFrom(ch, 0, parallelBuffer, ch, 0, numSamples);
    
    // 2.5. Preamp - Output EQ
    postEq.process( juce::dsp::ProcessContextReplacing<float>(audioBlock) );
    
    // 3. UTILITIES - MIX & OUTPUT GAIN
    outputClipper.applyTanhClipper(buffer);
    buffer.applyGain(outGain);
    dryWetMixer.mixWetSamples( audioBlock );
    
    // LEVEL METERS - OUTPUT
    outputMeter.measureBlock (buffer);
}

//==============================================================================
bool GuitPreampProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* GuitPreampProcessor::createEditor()
{
    return new PluginEditor (*this);
    // return new juce::GenericAudioProcessorEditor (*this);
}

//==============================================================================
void GuitPreampProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // juce::ignoreUnused (destData);
    const auto state = apvts.copyState();
    const auto xml( state.createXml() );
    copyXmlToBinary(*xml, destData);
}

void GuitPreampProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // juce::ignoreUnused (data, sizeInBytes);
    const auto xmlState = getXmlFromBinary(data, sizeInBytes);
    if (xmlState == nullptr)
        return;
    const auto newTree = juce::ValueTree::fromXml(*xmlState);
    apvts.replaceState(newTree);
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new GuitPreampProcessor();
}
