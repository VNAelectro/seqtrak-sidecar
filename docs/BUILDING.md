# Building and installing

[Back to the introduction](../README.md) · [The manual](MANUAL.md)

## Installing

Use M-Flasher, with m-bootloader installed first: [the steps are on the home page](../README.md#download-and-install). At your own risk.

From the command line instead, in a copy of this repository after `./setup.sh`:

    pip3 install mido python-rtmidi
    python3 base/tools/fm1_install.py --info
    python3 base/tools/fm1_install.py app/build/sidecar.fwsc

## Building

    git clone --recurse-submodules https://github.com/VNAelectro/seqtrak-sidecar
    cd seqtrak-sidecar
    ./build.sh

The result is `app/build/sidecar.fwsc`. This needs the chip's compiler and SDK, which come from its manufacturer, JieLi:
`base/README.md` explains how to install them. On a Mac they run in Docker. If the build says that it cannot start the
toolchain container, restart Docker.

`.github/workflows/firmware.yml` is meant to do the same on GitHub (Actions, Sidecar firmware, Run workflow). **It has never
been run**, and it relies on a third-party workflow, `zvenson/fm1-build`.

## Publishing a version

Change `SIDECAR_VERSION` in `app/app.h` and add its section to `CHANGELOG.md`, then `./build.sh`, try the firmware on an FM-1, and:

    sh tools/release.sh

It replaces the `.fwsc` in `firmware/`, commits, tags, pushes, and opens the GitHub release already filled in.

## The simulator and the tests

No FM-1, no SEQTRAK and no JieLi compiler needed, only a C compiler, Python 3 and Pillow:

    pip3 install pillow
    ./build.sh --host
    sh tests/run_tests.sh

The scripts in `tests/` press buttons, turn knobs and check the MIDI that goes out. `lossy` plays against a simulated SEQTRAK that
loses up to a quarter of the messages. GitHub runs all of them on every push (`tests.yml`).

## The code

| File | Contents |
| --- | --- |
| `app/map.h` | parameters, pages, names: the whole mapping |
| `app/deep.h` | EDIT on drums and synths: settings and pages, written by `tools/gen_deep.py` |
| `app/deep.c` | reading and changing them, the layers |
| `app/seqtrak.c` | CC, SysEx |
| `app/read.c` | reading the values, again when one is lost |
| `app/fake.c` | the simulator only: a SEQTRAK that answers, with losses |
| `app/fx.h`, `app/fx.c` | the effects: the list, written by `tools/gen_fx.py`, and how they are read and changed |
| `app/screen.c` | the screens; the two themes are `THEMES`, at the top |
| `app/activity.c` | the activity bars |
| `app/family.c` | the sound families, and OCT |
| `app/user.c` | the user sounds: finds them, one place after the other |
| `app/battery.c` | the two batteries: levels, time left, alerts |
| `app/usbstat.c` | a new try on the USB while no SEQTRAK is there |
| `app/link.c` | the cable or Bluetooth: finds the SEQTRAK, and changes over by itself |
| `patches/usb-address.patch` | one change to fm1-base's USB driver, made by `build.sh`: the address is taken at once |
| `app/type.c` | the type of a drum track: Drum, Kit or Synth |
| `app/kit.c` | the seven sounds of a kit |
| `app/keys.c` | the keys' velocity |
| `app/sample.c` | the sample, or the DX operator, being edited |
| `app/copy.c` | pattern copy, 3 or 6 patterns |
| `app/master.c` | the MASTER knob |
| `app/boot.c`, `app/logo.h` | the power-on animation |
| `app/app.c` | buttons, keyboard, LFO, snapshots |
| `tests/` | simulator scripts: `./build.sh --host`, then `sh tests/run_tests.sh` |

`docs/MENUS.md` and every picture in `docs/images` (but the drawings of the cable and of the controls) are made by `tools/gen_docs.py`, in the
simulator: run it after changing a page.

`app/deep.h`, `app/fx.h` and `app/logo.h` are generated. `tools/gen_fx.py` needs the `data` folder of seqtrak-docs. `tools/gen_deep.py` needs the table `data/eq-frequency-tables.csv` of
[seqtrak-docs](https://github.com/jaeggerr/seqtrak-docs).
