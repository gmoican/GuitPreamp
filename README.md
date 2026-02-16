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
3. Character:
    - Implements a *magic* EQ curve. Experimenting with it...
4. Emphasis:
    - Implements different EQ-curves for pre-emphasis and post-emphasis.
5. Drive: Adjust input-drive level for a [tube emulation](https://github.com/gmoican/TubeModel).
6. Crank:
    - Compressor running in series.
    - Adjust input-gain and ratio for multi-band compressors.
    - Fixed values:
        - Threshold: -38dB.
        - Attack: 10ms.
        - Release: 80ms.
        - Feedback topology.
7. Pump:
    - Compressor running in parallel.
    - Adjust input-gain and ratio for multi-band compressors.
    - Fixed values:
        - Threshold: -38dB.
        - Attack: 10ms.
        - Release: 80ms.
        - Feedback topology.
8. Tilt:
    - Implements a tilt-EQ.
9. LoCut:
    - Bass: Low-shelf filter of ±12dB @ 150Hz.
    - Treble: High-shelf filter of ±15dB @ 3500Hz.
    - LoCut: Hi-Pass-Filter with low-cut frequency ranging from 20Hz to 90Hz.
10. Clipper (_TanH_ waveshaping function).
11. Mix control.
12. Output Gain:
    - From -24 to +24dB.

## Actual state of this repository
This project is in a very early state, come back in a month or so to check the progress...

