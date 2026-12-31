# Uhhyou Plugins

WCLAP ports of 17 of the [Uhhyou Plugins](https://github.com/ryukau/VSTPlugins) 0.71.0 by Takamitsu Endo (GPL-3.0). They are not official
builds.

- The synthesizer EnvelopedSine
- The reverbs FDN64Reverb, L3Reverb, L4Reverb and LatticeReverb
- The delays NarrowingDelay, ParallelComb, PitchShiftDelay and SevenDelay
- The phasers FeedbackPhaser, LongPhaser and OrdinaryPhaser
- The ring modulators AccumulativeRingMod and UltrasonicRingMod
- CombDistortion, MatrixShifter and ParallelDetune

Build: `scripts/build-port.sh ../uhhyou latticereverb` in `circuit-forge`, and the same with the name of any other in small letters. That
fetches version 3.8.0 of Steinberg's SDK with VSTGUI, the first one under the MIT licence; the original's submodule isn't used. How the
plugins run in the page is in `docs/vst3.md` there.

VST is a registered trademark of Steinberg Media Technologies GmbH.

## Changes to the sources

- Denormal numbers: the original switches them off in the processor, WebAssembly can't, and they are slow on Intel. The smoothers, the filters,
  the delay lines and EnvelopedSine's envelopes and phaser turn them into 0 instead (`flushDenormal` in `common/dsp/smoother.hpp`).
- A state with a number that isn't finite is refused. It would have silenced the plugin.
- EnvelopedSine made two lists on the heap when a note started. They are allocated once now.
- EnvelopedSine kept its place in the buffer that fades out stolen voices when the sample rate changed. At a lower rate, it could lie past the
  buffer's end. It starts at 0 now.
- The smoother of EnvelopedSine's phaser frequency started at 1, a turn of the LFO in about 6 samples, and took up to 0.5 s to come down. With high
  smoothness and a note right after loading, the all-pass filters could overflow and the plugin stayed silent. It starts at the parameter's
  value now. The LFO's position is therefore another one than in the original.
- The queue in `common/dsp/basiclimiter.hpp` kept its places when it was resized. They could lie past the end of a smaller buffer, as in
  AccumulativeRingMod when the oversampling was lowered while it played: that could crash the original or never end. They start at 0 now.
- L3Reverb and L4Reverb could reach infinity and NaN within a fraction of a second with strong feed settings, and then stayed silent until they
  were loaded again, also after "Panic!". They are emptied now when a level in their feedback exceeds 1e4 (+80 dB), and start from silence.
- AccumulativeRingMod allocated memory on the audio thread when the oversampling was raised. It has the room for the highest rate from the start.
- FDN64Reverb made a list and a set on the heap for its conference matrix, on the audio thread. They are arrays now.
- FDN64Reverb multiplies its matrix column by column instead of row by row. The result is the same to the bit, in less than half the time.
- ParallelDetune had no room for notes from the start, so the first one allocated memory. The lists of waiting and held
  notes don't grow beyond their 1024 any more: a note-on is ignored then, a note-off still ends its note (`common/dsp/notequeue.hpp`).
- While FDN64Reverb, L3Reverb, L4Reverb, LatticeReverb, ParallelComb, PitchShiftDelay or SevenDelay was bypassed, notes piled up, and all were
  played in the wrong order afterwards, so one could hang. Notes are ignored while these are bypassed now.

The vector library (EnvelopedSine only) is compiled for SSE4.1, which Emscripten's headers translate to WebAssembly's 128 bit SIMD.

## As in the original

- LatticeReverb gets loud with InnerFeed or OuterFeed near their ends. The button "Panic!" sets the multipliers to 0.
- The matrices of FDN64Reverb are made on the audio thread when their type or seed changes.
- Colours and size of the interface come from a file `UhhyouPlugins/style/style.json`, which doesn't exist here: it always has the default look.
- The author's presets are a download of their own. They aren't in the bundles.
