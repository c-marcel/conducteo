**What is conducteo ?**

conducteo is a free software for thermal bridges computations according to EN 10211 standard.

**What license is applied ?**

conducteo is a free software released under the GPLv3 license.

**How to install conducteo ?**

Download & execute conducteo installers for Microsoft Windows, Mac OS X or Linux Debian.

**How to build conducteo ?**

Requirements:

- CMake
- c++ compiler
- Qt 6 (+ Qt6 SVG)
- (Windows only) NSIS: Nullsoft Scriptable Install System

**Libraries dependencies**

conducteo uses the following dependencies:

- Qt 6
- Eigen
- tinyxml (version 1)
- dxflib
- libzip
- zlib
- nlohmann-json

**Microsoft Windows build steps**

1. Download dependencies:
    - Eigen: https://gitlab.com/libeigen/eigen
    - dxflib: https://qcad.org/en/90-dxflib
    - tinyxml: https://sourceforge.net/projects/tinyxml
    - zlib: https://zlib.net/
    - libzip: https://github.com/nih-at/libzip
    - nlohmann-json: https://github.com/nlohmann/json
    
2. Extract dependencies

3. Build zlib with CMake (Release configuration). The build produces z.lib and z.dll in the same folder: keep them together, the installer embeds the z.dll found next to z.lib.

4. Build libzip with CMake and zlib outputs (ZLIB_LIBRARY and ZLIB_INCLUDE_DIR):
    - use a multi-configuration generator (Visual Studio or Ninja Multi-Config) and build the Release configuration, so that lib/Release/zip.lib exists in the libzip build directory
    - build libzip as a static library (BUILD_SHARED_LIBS=OFF) and disable the optional features conducteo does not use: ENABLE_BZIP2=OFF, ENABLE_LZMA=OFF, ENABLE_ZSTD=OFF, ENABLE_WINDOWS_CRYPTO=OFF (conducteo only needs deflate; if bzip2, for example, is found on the machine, libzip enables it and conducteo fails to link with unresolved BZ2_* symbols; Windows crypto only adds a dependency on bcrypt.dll)
    - copy zipconf.h, generated in the libzip build directory, next to zip.h in the libzip sources (lib folder)

5. Set CMake variables:
    - EIGEN_ROOT_DIRECTORY: directory containing Eigen folder with headers
    - DXFLIB_ROOT_DIRECTORY: directory containing dxflib
    - TINYXML_ROOT_DIRECTORY: directory containing tinyxml
    - LIBZIP_ROOT_DIRECTORY: directory containing zip.h and zipconf.h (directly or in its lib folder)
    - LIBZIP_BUILD_DIRECTORY: libzip build directory (must contain lib/Release/zip.lib)
    - ZLIB_LIBRARY: path to z.lib (z.dll must be in the same folder)
    - JSON_ROOT_DIRECTORY: directory containing nlohmann-json (must contain nlohmann/json.hpp)

6. Build conducteo in Release configuration, then create the installer from the build directory with `cpack -G NSIS` (NSIS must be available in the PATH).
