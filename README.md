# CarlinhoOS

CarlinhoOS is a source copy derived from KolibriOS. This directory contains
the complete operating-system source snapshot, including the available
submodule contents. It retains KolibriOS's compact x86 kernel and native
program format; the original build instructions are in [`build.txt`](build.txt).

The default image uses the CarlinhoOS wallpaper and the existing Yaru Dark
window skin. Original license and attribution files remain in this tree.
GitHub Actions builds the English, Russian, and Spanish images from
`.github/workflows/build.yml` and publishes them as workflow artifacts.

[![Build CarlinhoOS](https://github.com/davidelgado28/Carlinho-OS/actions/workflows/build.yml/badge.svg)](https://github.com/davidelgado28/Carlinho-OS/actions/workflows/build.yml)
[![License](https://img.shields.io/badge/License-GPL%202.0-green)](./COPYING.TXT)
[![Build system](https://git.kolibrios.org/KolibriOS/kolibrios/actions/workflows/build.yaml/badge.svg)](https://git.kolibrios.org/KolibriOS/kolibrios/actions)

KolibriOS is a hobby operating system for x86-compatible computers, which is currently being developed by a small but passionate team of enthusiasts.

Its kernel, most drivers, and many programs are written entirely in [FASM](https://flatassembler.net/) assembly language, making them very compact and lean on system resources.

Based on [MenuetOS](https://www.menuetos.net/), it uses its own standards and is NOT fully POSIX or UNIX compliant.

## Website

Visit the [official KolibriOS website](https://kolibrios.org) for more information, downloads, and documentation.

## Contributing

We would appreciate any participation in the project and always welcome new users and contributors.

Detailed instructions for the contribution process can be found in the [contributing guide](./CONTRIBUTING.md).

Common list of tasks, issues and enhancement proposals can be found on [this page](https://git.kolibrios.org/KolibriOS/kolibrios/issues).

## Special thanks

The KolibriOS team expresses special thanks to the author of the 32-bit **MenuetOS**, [Ville Turjanmaa](https://www.menuetos.net/contact.htm). We also want to note that all **MenuetOS** copyrights have been preserved.
