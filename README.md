**What is conducteo ?**

conducteo is a free software for calculating thermal bridges in accordance with the EN 10211 standard.

**What license is applied ?**

conducteo is a free software released under the GPLv3 license.

**How to install conducteo ?**

Download & execute conducteo installers for Microsoft Windows, Mac OS X or Debian Linux.

**How to build conducteo ?**

Requirements:

- CMake
- c++ compiler
- Qt 6 (+ Qt6 SVG)
- (Windows only) NSIS: Nullsoft Scriptable Install System

**Library dependencies**

conducteo uses the following dependencies:

- Qt 6
- Eigen
- tinyxml (version 1)
- dxflib
- libzip
- zlib
- nlohmann-json

**How to build conducteo**

By default, CMake sets `CONDUCTEO_USE_BUNDLED_DEPS` to:

- `ON` for Windows and macOS
- `OFF` for Linux

When enabled, conducteo uses the third-party dependencies bundled
in the `deps/` directory.

When disabled, conducteo uses system-installed libraries.

Qt 6 is always an external dependency.

The option can be overridden during CMake configuration:

`bash
cmake -S . -B build -DCONDUCTEO_USE_BUNDLED_DEPS=ON`

If any, the dependencies can be downloaded here:
- Eigen: https://gitlab.com/libeigen/eigen
- dxflib: https://github.com/qcad/qcad/tree/master/src/3rdparty/dxflib
- tinyxml: https://sourceforge.net/projects/tinyxml
- zlib: https://zlib.net/
- libzip: https://github.com/nih-at/libzip
- nlohmann-json: https://github.com/nlohmann/json

