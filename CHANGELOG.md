# Changelog

## 0.18.0
- User sounds, on drum, synth and DX tracks: PRESETS goes on to them after Yamaha's last sound, and follows one chosen on the SEQTRAK or
  in its app.
- Each track offers the user sounds of its own type.
- They have their own family, User, the sixteenth: hold OCT and turn PRESETS, or press the sixteenth white key.

## 0.17.0
- The FM-1 can now reach the SEQTRAK over Bluetooth, without the cable: hold ALL and press SWING on the SEQTRAK, each time it is switched
  on.
- Nothing to set: the cable and Bluetooth are both watched all the time, and the cable has priority.
- While no SEQTRAK is connected, an orange band on every page says how to connect it. "Connected" then shows, with the way used.
- GLO lost its Connection page, with the USB and Readback settings. The FM-1 no longer acts as a USB host.
- Bluetooth slows down the refresh of the display a little compared with the cable. The controls stay just as responsive.
- Over Bluetooth the FM-1 runs on its own battery, and the SEQTRAK takes one connection at a time: the FM-1 or Yamaha's app.

## 0.16.0
- A drum track turned into a kit: on EDIT, the keys C to F# choose and play one of its seven sounds. PRESETS and the sound families
  change that one.
- On a kit, EDIT opens on the list of its seven sounds, with the pitch, level, pan and decay of the one chosen.
- EDIT on drums and synths shows the same small squares as the other pages, instead of numbers: one for each press of EDIT.
- On a kit or on the SAMPLER, PRESETS only changes a sound on EDIT, where the keys choose which one. On another page it opens EDIT.
- EDIT on the SAMPLER: the samples are on C, C#, D, D#, E, F and F#, as when you play them, no longer on the first seven white keys.

## 0.15.0
- HOME now has three pages. Play: the keyboard, with volume, pan, pitch and solo. Mute & FX: the mutes and the choice of the track, with
  cutoff, track effect, delay and reverb. Track setup: type, pitch, voice and glide.
- Track setup can turn a drum track into a synth, a kit, or a drum again (SEQTRAK OS 2.00). It erases the track's patterns, so it
  asks first: hold HOME for 2 seconds to confirm.
- A drum track turned into a synth, here or on the SEQTRAK, gets the synths' sounds, families, EDIT pages, arpeggio, voice and glide.
- The top bar gives the new type after the name: PERC 1 (SYNTH), PERC 1 (KIT).
- Pitch now works on SYNTH 1, SYNTH 2 and DX too, and on the SAMPLER for the chosen sample.
- Glide is one knob on Track setup, from Off to 127. It only works in Mono.
- Pattern left HOME: it is on SEQ, Pattern.

## 0.13.2
- The FM-1 now connects to the SEQTRAK through a USB hub. With a power bank on the hub's power input, both stay powered for
  longer sessions. Connect only one MIDI device to the hub, the FM-1: the SEQTRAK only takes the first one plugged in.
- When the SEQTRAK is not found, GLO, Connection shows how far the USB gets and the last request received, and the FM-1 tries again by
  itself every ten seconds.
- The manual explains how to set up the hub, and what to check if the FM-1 does not connect.

## 0.13.0
- FX has six pages: Track effect, Send delay, Send reverb, Master FX1, FX2 and FX3, each with its effect and its three main settings. The
  global ones say so.
- The effect shown is the one loaded: it could be a wrong one before, such as a filter instead of a reverb.
- The settings are read from the SEQTRAK, with real values, instead of "--".
- KNOB1 offers every effect the SEQTRAK allows in that place, and switches a master effect off.
- Cutoff and Reso no longer fall back to 64 after a turn, on any page: they were read from another filter than the one the knobs move.
- FX base is gone from GLO, Connection: no longer needed.

## 0.12.0
- The two batteries, always at the top right: the FM-1's in bars, the SEQTRAK's in percent. New page GLO, Batteries: time left on the
  SEQTRAK, and an alert when one gets low.
- New page GLO, Key velocity: Fixed or Touch, with an explanation and the last note played. Display keeps the theme, and gets Glow.
- The top bar shows the MIDI channel, or EDIT's group, where it is useful.
- GLO, Project shows a folder with the project's number.
- New documentation: every menu, with its screens, and how to get the most out of the batteries.

## 0.11.2
- Mix & mute: the key of a muted track blinks faintly instead of going dark.

## 0.11.1
- Values are asked for again when a message is lost, and refreshed all the time. A project changed on the SEQTRAK is noticed.
- GLO, Connection shows how the reading goes.

## 0.11.0
- EDIT reaches every documented setting of drum and synth sounds, layer by layer.
- SEL shows pan, volume and name for each track.

## 0.10.0
- HOME has two pages: Keyboard, and Mix & mute.

## Before
- DX operators and algorithms, sample editing, key velocity, sound families, light and dark themes, activity bars, pattern copy, power-on
  animation.
