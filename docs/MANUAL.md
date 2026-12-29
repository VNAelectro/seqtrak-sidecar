# SEQTRAK Sidecar: the manual

For version 0.18.0. [Back to the introduction](../README.md) · **[Every menu, with its screens](MENUS.md)** · [Building and installing](BUILDING.md)

- [Connecting](#connecting)
- [If the two get out of step](#if-the-two-get-out-of-step)
- [Controls](#controls)
- [Track setup](#track-setup)
- [The two batteries](#the-two-batteries)
- [Getting the most out of the batteries](#getting-the-most-out-of-the-batteries)
- [Through a USB hub](#through-a-usb-hub)
- [Over Bluetooth](#over-bluetooth)
- [Light or dark](#light-or-dark)
- [Sound families](#sound-families)
- [How hard the keys play](#how-hard-the-keys-play)
- [Effects](#effects)
- [Editing the seven samples](#editing-the-seven-samples)
- [Editing a drum or synth sound](#editing-a-drum-or-synth-sound)
- [Editing the DX sound](#editing-the-dx-sound)
- [Copying patterns](#copying-patterns)
- [Power-on](#power-on)
- [Known unknowns](#known-unknowns)

## Connecting

There is nothing to choose: the FM-1 always watches both ways of reaching the SEQTRAK.

- **By cable**: one USB-C cable between the two.
- **By Bluetooth**: hold ALL and press SWING on the SEQTRAK. [More about it](#over-bluetooth).

As long as there is no SEQTRAK, an orange band on every page says how to connect it. "Connected" then shows for two seconds, with the way used. GLO's
Batteries page also says which one it is.

The cable has priority. Plug it in while on Bluetooth, and the FM-1 goes over to it. Unplug it, and the FM-1 looks for the SEQTRAK over
Bluetooth again. A power bank, a charger or a computer on the FM-1's port changes nothing: only a SEQTRAK that answers counts.

On connection, Sidecar changes three SEQTRAK settings so that it can read its values: sending notes (on out of the box),
sending CC, Bank Select and Program Change, and sending SysEx, for the way in use, USB or Bluetooth.

**Reading the values.** Sidecar asks for every value again until it comes, then goes on asking slowly: what is on screen several times
a second, the project once or twice, the rest in turn. So the screen follows what is changed on the SEQTRAK itself, another
project included, and a change made here is read back once the knob rests. EDIT's settings are only read when their group is
on screen.

## If the two get out of step

Now and then the MIDI link between the two loses its footing: values on screen that no longer match, knobs or mutes without
effect. **Switch both the SEQTRAK and the FM-1 off, then on again.**

## Controls

Every page, and what the four knobs set on it: **[Every menu](MENUS.md)**.

| Control | What it does |
| --- | --- |
| SELECT | active track, 1 to 11 |
| PRESETS | sound of the active track, one by one. On a kit or the SAMPLER, it works on EDIT; elsewhere it opens EDIT |
| Hold OCT− or OCT+, and turn PRESETS | next or previous sound family (kick, snare, rim...) |
| Hold OCT− or OCT+, and press white key 1 to 16 | that sound family |
| ALGORITHM | next or previous page of the family |
| KNOB1 to KNOB4 | the four parameters on screen |
| MASTER | the SEQTRAK's master volume: headphones if plugged in, speaker otherwise |
| FX, SEL, ENV, LFO, EDIT, GLO, HOME, SAVE, ARP, SEQ | open a family; pressing again moves on one page (EDIT on drums and synths: to the next group of pages) |
| PLAY | Start or Stop |
| REC | pattern copy (below) |
| OCT− / OCT+, short press | octave of the FM-1's keyboard, when the button is let go |
| Hold SAVE | stores the chosen snapshot |
| Hold GLO, on the Project page | loads the chosen project (anything not saved on the SEQTRAK is lost) |

**HOME** has three pages. Press HOME again, or turn ALGORITHM, to go from one to the next:

![Play, Mute & FX, Track setup](images/menus/home.png)

- **Play**: the keys play the active track, and the knobs set its volume, pan, pitch and solo.
- **Mute & FX**: the 11 black keys mute the tracks (lit: the track plays; blinking faintly: muted), white keys 1 to 11 choose the
  track (lit: the active one), and the knobs set cutoff, track effect, delay and reverb. The effect's name is on the right of the
  page's title.
- **Track setup**: what the track is, with its type, pitch, voice and glide ([below](#track-setup)). The keys play here too.

On the other pages the keyboard also plays the active track, except on REC, on EDIT with the SAMPLER track, and for the white keys
that choose a DX operator or a layer of a sound, all below.

**Activity bars.** HOME has one column per track. The handle is the track's volume, the bar shows the track playing: how hard
the note is played, scaled by the volume, then a decay. Synth and DX bars stay up while a note is held; drum and sampler
bars fall at the speed of the track's Decay. M marks a muted track and S the solo: a track you cannot hear shows no bar.
Orange is the active track.

This is an **estimate from the MIDI notes, not an audio level**: the SEQTRAK sends none over MIDI. Filters, compression,
clipping or a loud sample do not show, so do not set levels by it. There is no master bar for the same reason.

**Volumes.** MASTER sets the master volume, like the SEQTRAK's VOL buttons. To avoid a jump, it takes over only when it
passes the current volume: the screen says where to turn it. The project's own volume is separate, KNOB3 on the Project
page of GLO, and each track's volume is on HOME and SEL. The metronome click is on the Key and scale page of SEQ.

![SEL: pan, volume and name of each track, and the equalizer](images/menus/sel.png)

**SEL** shows the mix, one column per track: the pan on top, the volume under it, then the track's name. Orange is the active track,
grey a muted one.

**Solo** is KNOB4 on the Play page of HOME, and KNOB4 on the Equalizer page of SEL. One track at a time; a solo
started on the SEQTRAK is not seen.

**Octave**, on the Voice page of EDIT and on the Key and scale page of SEQ, is the SEQTRAK's own octave setting for the
track. It is separate from OCT− / OCT+.

`--` instead of a value means the SEQTRAK has not given it. The first click then starts from a middle value, and the
sound can jump. That is always the case for solo, the arpeggio gate and the SAMPLER's EQ.

## Track setup

![Track setup: a drum track, a synth proposed, and the track once changed](images/track-setup.png)

The third page of HOME. What is grey at the bottom is shown, but cannot be turned.

| Track | Type | Pitch | Voice | Glide |
| --- | --- | --- | --- | --- |
| KICK to PERC 2 | **Drum, Kit, Synth** | the track's | as a Synth: **Mono, Poly, Chord** | as a Synth: **Off, 1 to 127** |
| SYNTH 1 and 2 | Synth | the track's | **Mono, Poly, Chord** | **Off, 1 to 127** |
| DX | DX | the track's | **Mono, Poly, Chord** | **Off, 1 to 127** |
| SAMPLER | Sampler | the one of the sample chosen on EDIT | shown only | none |

**Glide** slides from one note to the next. It only works in Mono, and is grey otherwise. The higher the value, the slower the slide.

**Chord** is for the SEQTRAK's own keys, which play its seven chords. Notes from the FM-1 sound as they do in Poly.

### Changing a drum track's type

It takes SEQTRAK OS 2.00 or later.

> [!WARNING]
> **This erases the track's patterns and replaces its sound.** There is no undo here. Save your project first.

1. Stop playback: the SEQTRAK refuses to change a type while it plays, and in Song mode.
2. Turn KNOB1. The type proposed turns dark, and the screen asks for a confirmation. Nothing is sent yet.
3. **Hold HOME for 2 seconds**, until the bar is full.

To give up, do nothing for 5 seconds, or go to another page or another track.

- **Synth**: one more synth track, like SYNTH 1 and 2. PRESETS, the sound families, EDIT and ARP follow.
- **Kit**: seven drum sounds on one track, [each chosen on EDIT](#the-seven-sounds-of-a-kit).
- **Drum**: one drum sound, as out of the box.

"NO ANSWER: CHECK IT" means that the SEQTRAK did not confirm: look at the type before trying again. Sidecar never sends the change twice.

A type changed on the SEQTRAK itself shows here too.

### The seven sounds of a kit

![The seven sounds of a kit](images/kit.png)

Press EDIT, or turn PRESETS, on a track turned into a kit: EDIT opens on its seven sounds. The first C of the keyboard and the six keys after it choose one of its sounds, and play it. The one
chosen is lit, the six others glow.

| Key | C | C# | D | D# | E | F | F# |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Sound | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
| In a new kit | Kick | Snare | Clap | Closed HH | Open HH | Tom | Shaker |

- **PRESETS** changes the sound chosen, and so do the sound families (hold OCT). Drum sounds only.
- On another page, PRESETS and the families change nothing: they open EDIT, where you choose which of the seven to change. The
  SAMPLER works the same way.
- The top of the screen gives its number, its family and its place there: "3: Clap 5". The SEQTRAK does not say which sounds a kit
  holds: "sound not known", or a question mark in the list, stays until you turn PRESETS, or change that sound on the SEQTRAK.
- **Pitch, level, pan and decay**, on that page, are those of the sound chosen. So are attack and EQ, on ENV and SEL, and the pitch on HOME.
- **Cutoff, resonance, reverb and delay** are shared by the seven sounds, as on the SEQTRAK. So are volume and pan on HOME and SEL: the track's.
- Snapshots leave out a kit's attack, decay and EQ, and Sidecar's LFO its pitch: they belong to one sound, not to the track.
- A kit only takes the bare waveform of a drum sound, not the settings saved with it.

As long as the track is not a drum, the top of every page says so: PERC 1 (SYNTH), or PERC 1 (KIT). On EDIT, "Layer 1" is then
shortened to "L1" beside it.

## The two batteries

They are at the top right of every page: the FM-1's in three bars, then the SEQTRAK's in percent. GLO, Batteries page (the sixth) says more:

![The Batteries page: all is well, and both low](images/batteries.png)

- **SEQTRAK**: the percentage it gives, asked for every 20 seconds, and the time it should still last. That is an estimate, from how
  fast the percentage falls: it takes a loss of 3 % before it shows, and changes with how you play. The SEQTRAK does not say
  that it is charging: the FM-1 deduces it once the percentage has risen by 2.
- **FM-1**: three bars, not a percentage, because it only measures a voltage. While USB powers the FM-1, they read a little high.
  Whether it is charging is not shown: the FM-1's own LED tells.
- **KNOB1, Alert at**: from this percentage down (20 by default), the SEQTRAK's icon turns orange and a message shows once, on
  any page. The FM-1 does the same at one bar. Off: no message at all.

While the SEQTRAK has not answered, there is no percentage: `--`.

**The top bar.** Left of the batteries, behind a thin line, is what helps on that page: the track's MIDI channel (CH 8), the group of
pages on EDIT, the family's number, 3 or 6 patterns. GLO and SAVE are not about one track: nothing there.

## Getting the most out of the batteries

**The SEQTRAK powers the FM-1 through the cable**, up to 500 mA, so its battery runs down faster than when it plays alone. Neither the
SEQTRAK app nor any known MIDI message turns this off, and Sidecar cannot refuse it. Two ways to live with it:

1. **Charge the FM-1 fully before you play.** An FM-1 that is not full probably also refills its own battery from the SEQTRAK's. A full one
   should take less, though never nothing. This keeps the single cable: the best choice on the move.
2. **For a longer session, use a USB-C hub with Power Delivery, and a power bank or a charger.** This is what Yamaha recommends to
   charge the SEQTRAK while a MIDI device is connected. **The only hub setup I got to work is the SEQTRAK, the FM-1 and a power bank on a
   USB-C hub.** If I add a second MIDI device, such as a keyboard, the SEQTRAK only takes the first one plugged in.
   [How to set it up](#through-a-usb-hub).

Good to know:

- To see what it costs on your own set, note the SEQTRAK's percentage on the Batteries page, play for half an hour, and look again.
- On the SEQTRAK, hold ALL and PLAY: its eight lights show the charge, cyan while it charges, white otherwise.
- When the SEQTRAK is low (two lights or fewer), it stops powering the FM-1, which goes on with its own battery. One more reason to start
  with a full FM-1.

## Through a USB hub

Ideal for longer sessions: the hub powers the SEQTRAK and the FM-1 while you play. It takes Sidecar 0.13.2 or later.

1. Plug the hub's own USB-C cable into the SEQTRAK.
2. Plug the power bank or the charger into the hub's power input, often marked PD. Yamaha asks for USB Power Delivery, 4.8 to
   5.2 V, 1.5 A or more.
3. Plug the FM-1 into a data port of the hub, with a data cable. It connects after a few seconds.

> [!IMPORTANT]
> **Connect only one MIDI device to the hub: the FM-1.** The only hub setup I got to work is the SEQTRAK, the FM-1 and a power bank on
> a USB-C hub. With a second MIDI device, such as a keyboard, the SEQTRAK only takes the first one plugged in. The other one
> lights up, but the SEQTRAK ignores it.

**If the FM-1 does not connect:**

- Unplug every other MIDI device from the hub, then unplug the FM-1 and plug it in again.
- Try another port of the hub: one marked PD often only takes power.
- Try the FM-1 on a direct cable. If that works, the hub may be the cause: not every hub suits the SEQTRAK.

While nothing answers, the FM-1 leaves the USB and comes back by itself every ten seconds, as if unplugged and plugged again.

## Over Bluetooth

Bluetooth replaces the cable for the notes, the knobs and the values. It carries no power: the FM-1 then runs on its own battery.

1. Leave the cable out.
2. On the SEQTRAK, hold ALL and press SWING. It waits for 30 seconds.
3. The FM-1 finds it and connects by itself.

**Compared with the cable**, Bluetooth slows down the refresh of the display a little: the values take longer to read from the SEQTRAK. The
controls stay just as responsive.

**Each time the SEQTRAK is switched on, hold ALL and press SWING again**: it does not keep its Bluetooth on.

**With Yamaha's app.** The SEQTRAK takes one Bluetooth connection at a time: the FM-1 or the app, not both. With the FM-1 on the cable,
its Bluetooth is off, which leaves the SEQTRAK's free for the app.

## Light or dark

![The Display page in both themes](images/themes.png)

GLO, Display page (the fourth), KNOB1: Light or Dark. The choice applies to every page at once and is kept when the FM-1 is
switched off. In both, orange marks what is active or being set; everything else is grey.

KNOB2, Glow: how brightly the unlit buttons and keys glow, from 0 (off) to 2.

## Sound families

![Sound families](images/families.png)

Hold OCT− or OCT+ (either one): the screen lists the 15 families of the active track's type, and User, your own sounds.
Turn PRESETS to move from family to family, or press white key 1 to 16 to choose one. It always lands on the family's first sound, and after the
last family comes the first. Then let go and turn PRESETS to go through the sounds one by one.

If the list has come up (after 0.4 seconds), letting go does not change the octave. SELECT still changes the track
meanwhile. Holding both OCT buttons does nothing here. The first 15 families and their order are those of Yamaha's
sound list.

### Your own sounds

On drum, synth and DX tracks, PRESETS goes on to the user sounds after the last sound of Yamaha's, in the order they were saved. Turned
back from the first one, it returns to Yamaha's. One chosen on the SEQTRAK or in its app is followed: PRESETS goes on from there.

- **Each track offers its own type**: a drum track the drum sounds, a synth track the synths, DX the DX sounds. The SEQTRAK would also
  take a synth's sound on a drum track: choose it on the SEQTRAK, the FM-1 follows.
- **The first time, the FM-1 looks for them.** The SEQTRAK gives no list, so the FM-1 tries one place after the other: "Looking for user
  sounds" can stay for a few seconds, and another sound may pass on the track. Turn PRESETS the other way to stop.
- **Kits and the SAMPLER** do not offer user sounds yet.

## How hard the keys play

![The Key velocity page: Fixed, and Touch](images/velocity.png)

GLO, Key velocity page (the fifth), KNOB1:

- **Fixed** (the default): every note at the same velocity, the one KNOB2 sets (100).
- **Touch**: the velocity follows the press, from 45 to 127. KNOB2 does nothing then.

The orange line is the last note you played: play while the page is open to try your touch.

The FM-1 has no velocity sensors. Touch guesses the force from the contact under the key: a firm press flattens it, and more
contact means a louder note. The seven keys at the right
(C#5 to G5) are read in another, coarser way, so do not expect a fine control. Each of the other twenty keys learns your light
and firm presses over its first 16 or so. That is saved with the settings, and at most every five minutes otherwise, never
while the SEQTRAK plays.

## Effects

![The six effect pages](images/menus/fx.png)

| Page | What it is |
| --- | --- |
| Track effect | the active track's own effect |
| Send delay, Send reverb | the two effects every track can send to. How much each track sends is on HOME and SEL |
| Master FX1, FX2, FX3 | three effects on the whole mix |

The last five are **global**: the top bar says GLOBAL FX instead of the track's name, and SELECT changes nothing there.

On each page, KNOB1 chooses the effect and the three others set its main settings, the ones Yamaha puts on the SEQTRAK's sliders.
The name comes from the effect loaded on the SEQTRAK, and the values are the real ones, read from it.

- **Only what fits is offered.** Master FX1 takes nearly every effect. Master FX2 and FX3 take ten: the SEQTRAK allows no others there.
- **Choosing an effect loads it with the SEQTRAK's own starting values.** While KNOB1 turns, only the one you stop on is sent.
- **Off.** Left of the first one, a master effect switches off, and KNOB1 to the right switches it on again as it was. The track effect
  and the sends have "No effect" instead.
- **Filter**: KNOB4 chooses low-pass, high-pass or band-pass. Turning its cutoff also sets Dry/Wet to fully wet, or you would hear nothing.
- The list is by effect, not by the SEQTRAK's presets: one "Compressor Down" instead of eight settings and eight duckers. The
  ducker's side chain is not set here: choose that one on the SEQTRAK.

## Editing the seven samples

![EDIT on the SAMPLER track](images/menus/sampler.png)

With SAMPLER active, open EDIT: the first C of the keyboard and the six keys after it choose the sample to edit, as follows.
The chosen one is lit, the six others glow
(Glow, on GLO's Display page, must not be 0). The key also plays the sample. The other keys do nothing on these pages.

| Key | C | C# | D | D# | E | F | F# |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Sample | 1 | 2 | 3 | 4 | 5 | 6 | 7 |

They are the keys that play the samples on the other pages too, with the octave at 0.

The three pages are about that sample alone: start, end and loop; pitch, level, attack and decay; pitch envelope. PRESETS and
the sound families load a sound into it. Cutoff, resonance, reverb and delay belong to the whole track: HOME, ENV and SEL.

## Editing a drum or synth sound

![EDIT on a synth track, the envelopes](images/menus/synth-02.png)

EDIT reaches every setting that Yamaha's Data List gives for these sounds: 204 of them, on top of those already on ENV, SEL and
FX. That makes 58 pages for SYNTH 1 and 2, and 55 for the seven drums, in ten groups.
**EDIT again** jumps to the next group: the orange square moves one place to the right. **ALGORITHM** goes page by page, through all of
them. The group is named in the top bar.

| Group | What is there |
| --- | --- |
| Sound | the first page as before (Voice, or Percussion), then glide and keys, tuning, velocity, bend, levels |
| Envelopes | amp envelope; filter envelope, cutoff, resonance; gate mode |
| Sound LFO | wave, speed, sync, fades, start, three targets, a 16-step wave to draw |
| Sound EQ | two bands with type, frequency and Q; three more bands; the track effect on or off |
| Layer | on or off, level, pan, wave number, key and velocity zone, delay, pan moves, response to touch |
| Layer amp | its envelope, and how touch and key change it; the level across the keyboard |
| Layer pitch | tuning, random pitch, pitch envelope |
| Layer filter | type, cutoff, resonance, filter envelope, cutoff across the keyboard |
| Layer EQ | type, two bands |
| Layer LFO | wave, speed, depth to level, pitch and filter |

**Layers.** A sound is made of up to eight layers, each with its own wave, envelopes, filter and LFO. On the last six groups, white
keys 1 to 8 choose the layer: the chosen one is lit, the others glow. The other keys play notes. The Layer page shows which are on.

- The settings of the whole sound mostly *shift* those of its layers: 0 leaves them alone.
- **Loading a sound undoes the changes made to its layers.** The SEQTRAK does that, not the FM-1.
- Yamaha gives no sustain, glide, tuning or filter envelope for a whole drum sound. A drum's layers have their own envelopes.
- A value that has not been read yet does not move: the screen says READING. If the SEQTRAK does not answer within about a second, the
  knob works anyway.
- SELECT between two synths, or between two drums, stays on the same page. The layer does not change.
- Drawings are indicative, and wave numbers have no names here.

The addresses come from Yamaha's Data List. Some were read back on a real SEQTRAK by seqtrak-docs, most were not, and it
notes that changing a layer's settings over MIDI does not always change what you hear.

The pages and their order are in `tools/gen_deep.py`, which writes `app/deep.h`.

## Editing the DX sound

![EDIT on the DX track](images/menus/dx.png)

With DX active, EDIT has nine pages:

| Page | KNOB1 | KNOB2 | KNOB3 | KNOB4 |
| --- | --- | --- | --- | --- |
| FM engine | algorithm | modulation level | modulation frequency | feedback |
| Voice | mono, poly, chord | glide | glide time | octave |
| DX LFO | wave | speed | delay | depth |
| Pitch env rates | rate 1 | rate 2 | rate 3 | rate 4 |
| Pitch env levels | level 1 | level 2 | level 3 | level 4 |
| Op level | output | feedback | feedback type | velocity sensitivity |
| Op frequency | ratio or fixed | coarse | fine | detune |
| Op env rates | rate 1 | rate 2 | rate 3 | rate 4 |
| Op env levels | level 1 | level 2 | level 3 | level 4 |

On the four Op pages, white keys 1 to 4 choose the operator: the chosen one is lit, the others glow. The other keys play notes.
The FM engine page shifts all the operators at once.

The algorithm is drawn as in the SEQTRAK app: squares are the operators you hear, discs modulate what is on their left. On the
Op level and Op frequency pages the operator being edited is orange. The wave beside it is only indicative.

![The twelve algorithms](images/algorithms.png)

The DX LFO is the sound's own, not the FM-1's (LFO button).

Not there: keyboard scaling, the on/off switches, the amplitude modulation depth and pitch bend. Reading these settings is verified in seqtrak-docs, writing them is not.

## Copying patterns

![Pattern copy](images/menus/copy.png)

Tap REC. The screen shows the 11 tracks across and their 6 patterns down, and says what to press at each step.

1. **Choose the source**: black key = track, then white key 1 to 6 = pattern. Without a black key, it is the active track.
2. **Paste**: hold REC, press a black key for the target track, then a white key for the pattern. Without a black key, the
   target is the source's own track. Keep REC held to paste into several patterns.
3. **Leave**: tap REC again, or open any other page. Pressing keys without REC chooses a new source.

**3 or 6 patterns per track**: KNOB1 on this page, or KNOB4 on the Project page of GLO. Right turns on 6 patterns at once.
Left asks "Turn off patterns 4-6?" and changes nothing unless you press REC within 4 seconds: Yamaha does not say what
becomes of patterns 4 to 6. The setting is stored with the project, so it most likely applies to all 11 tracks.

A paste replaces the target pattern, and the SEQTRAK's undo has not been tested on it: save the project first.

The FM-1 refuses what the SEQTRAK would refuse or get wrong, and says why: different track types (drum only to drum, drum
kit only to drum kit, sampler only to sampler, synth and DX together), patterns 4 to 6 while the SEQTRAK is in 3-pattern
mode, and any paste while it plays. After a paste it compares the two pattern lengths: "Pasted" means they match, not that
every note was checked.

The copy and paste messages are not in Yamaha's documentation. They come from
[seqtrak-docs](https://github.com/jaeggerr/seqtrak-docs), which marks them as seen in the official app and untested.
**Try them first on a project you can lose.**

## Power-on

![Power-on, light](images/boot.gif) ![Power-on, dark](images/boot-dark.gif)

SEQTRAK is written first, the FM-1 docks under it and SIDECAR lights up on it, then the activity bars of HOME start, with
the active track in orange. It follows the theme chosen on the Display page; the black screen just before it does not, as
the settings are not read yet.

The animation lasts about three seconds. The controls already work meanwhile, and touching anything ends it.
The version shown is `SIDECAR_VERSION` in `app/app.h`. `tools/gen_logo.py` draws the logo.

## Known unknowns

Not everything here has been checked on real hardware. If one of these happens, this is where to look:

| Point | Where to fix it |
| --- | --- |
| Turning Effect changes the name but not the sound | the type is written alone, the settings follow when read: `app/fx.c` |
| An effect's setting does nothing, or another one moves | its number in `app/fx.h`, from Yamaha's Data List |
| "Unknown effect" | a type missing from `app/fx.h`, or not listed for that place |
| PRESETS opens the wrong sound | the `snd0`, `snd1` ranges of `TRK`, `app/map.h` (inferred from the sound numbering) |
| Cutoff or Reso, moved on the SEQTRAK, shows a slightly different value | its own units are converted by a guess: `filt_conv`, `app/seqtrak.c`. A value set here is never changed |
| Attack, decay or delay read back wrong | `prm_addr`, `app/seqtrak.c`, and the last field of the `CC(...)` entries in `map.h` |
| OCT starts from the wrong family after power-on | the family read from the SEQTRAK, `fam_sysex`, `app/family.c` |
| A kit: PRESETS does nothing, or changes another sound | `kit_send`, `app/kit.c`. The bank, 32 + the track, is Yamaha's; that the MIDI channel says which of the seven sounds comes from a try on one SEQTRAK |
| A kit: pitch, attack, decay or EQ has no effect | `kit_addr`, `app/seqtrak.c`. The addresses were read on a SEQTRAK with `tools/kit_probe.py`, which shows what its own knobs change |
| A kit: a key on EDIT plays another sound, or none | `SMP_NOTE`, the same as the SAMPLER's |
| A change of type is refused, or its message is wrong | `type_sysex`, `app/type.c`: only the answer "done" has been seen by seqtrak-docs, the others come from their names |
| Track setup shows -- or a wrong type | `01 1p 3C`, `P_TYPE` in `app/map.h`. It takes SEQTRAK OS 2.00 |
| DX: a knob on pages 3 to 9 changes the number but not the sound | the addresses `48 09 xx` and `49 o9 xx`, `app/map.h` |
| Drum or synth: a knob on EDIT changes the number but not the sound | its address in `app/deep.h`; first check that the layer is on |
| Sampler: a key on EDIT plays the wrong sample, or none | `SMP_NOTE`, `app/seqtrak.c`: 60 comes from a user's report, 72 is the other likely value |
| Sampler: the wrong sample answers | `prm_addr` (F_PAD) |
| A paste does nothing, or lands elsewhere | `AD_COPY` and `AD_PASTE`, `app/copy.c` |
| No activity bar moves while the SEQTRAK plays | `act_note` calls in `midi_msg`, `app/seqtrak.c`, and `00 00 0E` in `link_hello` |
| A synth bar stays up, or falls too early | the half-lives in `act_run`, `app/activity.c` |
| The FM-1's bars look wrong | the thresholds in `bat_bars`, `app/battery.c` |
| PLAY does not start the SEQTRAK | the Sync setting, GLO, System page |
