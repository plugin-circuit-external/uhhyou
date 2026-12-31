# Uhhyou Plugins

WCLAP ports of two of the [Uhhyou Plugins](https://github.com/ryukau/VSTPlugins) 0.71.0 by Takamitsu Endo (GPL-3.0): the reverb LatticeReverb
0.1.27 and the synthesizer EnvelopedSine. They are not official builds.

Build: `scripts/build-port.sh ../uhhyou latticereverb` in `circuit-forge`, and the same with `envelopedsine`. That fetches version 3.8.0 of
Steinberg's SDK with VSTGUI, the first one under the MIT licence; the original's submodule isn't used. How the plugins run in the page is in
`docs/vst3.md` there.

VST is a registered trademark of Steinberg Media Technologies GmbH.

## Changes to the sources

- Denormal numbers: the original switches them off in the processor, WebAssembly can't, and they are slow on Intel. The smoothers, the lowpass
  filters, LatticeReverb's delay lines and EnvelopedSine's envelopes and phaser turn them into 0 instead.
- A state with a number that isn't finite is refused. It would have silenced the plugin.
- EnvelopedSine made two lists on the heap when a note started. They are allocated once now.
- EnvelopedSine kept its place in the buffer that fades out stolen voices when the sample rate changed. At a lower rate, it could lie past the
  buffer's end. It starts at 0 now.
- The smoother of EnvelopedSine's phaser frequency started at 1, a turn of the LFO in about 6 samples, and took up to 0.5 s to come down. With high
  smoothness and a note right after loading, the all-pass filters could overflow and the plugin stayed silent. It starts at the parameter's
  value now. The LFO's position is therefore another one than in the original.

The vector library is compiled for SSE4.1, which Emscripten's headers translate to WebAssembly's 128 bit SIMD.

## As in the original

- LatticeReverb gets loud with InnerFeed or OuterFeed near their ends. The button "Panic!" sets the multipliers to 0.
- Colours and size of the interface come from a file `UhhyouPlugins/style/style.json`, which doesn't exist here: it always has the default look.
- The author's presets are a download of their own. They aren't in the bundles.
