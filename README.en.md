# conducteo

*[Version française](README.md)*

**conducteo is free software for the two-dimensional numerical simulation of thermal bridges**, in accordance with the EN 10211 standard. It has been developed since 2009 and runs on Windows, macOS and Linux.

![Temperature field at the junction between an insulated wall and a window frame, computed with conducteo](documentation/readme/conducteo.png)

## Features

- Steady-state computation of heat flows, temperatures, linear thermal transmittances (ψ-values), U-values and equivalent thermal conductivities
- Window frames (EN 10077-2), floors in contact with the ground (EN 13370), thermal transmittance (EN 6946)
- Thermal bridges between more than two environments
- Condensation risk analysis using the Glaser method
- Import of DXF files and THERM models
- Calculation reports in PDF and DocX formats

The user interface and the materials database are available in French and English. Most of the documentation is in French for now.

## Installation

Installers for Windows and macOS, and the AppImage for Linux, are available in the "Releases" section of this page.

On Debian (testing and sid), conducteo is part of the distribution:

```bash
sudo apt install conducteo
```

## Documentation

- [Quick start](install/documentation/quickstart_en.pdf)
- [User manual](install/documentation/documentation.pdf) (in French)
- [Tutorial](install/documentation/tutorial.pdf) (in French)

## Validation

The results of conducteo are compared with published or independent references:

- the validation cases of the EN 10211 and EN 10077-2 standards;
- calculations made with THERM and TRISCO;
- the tabulated values of the French RT 2012 regulation.

Details are given in the [validation report](install/documentation/validations.pdf) (in French). These checks are also automated, and anyone can run them.

## Contributing

**conducteo is maintained, and is looking for co-maintainers** to keep it alive and evolving.

You do not need to be a programmer to help. You can:

- report a problem or suggest an idea;
- translate the documentation into English;
- test new versions on Windows, macOS or Linux;
- suggest new validation cases;
- fix or develop, in C++ and Qt.

The [CONTRIBUTING](CONTRIBUTING.md) file (in French) explains how to build conducteo and how the code is organized.

To get started, or just to talk about it, [open an issue](https://github.com/conducteo/conducteo/issues). Messages in English or French are welcome.

## Authors and license

conducteo was created by Clément MARCEL, with the help of the people listed in the [AUTHORS](AUTHORS) file. The version history is in the [CHANGELOG](CHANGELOG.md) (in French).

conducteo is released under the [GNU GPL version 3](LICENSE) or later. The licenses of the libraries it uses are listed in [THIRD-PARTY-LICENSES](THIRD-PARTY-LICENSES).
