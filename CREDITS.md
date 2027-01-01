# Credits

**Flyfish** is delirioux's, written with Claude: Chopin's Étude Op. 10 No. 1 on the FM-1.

- **Frédéric Chopin**: the Étude in C major, Op. 10 No. 1 (1830-32), public domain. The notes in `data/op10no1.txt`
  are its pitches and rhythms, checked against a public-domain score
- **The piano**: a Steinway D from the [bitKlavier Grand Sample Library](https://doi.org/10.34770/r75s-9j74) (Piano Bar mic
  image) by Daniel Trueman, Princeton University, [CC BY 4.0](LICENSES/CC-BY-4.0-Steinway.txt): 13 notes, cut and
  encoded for the FM-1 ([what was changed](assets/samples-steinway/ATTRIBUTION.txt))
- **[Tuna](https://github.com/delirioux/tuna)** (delirioux, GPL-3.0-only): the frame Flyfish's screen is drawn in,
  the firmware glue it is shaped after, the resonator (`tuna_reso`) and the single-precision maths (`tuna_libm`)
- **Felucca** (below): the hardware layer, the engines, the effects, the drawing, the installer's package format

Felucca's own credits follow.

## Felucca

Felucca is Leo Kuroshita's ([@kurogedelic](https://github.com/kurogedelic), [Hügelton Instruments](https://hugelton.com)). It uses and
thanks the work below; each keeps its own licence (see [LICENSE](LICENSE), [LICENSING.md](LICENSING.md) and [LICENSES/](LICENSES/)).

- **[Hügelton Instruments](https://hugelton.com)** (Leo Kuroshita, [@kurogedelic](https://github.com/kurogedelic)):
  Felucca itself; the PHASE engine's waveforms (a C port of the oscillator of
  [CrispyZebra](https://github.com/hugelton/CrispyZebra), GPL-3.0); the DRUM voices and kits; the Hügelton Sample
  Pack (the drum samples, GPL-3.0-only, not CC0); the [Fukiai](https://github.com/hugelton/Fukiai) icon
  font ([MIT](LICENSES/MIT-Fukiai.txt)); the ANALOG, LOFI, TRIO, WHEEL and NOISE engines
  ([Felucca-Engines](https://github.com/hugelton/Felucca-Engines), [MIT](LICENSES/MIT-Felucca-Engines.txt))
- Fonts: [Inter Tight](https://github.com/rsms/inter-tight) by The Inter Project Authors, [SIL OFL 1.1](LICENSES/OFL-InterTight.txt);
  the browser emulator's labels: [DotGothic16](https://github.com/fontworks-fonts/DotGothic16) by The DotGothic16 Project Authors, [SIL OFL 1.1](LICENSES/OFL-DotGothic16.txt)
- Samples: [Versilian Studios](https://versilian-studios.com/) [VSCO-2 Community Edition](https://github.com/sgossner/VSCO-2-CE) and [VCSL](https://github.com/sgossner/VCSL), CC0 1.0: the SAMPLE sets, also SLICE's PIANO and PIANO HD ([attribution](assets/samples-cc0/ATTRIBUTION.txt))
- VOICE engine: after [klattsch](https://github.com/tgies/klattsch) by Tony Gies (MIT); formant data from Klatt (1980) and Hillenbrand et al. (1995)
- PHYS engine: models ported from [DaisySP](https://github.com/electro-smith/DaisySP) by Electrosmith and Emilie Gillet ([MIT](LICENSES/MIT-DaisySP.txt)) and from Emilie Gillet's [eurorack](https://github.com/pichenettes/eurorack) code ([MIT](LICENSES/MIT-Rings.txt))
- FM6 engine: msfa from [Dexed](https://github.com/asb2m10/dexed) by Google Inc. and Pascal Gauthier ([Apache-2.0](LICENSES/Apache-2.0-msfa.txt))
- Second core: its start, mailbox and guards from [X0X](https://github.com/charlesvestal/fm1-x0x) by [charlesvestal](https://github.com/charlesvestal)
  with the dual-core findings of [Melodee](https://github.com/keremimo/melodee) by [keremimo](https://github.com/keremimo); its audio split,
  measurements and hardening after [Jangada](https://github.com/zednaked/jangada) by [zednaked](https://github.com/zednaked) (all GPL-3.0)
- Browser emulator: after [X0X](https://github.com/charlesvestal/fm1-x0x) by [charlesvestal](https://github.com/charlesvestal) (GPL-3.0), a Felucca fork whose browser build showed the way
- Update loader's screen and lights (`firmware/loader/ldr_screen.c`, `ldr_leds.c`, `fm1_lcd_init.h`): from [felucca-bsp](https://github.com/hugelton/felucca-bsp)
  ([MPL-2.0](LICENSES/MPL-2.0-felucca-bsp.txt)). The screen and its bar by [Charles Vestal](https://github.com/charlesvestal); the percentage,
  USB LOST, DONE and the moving piece while it waits by [Henri David](https://github.com/hdavid); the keys that fill with the bar by
  [KarolGralewski](https://github.com/KarolGralewski); the panel's setup by Drew Robinson
- The screen on newer FM-1s (`firmware/src/lcd.c`): the panel's whole setup, found by Jake Handy; here as
  [Felucca](https://github.com/hugelton/Felucca) 1.8.4 has it, by Leo Kuroshita and [foomatic](https://github.com/foomatic)
- Floating point on the FM-1's own FPU (the compiler flags in `tools/build.py`): found in an issue of
  [Dinghy](https://github.com/zvenson/dinghy) by [zvenson](https://github.com/zvenson)
- ROOM reverb: built like Freeverb, by Jezar at Dreampoint (public domain)
- Package format and boot files: [JieLi AC79 SDK](https://gitee.com/Jieli-Tech/fw-AC79_AIoT_SDK) ([Apache-2.0](LICENSES/Apache-2.0.txt); three of its files are in every package, none in this tree)
- Contributions: [keremimo](https://github.com/keremimo) (white-key scales, #2), [ChanceTheMaker](https://github.com/ChanceTheMaker)
  (TRS MIDI, bend, sustain and clock, palettes, favourites, editor display settings: #8, #10, #11, #12),
  [andreahaku](https://github.com/andreahaku) (sample recording and trim, #29; SLICE manual slices and tests, #27, #22),
  [spinkham](https://github.com/spinkham) (the boot fix for 0.9 projects, #111; the emulator's MIDI knobs, #182),
  [ugai](https://github.com/ugai) (the Try page's horizontal knob drag, #240),
  [zednaked](https://github.com/zednaked) (ratchets, #100),
  [jasonpersinger](https://github.com/jasonpersinger) (the ROOM reverb click fix, #121),
  [renebohne](https://github.com/renebohne) (MIDI Program Change, #179),
  [gospodindilly-ops](https://github.com/gospodindilly-ops) (the second core, #247)
