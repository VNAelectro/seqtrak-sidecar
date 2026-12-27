# Every menu

[Back to the introduction](../README.md) · [The manual](MANUAL.md)

Every page of Sidecar, with what KNOB1 to KNOB4 set on it.

- **A button opens its family of pages.** Pressed again, it moves on one page.
- **ALGORITHM** goes through the pages of the family, both ways. The small squares at the top right show where you are. On EDIT, for drums and synths,
  they are the ten groups: each press of EDIT moves one to the right.
- **SELECT** changes the track, **PRESETS** its sound, on every page. On a kit or the SAMPLER, PRESETS opens EDIT first.
- The batteries are always at the top right: the FM-1's in bars, then the SEQTRAK's in percent. Left of them, when it is useful: the
  track's MIDI channel, or the group of pages on EDIT.

## The tree

```text
SEQTRAK Sidecar
├─ HOME
│  ├─ Play                    Volume · Pan · Pitch · Solo
│  ├─ Mute & FX               Cutoff · Effect · Delay · Reverb
│  └─ Track setup             Type · Pitch · Voice · Glide
├─ SEL
│  ├─ Mixer                   Volume · Pan · Reverb · Delay
│  └─ Equalizer               EQ low · EQ high · Mute · Solo
├─ FX
│  ├─ Track effect            Effect · setting 1 · setting 2 · setting 3
│  ├─ Send delay              Effect · setting 1 · setting 2 · setting 3
│  ├─ Send reverb             Effect · setting 1 · setting 2 · setting 3
│  ├─ Master FX1              Effect · setting 1 · setting 2 · setting 3
│  ├─ Master FX2              Effect · setting 1 · setting 2 · setting 3
│  └─ Master FX3              Effect · setting 1 · setting 2 · setting 3
├─ ENV
│  └─ Envelope + filter       Attack · Decay · Cutoff · Reso
├─ LFO
│  └─ FM-1 LFO                Wave · Target · Speed · Depth
├─ EDIT, depending on the active track
│  ├─ KICK to PERC 2: 55 pages in 10 groups
│  │  ├─ Sound          4 pages
│  │  ├─ Envelopes      1 page
│  │  ├─ Sound LFO      9 pages
│  │  ├─ Sound EQ       5 pages
│  │  ├─ Layer          7 pages
│  │  ├─ Layer amp      6 pages
│  │  ├─ Layer pitch    7 pages
│  │  ├─ Layer filter  10 pages
│  │  ├─ Layer EQ       2 pages
│  │  └─ Layer LFO      4 pages
│  ├─ SYNTH 1 and 2: 58 pages in 10 groups
│  │  ├─ Sound          5 pages
│  │  ├─ Envelopes      3 pages
│  │  ├─ Sound LFO      9 pages
│  │  ├─ Sound EQ       5 pages
│  │  ├─ Layer          7 pages
│  │  ├─ Layer amp      6 pages
│  │  ├─ Layer pitch    7 pages
│  │  ├─ Layer filter  10 pages
│  │  ├─ Layer EQ       2 pages
│  │  └─ Layer LFO      4 pages
│  ├─ DX
│  │  ├─ FM engine               Algo · Mod level · Mod freq. · Feedback
│  │  ├─ Voice                   Voice · Glide · Glide time · Octave
│  │  ├─ DX LFO                  Wave · Speed · Delay · Depth
│  │  ├─ Pitch env rates         Rate 1 · Rate 2 · Rate 3 · Rate 4
│  │  ├─ Pitch env levels        Level 1 · Level 2 · Level 3 · Level 4
│  │  ├─ Operator: level         Output · Feedback · FB type · Velocity
│  │  ├─ Operator: frequency     Mode · Coarse · Fine · Detune
│  │  ├─ Operator: env rates     Rate 1 · Rate 2 · Rate 3 · Rate 4
│  │  └─ Operator: env levels    Level 1 · Level 2 · Level 3 · Level 4
│  └─ SAMPLER
│     ├─ Sample                  Start · End · Loop · Loop len
│     ├─ Sample sound            Pitch · Level · Attack · Decay
│     └─ Pitch envelope          Atk level · Atk time · Dec level · Dec time
├─ ARP (synths and DX only)
│  ├─ Arpeggio                Type · Gate · Speed · Sustain
│  └─ Arpeggio, feel          Swing · Octaves · Velocity · Quant.
├─ SEQ
│  ├─ Pattern                 Pattern · Length · Swing · Quantize
│  └─ Key and scale           Key · Scale · Octave · Click
├─ GLO
│  ├─ Project                 Project · Tempo · Proj vol · Patterns
│  ├─ System                  Sync · Clock out · Click vol · Pad vel.
│  ├─ Connection              USB · Readback
│  ├─ Display                 Theme · Glow
│  ├─ Key velocity            Velocity · Level
│  └─ Batteries               Alert at
├─ SAVE
│  └─ Snapshots               Memory · Scope · Morph · Recall
├─ REC
│  └─ Pattern copy            Patterns
└─ OCT held
   └─ Sound families          the 15 families of the active track's type
```

The pictures below come from the simulator, with a made-up project.

## HOME: play, mute, set up

![Play, Mute & FX, Track setup](images/menus/home.png)

| Page | KNOB1 | KNOB2 | KNOB3 | KNOB4 |
| --- | --- | --- | --- | --- |
| **Play** | Volume | Pan | Pitch | Solo |
| **Mute & FX** | Cutoff | Effect | Delay | Reverb |
| **Track setup** | Type | Pitch | Voice | Glide |

On Play and Track setup, the keys play the active track. On Mute & FX, the black keys mute and white keys 1 to 11 choose the track.
Type is for KICK to PERC 2, and asks for a confirmation: HOME held for 2 seconds. Voice is for synths and DX, Glide too, in Mono. [More about Track setup](MANUAL.md#track-setup).

## SEL: the mix

![Mixer, Equalizer](images/menus/sel.png)

| Page | KNOB1 | KNOB2 | KNOB3 | KNOB4 |
| --- | --- | --- | --- | --- |
| **Mixer** | Volume | Pan | Reverb | Delay |
| **Equalizer** | EQ low | EQ high | Mute | Solo |

## FX: the effects

![The six effect pages](images/menus/fx.png)

| Page | KNOB1 | KNOB2 | KNOB3 | KNOB4 |
| --- | --- | --- | --- | --- |
| **Track effect** | Effect | setting 1 * | setting 2 * | setting 3 * |
| **Send delay** | Effect | setting 1 * | setting 2 * | setting 3 * |
| **Send reverb** | Effect | setting 1 * | setting 2 * | setting 3 * |
| **Master FX1** | Effect | setting 1 * | setting 2 * | setting 3 * |
| **Master FX2** | Effect | setting 1 * | setting 2 * | setting 3 * |
| **Master FX3** | Effect | setting 1 * | setting 2 * | setting 3 * |

\* The three main settings of the effect chosen: their names are on screen (Dry/Wet, Time, Feedback...).

Track effect belongs to the active track. The five others are **global**: the whole project shares them, and the top bar says so.
[More about the effects](MANUAL.md#effects).

## ENV and LFO

![Envelope and filter, LFO](images/menus/env-lfo.png)

| Page | KNOB1 | KNOB2 | KNOB3 | KNOB4 |
| --- | --- | --- | --- | --- |
| **Envelope + filter** | Attack | Decay | Cutoff | Reso |
| **FM-1 LFO** | Wave | Target | Speed | Depth |

The LFO is computed by the FM-1, one per track.

## EDIT: the sound

What EDIT shows depends on the active track.

### SYNTH 1 and SYNTH 2, and a drum track turned into a synth

58 pages in 10 groups. **EDIT again**: the next group. **ALGORITHM**: the next page. On the Layer groups, white keys 1 to 8 choose the layer.

<details>
<summary><b>Sound</b>: Voice · Glide and keys · Tuning · Velocity and bend · Sound level</summary>

![Sound](images/menus/synth-01.png)

| Page | KNOB1 | KNOB2 | KNOB3 | KNOB4 |
| --- | --- | --- | --- | --- |
| **Voice** | Voice | Glide | Glide time | Octave |
| **Glide and keys** | Keys | Glide on | Glide by | Slope |
| **Tuning** | Note shift | Detune | Tuning | Root |
| **Velocity and bend** | Vel depth | Vel offset | Bend up | Bend dn |
| **Sound level** | Sound vol | Sound pan | Dry level | Pans |

</details>

<details>
<summary><b>Envelopes</b>: Amp envelope · Filter envelope · Filter and gate</summary>

![Envelopes](images/menus/synth-02.png)

| Page | KNOB1 | KNOB2 | KNOB3 | KNOB4 |
| --- | --- | --- | --- | --- |
| **Amp envelope** | Attack | Decay | Sustain | Release |
| **Filter envelope** | Attack | Decay | Sustain | Release |
| **Filter and gate** | Cutoff | Reso | Env depth | Gate mode |

</details>

<details>
<summary><b>Sound LFO</b>: LFO · LFO fades · LFO start · LFO targets 1, 2 · LFO target 3 · User wave 1-4 · User wave 5-8 · User wave 9-12 · User wave 13-16</summary>

![Sound LFO](images/menus/synth-03.png)

| Page | KNOB1 | KNOB2 | KNOB3 | KNOB4 |
| --- | --- | --- | --- | --- |
| **LFO** | Wave | Speed | Sync | Tempo |
| **LFO fades** | Delay | Fade in | Hold | Fade out |
| **LFO start** | Restart | Play | Phase | Random |
| **LFO targets 1, 2** | Target 1 | Depth 1 | Target 2 | Depth 2 |
| **LFO target 3** | Target 3 | Depth 3 | Steps | Slope |
| **User wave 1-4** | Step 1 | Step 2 | Step 3 | Step 4 |
| **User wave 5-8** | Step 5 | Step 6 | Step 7 | Step 8 |
| **User wave 9-12** | Step 9 | Step 10 | Step 11 | Step 12 |
| **User wave 13-16** | Step 13 | Step 14 | Step 15 | Step 16 |

</details>

<details>
<summary><b>Sound EQ</b>: EQ low · EQ high · EQ out and effect · 3-band low, high · 3-band mid</summary>

![Sound EQ](images/menus/synth-04.png)

| Page | KNOB1 | KNOB2 | KNOB3 | KNOB4 |
| --- | --- | --- | --- | --- |
| **EQ low** | Type | Freq. | EQ low | Q |
| **EQ high** | Type | Freq. | EQ high | Q |
| **EQ out and effect** | EQ out | Effect |  |  |
| **3-band low, high** | Low freq. | Low gain | High freq. | High gain |
| **3-band mid** | Mid freq. | Mid gain | Mid Q |  |

</details>

<details>
<summary><b>Layer</b>: Layer · Layer wave · Layer zone · Layer playing · Layer delay · Layer pan moves · Layer by touch</summary>

![Layer](images/menus/synth-05.png)

| Page | KNOB1 | KNOB2 | KNOB3 | KNOB4 |
| --- | --- | --- | --- | --- |
| **Layer** | Layer | Level | Pan | Gate mode |
| **Layer wave** | Source | Wave | Group |  |
| **Layer zone** | Note low | Note high | Vel low | Vel high |
| **Layer playing** | Vel xfade | Plays on | Alt group | Effect |
| **Layer delay** | Key delay | Sync | Tempo |  |
| **Layer pan moves** | Random | Alternate | By key |  |
| **Layer by touch** | Vel sens | Vel offset | Vel curve | By key |

</details>

<details>
<summary><b>Layer amp</b>: Amp times · Amp levels · Amp times, touch · Release and pedal · Level key points · Level key offsets</summary>

![Layer amp](images/menus/synth-06.png)

| Page | KNOB1 | KNOB2 | KNOB3 | KNOB4 |
| --- | --- | --- | --- | --- |
| **Amp times** | Attack | Decay 1 | Decay 2 | Release |
| **Amp levels** | Start | Atk lvl | Dec 1 lvl | Dec 2 lvl |
| **Amp times, touch** | Acts on | Vel sens | By key | Center |
| **Release and pedal** | Half pedal | Pedal time | Rel key |  |
| **Level key points** | Point 1 | Point 2 | Point 3 | Point 4 |
| **Level key offsets** | Offset 1 | Offset 2 | Offset 3 | Offset 4 |

</details>

<details>
<summary><b>Layer pitch</b>: Pitch · Pitch by key · Pitch env times · Pitch env levels · Pitch env release · Pitch env by touch · Pitch env by key</summary>

![Layer pitch](images/menus/synth-07.png)

| Page | KNOB1 | KNOB2 | KNOB3 | KNOB4 |
| --- | --- | --- | --- | --- |
| **Pitch** | Coarse | Fine | Random | By vel |
| **Pitch by key** | By key | Center | Fine scale |  |
| **Pitch env times** | Hold | Attack | Decay 1 | Decay 2 |
| **Pitch env levels** | Hold lvl | Atk lvl | Dec 1 lvl | Dec 2 lvl |
| **Pitch env release** | Release | Rel lvl | Env depth |  |
| **Pitch env by touch** | Acts on | Time vel | Depth vel | Vel curve |
| **Pitch env by key** | Time key | Center |  |  |

</details>

<details>
<summary><b>Layer filter</b>: Filter · High-pass and pair · Filter by touch · Filter env times · Filter env levels · Filter env release · Filter env by touch · Filter env by key · Cutoff key points · Cutoff key offsets</summary>

![Layer filter](images/menus/synth-08.png)

| Page | KNOB1 | KNOB2 | KNOB3 | KNOB4 |
| --- | --- | --- | --- | --- |
| **Filter** | Type | Cutoff | Reso | Gain |
| **High-pass and pair** | HP cutoff | Distance | Cut key | HP key |
| **Filter by touch** | Cut vel | Reso vel |  |  |
| **Filter env times** | Hold | Attack | Decay 1 | Decay 2 |
| **Filter env levels** | Hold lvl | Atk lvl | Dec 1 lvl | Dec 2 lvl |
| **Filter env release** | Release | Rel lvl | Env depth |  |
| **Filter env by touch** | Acts on | Time vel | Depth vel | Vel curve |
| **Filter env by key** | Time key | Center |  |  |
| **Cutoff key points** | Point 1 | Point 2 | Point 3 | Point 4 |
| **Cutoff key offsets** | Offset 1 | Offset 2 | Offset 3 | Offset 4 |

</details>

<details>
<summary><b>Layer EQ</b>: Layer EQ · Layer EQ bands</summary>

![Layer EQ](images/menus/synth-09.png)

| Page | KNOB1 | KNOB2 | KNOB3 | KNOB4 |
| --- | --- | --- | --- | --- |
| **Layer EQ** | Type | Q |  |  |
| **Layer EQ bands** | Freq. 1 | Gain 1 | Freq. 2 | Gain 2 |

</details>

<details>
<summary><b>Layer LFO</b>: Layer LFO · Layer LFO depths · Layer LFO speed · Sound LFO here</summary>

![Layer LFO](images/menus/synth-10.png)

| Page | KNOB1 | KNOB2 | KNOB3 | KNOB4 |
| --- | --- | --- | --- | --- |
| **Layer LFO** | Wave | Speed | Delay | Fade in |
| **Layer LFO depths** | To level | To pitch | To filter | Restart |
| **Layer LFO speed** | Range | Ext. speed | Sound LFO | Phase |
| **Sound LFO here** | Target 1 | Target 2 | Target 3 |  |

</details>

### KICK to PERC 2

55 pages in the same 10 groups. Only the first ones differ: the sound itself, and its envelopes. The others are those of the synths.

![The first pages of a drum sound](images/menus/drum.png)

| Page | KNOB1 | KNOB2 | KNOB3 | KNOB4 |
| --- | --- | --- | --- | --- |
| **Percussion** | Pitch | Attack | Decay | Cutoff |
| **Velocity and bend** | Vel depth | Vel offset | Bend up | Bend dn |
| **Sound level** | Sound vol | Sound pan | Dry level | Pans |
| **Detune** | Detune |  |  |  |
| **Amp envelope** | Attack | Decay | Release | Gate mode |

### DX

![The nine pages of the DX track](images/menus/dx.png)

| Page | KNOB1 | KNOB2 | KNOB3 | KNOB4 |
| --- | --- | --- | --- | --- |
| **FM engine** | Algo | Mod level | Mod freq. | Feedback |
| **Voice** | Voice | Glide | Glide time | Octave |
| **DX LFO** | Wave | Speed | Delay | Depth |
| **Pitch env rates** | Rate 1 | Rate 2 | Rate 3 | Rate 4 |
| **Pitch env levels** | Level 1 | Level 2 | Level 3 | Level 4 |
| **Operator: level** | Output | Feedback | FB type | Velocity |
| **Operator: frequency** | Mode | Coarse | Fine | Detune |
| **Operator: env rates** | Rate 1 | Rate 2 | Rate 3 | Rate 4 |
| **Operator: env levels** | Level 1 | Level 2 | Level 3 | Level 4 |

On the Operator pages, white keys 1 to 4 choose the operator.

### SAMPLER

![The three pages of a sample](images/menus/sampler.png)

| Page | KNOB1 | KNOB2 | KNOB3 | KNOB4 |
| --- | --- | --- | --- | --- |
| **Sample** | Start | End | Loop | Loop len |
| **Sample sound** | Pitch | Level | Attack | Decay |
| **Pitch envelope** | Atk level | Atk time | Dec level | Dec time |

The first C, then C#, D, D#, E, F and F#, choose sample 1 to 7.

## ARP: the arpeggiator

![Arpeggio](images/menus/arp.png)

| Page | KNOB1 | KNOB2 | KNOB3 | KNOB4 |
| --- | --- | --- | --- | --- |
| **Arpeggio** | Type | Gate | Speed | Sustain |
| **Arpeggio, feel** | Swing | Octaves | Velocity | Quant. |

On SYNTH 1, SYNTH 2 and DX, and on a drum track turned into a synth.

## SEQ: the pattern

![Pattern, Key and scale](images/menus/seq.png)

| Page | KNOB1 | KNOB2 | KNOB3 | KNOB4 |
| --- | --- | --- | --- | --- |
| **Pattern** | Pattern | Length | Swing | Quantize |
| **Key and scale** | Key | Scale | Octave | Click |

No Octave on the drum tracks and the SAMPLER.

## GLO: the project and the FM-1

![Project, System, Connection, Display, Key velocity, Batteries](images/menus/glo.png)

| Page | KNOB1 | KNOB2 | KNOB3 | KNOB4 |
| --- | --- | --- | --- | --- |
| **Project** | Project | Tempo | Proj vol | Patterns |
| **System** | Sync | Clock out | Click vol | Pad vel. |
| **Connection** | USB | Readback |  |  |
| **Display** | Theme | Glow |  |  |
| **Key velocity** | Velocity | Level |  |  |
| **Batteries** | Alert at |  |  |  |

Hold GLO on the Project page: load the chosen project. Anything not saved on the SEQTRAK is lost.

## SAVE: the snapshots

![Snapshots](images/menus/save.png)

| Page | KNOB1 | KNOB2 | KNOB3 | KNOB4 |
| --- | --- | --- | --- | --- |
| **Snapshots** | Memory | Scope | Morph | Recall |

Hold SAVE: store in the chosen memory.

## REC: pattern copy

![Source, target, paste](images/menus/copy.png)

| Page | KNOB1 | KNOB2 | KNOB3 | KNOB4 |
| --- | --- | --- | --- | --- |
| **Pattern copy** | Patterns |  |  |  |

The screen says what to press at each step. [How it works](MANUAL.md#copying-patterns).

## OCT held: the sound families

![Drums, synths, sampler](images/families.png)

Keep OCT− or OCT+ held, then turn PRESETS or press white key 1 to 15.

---

This page and its pictures are made by `tools/gen_docs.py`, from the code.
