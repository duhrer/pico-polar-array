# Pico Polar Array

This repository contains code to drive a set of [WS2812 ring
lights](https://nl.aliexpress.com/item/1005006533647337.html) using a
microcontroller powered by a Raspberry Pi Pico or Pico 2. The behaviour of the
lights is configured using an IR remote.

## Hardware Requirements

1. A microcontroller that uses a Pico or Pico 2 chip.
2. A set of 241-pixel WS2812 ring lights.
3. An IR receiver such as [this
   one](https://www.tinytronics.nl/nl/communicatie-en-signalen/draadloos/infrarood/hx1838-ir-ontvanger-38khz).
4. A compatible IR remote such as the "practial series ii" remote that comes
   with inexpensive "party" bulbs.

TODO: Details about wiring up the IR receiver and lights.

## Software Requirements

I currently run builds in a docker container created using the `Dockerfile`
found in the root of this repository, which itself comes from [the template
repository from which this project was
created](https://github.com/lichen-community-systems/pi-pico-project-template).

From the root of the repository, build the container using a command like:

```
podman build --tag pico-sdk .
```

You can then use commands like the following:

```
mkdir -p build
cd build
distrobox enter pico-sdk
cmake ..
make -j16
```

Once you've created binaries, flash them to a microcontroller by putting it in
bootsel mode. For the initial flash, you will need to hold the bootsel button on
the board and either reset or power cycle it.


Once the microcontroller is in bootsel mode, it will show up as a USB drive.
Copy the `.uf2` binary onto the drive, it will restart and load the binary.

The binary built here adds support for entering bootsel mode by double-tapping
the "reset" button, so for additional updates you have that option.


## Actually Using the Thing

When you power on the unit, it will pause to give you time to reset it before
powering on the lights. After this initial startup period, the startup animation
will play, after which it will enter the default mode.  You then use an IR
remote to configure everything else.

TODO: Picture of series ii remote and supported functions.

TODO: Picture of other remote and supported functions.

## License

This repository is distributed under the BSD-3 license.
