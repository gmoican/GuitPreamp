# GuitPreamp
 [![GuitPreamp](https://github.com/gmoican/GuitPreamp/actions/workflows/build.yml/badge.svg)](https://github.com/gmoican/GuitPreamp/actions/workflows/build.yml)

![DemoImage](docs/images/demo.png)

## Introduction
This is a VST3/AU guitar preamp plugin made with [JUCE](https://juce.com/). My goal is blending together ideas and concepts from multiple guitar preamps effects into one single processor.

**--- THERE WILL BE A VIDEO LINK HERE WHEN THE DEMO IS READY ---**

## Inner Processing
The signal flow is as follows:
1. Input Gain:
    - From -24 to +24dB.
2. Noise Gate:
    - Threshold: from -90dB to 0dB.
    - Ratio: 6:1.
    - Attack: 100ms.
    - Release: 30ms.
    - Mix: 90% _(if it is set to 100% the gate is very hard)_.
3. Character + Emphasis:
    - Dramatic EQ-adjustments to shape the guitar sound before distortion.
    - _Character_ adjusts the center frequencies of the filters.
    - _Emphasis_ adjusts the intensity of these filters.
4. Drive: Adjusts input-drive level for a [tube emulation](https://github.com/gmoican/TubeModel).
5. Smash:
    - Compressor running in series after the drive.
    - Adjusts ratio from 2:1 up to 12:1. Makeup gain is also adjusted to maintain the same output level.
    - Fixed values:
        - Threshold: -30dB.
        - Knee range: 1dB.
        - Attack: 15ms.
        - Release: 10ms.
        - Feed-forward topology.
6. Pump:
    - Compressor running in parallel, the input signal comes after the _character+emphasis_ processing.
    - Adjusts the output level of the compressor from muted up to unity gain.
    - Fixed values:
        - Threshold: -30dB.
        - Ratio: 12:1.
        - Knee range: 1dB.
        - Attack: 30ms.
        - Release: 100ms.
        - Feedback topology.
7. Tilt + LoCut:
    - Tilt:
        - Low-shelf filter of ∓12dB @ 600Hz.
        - High-shelf filter of ±12dB @ 600Hz.
    - LoCut: Hi-Pass-Filter with low-cut frequency ranging from 20Hz to 90Hz.
8. Clipper (_TanH_ waveshaping function).
9. Mix control.
10. Output Gain:
    - From -24 to +24dB.

## Actual state of this repository
For the time being, I consider this project to be finished. I recognize that some aspects could be improved or customized for a more niche effect, but I prefer to learn more about other topics and revisit this plugin in a distant future.

If you want to mess with the code and work on top of my plugin, here are some details that could be looked after:
* **DSP**:
    * `Drive` is currently running my [tube emulation](https://github.com/gmoican/TubeModel). It'd be fun to experiment with other distortion approaches.
* **GUI**:
    * My knobs are so damn ugly... 