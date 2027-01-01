#!/usr/bin/env bash
set -euo pipefail

NAME=conducteo

# Directories.
SOURCE_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
VERSION="$(tr -d '[:space:]' < "$SOURCE_DIR/VERSION")"

BUILD_DIR="$SOURCE_DIR/build-appimage"
APPDIR="$BUILD_DIR/Conducteo.AppDir"
TOOLS_DIR="${XDG_CACHE_HOME:-$HOME/.cache}/conducteo/appimage-tools"

OUTPUT="$SOURCE_DIR/${NAME}-${VERSION}-x86_64.AppImage"

# Tools.
LINUXDEPLOY="$TOOLS_DIR/linuxdeploy.AppImage"
QT_PLUGIN="$TOOLS_DIR/linuxdeploy-plugin-qt.AppImage"
APPIMAGETOOL="$TOOLS_DIR/appimagetool.AppImage"

mkdir -p "$TOOLS_DIR"

# Download tools if missing.
download_tool() {
    local filename="$1"
    local url="$2"

    if [ ! -f "$TOOLS_DIR/$filename" ]; then
        echo "Downloading $filename..."

        curl -fL --retry 3 \
            "$url" \
            -o "$TOOLS_DIR/$filename.tmp"

        mv "$TOOLS_DIR/$filename.tmp" "$TOOLS_DIR/$filename"
        chmod +x "$TOOLS_DIR/$filename"
    fi
}

echo "=== Download AppImage tools ==="

download_tool "linuxdeploy.AppImage" \
    "https://github.com/linuxdeploy/linuxdeploy/releases/download/continuous/linuxdeploy-x86_64.AppImage"

download_tool "linuxdeploy-plugin-qt.AppImage" \
    "https://github.com/linuxdeploy/linuxdeploy-plugin-qt/releases/download/continuous/linuxdeploy-plugin-qt-x86_64.AppImage"

download_tool "appimagetool.AppImage" \
    "https://github.com/AppImage/appimagetool/releases/download/continuous/appimagetool-x86_64.AppImage"

# Check Qt 6.
echo "=== Check Qt 6 ==="

QMAKE="$(command -v qmake6 || true)"

if [ -z "$QMAKE" ]; then
    echo "ERROR: qmake6 not found."
    exit 1
fi

echo "Using Qt $("$QMAKE" -query QT_VERSION)"

# Check Qt Wayland plugins.
QT_PLUGINS_DIR="$("$QMAKE" -query QT_INSTALL_PLUGINS)"

for plugin in libqwayland-egl.so libqwayland-generic.so; do
    if [ ! -f "$QT_PLUGINS_DIR/platforms/$plugin" ]; then
        echo "ERROR: Missing Qt plugin: $plugin"
        echo "Install qt6-wayland."
        exit 1
    fi
done

# Build.
echo "=== Configure Conducteo $VERSION ==="

cmake -S "$SOURCE_DIR" -B "$BUILD_DIR" \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_INSTALL_PREFIX=/usr \
    -DCONDUCTEO_USE_BUNDLED_DEPS=OFF

echo "=== Build Conducteo ==="

JOBS=$(( $(nproc) - 2 ))
(( JOBS < 1 )) && JOBS=1

cmake --build "$BUILD_DIR" --parallel "$JOBS"

# Install into AppDir.
echo "=== Create AppDir ==="

rm -rf "$APPDIR"

DESTDIR="$APPDIR" \
    cmake --install "$BUILD_DIR"

# Licenses.
install -Dm644 -t "$APPDIR/usr/share/doc/conducteo" "$SOURCE_DIR/LICENSE" "$SOURCE_DIR/THIRD-PARTY-LICENSES"

# Deploy libraries.
echo "=== Deploy dependencies ==="

export PATH="$TOOLS_DIR:$PATH"
export QMAKE

export EXTRA_PLATFORM_PLUGINS="libqwayland-egl.so;libqwayland-generic.so"

"$LINUXDEPLOY" \
    --appdir "$APPDIR" \
    --executable "$APPDIR/usr/bin/conducteo" \
    --plugin qt

# Check Wayland plugins.
echo "=== Check Wayland deployment ==="

for plugin in libqwayland-egl.so libqwayland-generic.so; do
    if ! find "$APPDIR" -type f -name "$plugin" | grep -q .; then
        echo "ERROR: $plugin was not bundled."
        exit 1
    fi
done

# Generate AppImage.
echo "=== Generate AppImage ==="

rm -f "$OUTPUT"

ARCH=x86_64 "$APPIMAGETOOL" \
    "$APPDIR" \
    "$OUTPUT"

chmod +x "$OUTPUT"

echo "=== Done ==="
echo "AppImage: $OUTPUT"

sha256sum "$OUTPUT"
