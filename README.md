<h1 align="center">SEQTRAK Sidecar</h1>

<p align="center"><b>The screen, the knobs and the mute buttons I wanted next to my SEQTRAK.</b><br>
A firmware that turns the M-VAVE FM-1 into a hands-on controller for the Yamaha SEQTRAK.</p>

<p align="center">
<picture><source media="(prefers-color-scheme: dark)" srcset="docs/images/boot-dark.gif"><img src="docs/images/boot.gif" width="240" alt="Power-on: SEQTRAK is written, then Sidecar docks under it"></picture>
<picture><source media="(prefers-color-scheme: dark)" srcset="docs/images/home-dark.gif"><img src="docs/images/home.gif" width="240" alt="HOME while a pattern plays: one activity bar per track"></picture>
</p>

<p align="center"><b><a href="#download-and-install">Download and install</a></b> · <a href="docs/MENUS.md">Every menu</a> · <a href="docs/MANUAL.md">Manual</a> · <a href="docs/BUILDING.md">Build it yourself</a></p>

## Why

I think the SEQTRAK is brilliant. A whole groovebox in something that thin: drums, synths, FM, a sampler, effects.

But its interface can be cryptic. With no screen, some operations mean remembering combinations and counting LEDs. And on
stage, the simplest move of all, muting and unmuting tracks, is not always simple.

Yamaha's iPhone app is very good. But it is a touchscreen, and I don't like performing live with a phone.

Then there was this little M-VAVE FM-1: a screen, knobs, buttons, 27 keys, and a community that had already opened it up to
custom firmware. What if it stopped being a synth, and became **the SEQTRAK's sidecar**?

## Connect over Bluetooth or by USB-C cable

**No computer, no MIDI interface, no setting to change.** The FM-1 looks for the SEQTRAK both ways, all the time, and its screen says
how to connect until it has found it. Notes, knobs and values go through either way.

### Over Bluetooth

<p align="center">
<picture><source media="(prefers-color-scheme: dark)" srcset="docs/images/connection-bluetooth-dark.svg"><img src="docs/images/connection-bluetooth.svg" width="860" alt="The FM-1 and the SEQTRAK, connected over Bluetooth. On the SEQTRAK, hold ALL and press SWING."></picture>
</p>

On the SEQTRAK, **hold ALL and press SWING**. The FM-1 finds it and connects. Do it again each time you switch the SEQTRAK on.

**It leaves the SEQTRAK's USB-C port free: you can plug a MIDI keyboard into it.** The FM-1 keeps working alongside: its screen still
follows the SEQTRAK, and its own keys still play.

Compared with the cable, Bluetooth slows down the refresh of the display a little. The controls stay just as responsive.

The SEQTRAK takes one Bluetooth connection at a time: the FM-1 or Yamaha's app. [More in the manual](docs/MANUAL.md#over-bluetooth).

### By USB-C cable

<p align="center">
<picture><source media="(prefers-color-scheme: dark)" srcset="docs/images/connection-usb-dark.svg"><img src="docs/images/connection-usb.svg" width="860" alt="The FM-1 and the SEQTRAK, joined by one USB-C cable"></picture>
</p>

Plug one ordinary USB-C cable between the two: the SEQTRAK's port can act as a **USB host**. The cable has priority: plug it in while on
Bluetooth, and the FM-1 goes over to it.

> [!NOTE]
> Through this cable the SEQTRAK also powers the FM-1, so its battery runs down faster. **Start with a fully charged FM-1**. For longer
> sessions, add a USB-C hub and a power bank. **The only hub setup I got to work is SEQTRAK + FM-1 + power bank on the hub**: with a second
> MIDI device, such as a keyboard, the SEQTRAK only takes the first one plugged in. [How to set it up](docs/MANUAL.md#through-a-usb-hub).

## Two looks, like the SEQTRAK

The SEQTRAK comes in grey and orange, or in black. So does Sidecar: pick the theme that matches yours, on the Display page of GLO.

<table align="center">
<tr>
<td align="center"><img src="docs/images/theme-light.png" width="240" alt="Mute and FX page in the light theme: grey, with orange accents"></td>
<td align="center"><img src="docs/images/theme-dark.png" width="240" alt="The same page in the dark theme: black, with orange accents"></td>
</tr>
<tr>
<td align="center"><b>Light</b><br>for the grey and orange one</td>
<td align="center"><b>Dark</b><br>for the black one</td>
</tr>
</table>

## What it does

### The controls

<p align="center">
<picture><source media="(prefers-color-scheme: dark)" srcset="docs/images/controls-dark.svg"><img src="docs/images/controls.svg" width="860" alt="The FM-1's controls with Sidecar. Always the same: MASTER is the volume, SELECT the track, PRESETS the sound, ALGORITHM the page, OCT the octave or the sound families, and each of the twelve buttons its section. Depending on the page: the four knobs and the keyboard."></picture>
</p>

These never change, whatever is on screen:

| On the FM-1 | What it does |
| --- | --- |
| **MASTER** | The SEQTRAK's volume. It takes over only when it passes the current volume, so the sound never jumps. |
| **SELECT** | Chooses the active track, one of the 11. |
| **PRESETS** | Chooses the active track's sound (on EDIT for a kit or the SAMPLER, which hold seven). Hold **OCT−** or **OCT+** to go straight to a family of sounds: kicks, basses, pads, or your own sounds. |
| **ALGORITHM** | Turns the pages of the current section. |
| **The 12 buttons** under the knobs | One section each: HOME, SEL, FX, ENV, LFO, EDIT, ARP, SEQ, GLO, SAVE, and REC for pattern copy. The twelfth, PLAY, starts and stops. |

These follow the page you are on:

| On the FM-1 | What it does |
| --- | --- |
| **KNOB1 to KNOB4** | Four settings, always shown at the bottom of the screen with their names and values. |
| **The keyboard** | Plays the active track. On a few pages, its keys choose instead: tracks and mutes on Mute & FX, patterns on REC, and a sample, an FM operator or a sound layer on EDIT. |

Every section, page by page, with its screens: **[the menus](docs/MENUS.md)**.

### What you can do with them

<table>
<tr>
<td width="260"><img src="docs/images/home-mix.png" width="240" alt="Mute and FX page: eleven tracks with their volumes, two muted"></td>
<td><b>Mute like you mean it.</b> The 11 black keys are the 11 tracks. Lit: it plays. Blinking faintly: muted. The white keys choose
the active track, and the knobs set its cutoff, effect, delay and reverb.</td>
</tr>
<tr>
<td><img src="docs/images/home-keys.png" width="240" alt="Play page with volume, pan, pitch and solo"></td>
<td><b>Play, and see what you turn.</b> The keyboard plays the active track; volume, pan, pitch and solo are under your fingers, with
their names and values on screen.</td>
</tr>
<tr>
<td><img src="docs/images/copy-step.png" width="240" alt="Pattern copy: a grid of tracks and patterns"></td>
<td><b>Copy patterns without the guesswork.</b> Press REC: the screen shows tracks and patterns, and says what to press next.</td>
</tr>
<tr>
<td><img src="docs/images/type-change.png" width="240" alt="Track setup: a drum track about to become a synth"></td>
<td><b>Turn a drum track into a synth.</b> Up to seven more synth tracks, or a kit of seven sounds on one. It erases the track's patterns, so it
asks first: hold HOME to confirm.</td>
</tr>
<tr>
<td><img src="docs/images/edit-filter.png" width="240" alt="Editing the filter of a sound layer"></td>
<td><b>Go deep.</b> Envelopes, filters, LFOs, the eight layers of a synth or drum sound, the four operators of the DX track, the seven
samples: drawn, not guessed.</td>
</tr>
</table>

Also: sounds browsed by family, snapshots, an LFO, velocity on the FM-1's keys, and the time your SEQTRAK's battery should still last.

**[See every menu](docs/MENUS.md)** · [Read the manual](docs/MANUAL.md)

## Download and install

**[Get the firmware: the `.fwsc` files are in the `firmware` folder](firmware)**

I recommend [M-Flasher](https://github.com/jvitkauskas/m-flasher), a free app for Mac, Windows and Linux
([download](https://jvitkauskas.github.io/m-apps/flasher/), [guide](https://jvitkauskas.github.io/m-apps/flasher/guide/)). In this order:

1. **Back up your FM-1** with M-Flasher.
2. **Install [m-bootloader](https://github.com/jvitkauskas/m-bootloader) first**, from M-Flasher. Don't skip this one: it is your way back if
   a firmware does not start.
3. **Check that it works**: switch the FM-1 off, then hold **REC** while switching it on. M-Flasher should see it in download mode.
4. **Install the Sidecar `.fwsc`** with M-Flasher.

If something goes wrong later, hold **REC** while switching on, and use M-Flasher to install another firmware or restore your backup.
M-VAVE's official updates put the original bootloader back: install m-bootloader again after one.

> [!WARNING]
> **You flash your FM-1 at your own risk.** An unofficial firmware can leave it unable to start. m-bootloader makes recovery much
> easier, but it is no guarantee. I am not responsible for any damage, lost data or bricked device.

## Quick start

1. Install the firmware, as above.
2. Connect the two: on the SEQTRAK, hold ALL and press SWING for Bluetooth, or plug in a USB-C cable (one that carries data, not only
   charge).
3. SELECT chooses the track, ALGORITHM turns the pages, the four knobs on the right set what is on screen.
4. Press HOME a second time: mutes. A third time: the track's type and voice.

> [!TIP]
> **Out of sync?** I sometimes see MIDI sync problems between the two: values that no longer match, controls without effect.
> Switch **both** devices off, then on again.

## Where it stands

I made this for fun, and I use it with my own SEQTRAK. It is shared as it is: I don't necessarily plan to develop it
further. Fork it, change it, make it yours.

Not every function has been checked on real hardware. The manual lists the [known unknowns](docs/MANUAL.md#known-unknowns). Some
messages, such as pattern copy, are not documented by Yamaha: **try them first on a project you can lose.**

## Thanks

- [fm1-base](https://github.com/charlesvestal/fm1-base) by Charles Vestal and its contributors, and
  [felucca-bsp](https://github.com/hugelton/felucca-bsp) by Leo Kuroshita: everything that makes custom FM-1 firmware possible.
- [seqtrak-docs](https://github.com/jaeggerr/seqtrak-docs) by Jaeger: the SEQTRAK's MIDI, documented and tested with great patience.

## Licence

[MPL-2.0](LICENSE), like fm1-base and felucca-bsp. fm1-base's other parts keep their own licences (`base/LICENSING.md`).

An independent hobby project, by VNA. Not affiliated with, endorsed or supported by Yamaha or M-VAVE. SEQTRAK is a trademark of Yamaha
Corporation; other names belong to their owners.
