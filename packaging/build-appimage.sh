#!/usr/bin/env bash
# Builds a single-file AppImage from a configured build tree.
#
# Usage: packaging/build-appimage.sh [build-dir] [output-dir]
#
# The install tree becomes the AppDir (`cmake --install`), the Qt libraries and plugins are collected
# by linuxdeploy's Qt plugin, and the result is one executable file that runs on any x86-64 glibc
# distribution without installing anything. `linuxdeploy` and `linuxdeploy-plugin-qt` must be on
# PATH (the release workflow downloads them); the AppDir is kept so a failed run can be inspected.
set -euo pipefail

build_dir="${1:-build}"
out_dir="${2:-dist}"
version="$(sed -n 's/^project(Sigmos VERSION \([0-9.]*\).*/\1/p' CMakeLists.txt)"
appdir="$out_dir/AppDir"

if [ ! -f "$build_dir/CMakeCache.txt" ]; then
    echo "::error::no configured build tree at $build_dir"
    exit 1
fi

rm -rf "$appdir"
mkdir -p "$appdir" "$out_dir"

# The layout the install rules already describe: bin/Sigmos with data/ beside it, the menu entry and
# a scalable icon.
cmake --install "$build_dir" --prefix "$appdir/usr" --strip
install -m 0644 packaging/sigmos.desktop "$appdir/usr/share/applications/sigmos.desktop"
install -m 0644 assets/icons/sigmos.svg "$appdir/usr/share/icons/hicolor/scalable/apps/sigmos.svg"
install -m 0644 assets/icons/sigmos.svg "$appdir/sigmos.svg"

cat > "$appdir/AppRun" <<'APPRUN'
#!/bin/sh
HERE="$(dirname "$(readlink -f "$0")")"
exec "$HERE/usr/bin/Sigmos" "$@"
APPRUN
chmod +x "$appdir/AppRun"

if ! command -v linuxdeploy >/dev/null 2>&1; then
    echo "::error::linuxdeploy is not on PATH; the AppDir is ready at $appdir"
    exit 1
fi

# linuxdeploy writes the AppImage into the working directory and names it after the version below.
cd "$out_dir"
rm -f ./*.AppImage
APPIMAGE_EXTRACT_AND_RUN=1 NO_STRIP=1 version="$version" \
    linuxdeploy --appdir "$(basename "$appdir")" --plugin qt --output appimage \
    --desktop-file "$(basename "$appdir")/usr/share/applications/sigmos.desktop" \
    --icon-file "$(basename "$appdir")/usr/share/icons/hicolor/scalable/apps/sigmos.svg"
cd - >/dev/null

appimage="$(find "$out_dir" -maxdepth 1 -name '*.AppImage' -print -quit)"
if [ -z "$appimage" ]; then
    echo "::error::linuxdeploy produced no AppImage"
    exit 1
fi
chmod +x "$appimage"
sha256sum "$appimage" | tee "$appimage.sha256"
echo "built $appimage"
