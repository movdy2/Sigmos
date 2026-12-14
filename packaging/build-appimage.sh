#!/usr/bin/env bash
# Usage: packaging/build-appimage.sh [build-dir] [output-dir]
# Assemble with linuxdeploy + its Qt plugin. Keep AppDir for inspection after a failed run.
set -euo pipefail

source_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
build_dir="${1:-build}"
out_dir="${2:-dist}"

if [ ! -f "$build_dir/CMakeCache.txt" ]; then
    echo "::error::no configured build tree at $build_dir"
    exit 1
fi
build_dir="$(cd -- "$build_dir" && pwd)"
version_header="$build_dir/src/core/version.h"
if [ ! -f "$version_header" ]; then
    echo "::error::no generated version header at $version_header"
    exit 1
fi
version="$(awk -F '"' '/kVersion =/ {print $2}' "$version_header")"
if [[ ! "$version" =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]]; then
    echo "::error::invalid version in $version_header"
    exit 1
fi

mkdir -p -- "$out_dir"
out_dir="$(cd -- "$out_dir" && pwd)"
appdir="$out_dir/AppDir"
rm -rf -- "$appdir"
mkdir -p -- "$appdir"

cmake --install "$build_dir" --prefix "$appdir/usr" --strip
install -m 0644 "$source_dir/packaging/sigmos.desktop" "$appdir/usr/share/applications/sigmos.desktop"
install -m 0644 "$source_dir/assets/icons/sigmos.svg" "$appdir/usr/share/icons/hicolor/scalable/apps/sigmos.svg"
install -m 0644 "$source_dir/assets/icons/sigmos.svg" "$appdir/sigmos.svg"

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

# The output plugin writes into its working directory. Isolate this run so stale or unrelated
# AppImages cannot be mistaken for its output, and never delete a user's other downloads.
work_dir="$(mktemp -d "$out_dir/.sigmos-image.XXXXXX")"
trap 'rm -rf -- "$work_dir"' EXIT
(
    cd -- "$work_dir"
    APPIMAGE_EXTRACT_AND_RUN=1 NO_STRIP=1 VERSION="$version" \
        linuxdeploy --appdir "$appdir" --plugin qt --output appimage \
        --desktop-file "$appdir/usr/share/applications/sigmos.desktop" \
        --icon-file "$appdir/usr/share/icons/hicolor/scalable/apps/sigmos.svg"
)
mapfile -t images < <(find "$work_dir" -maxdepth 1 -type f -name '*.AppImage' -print)
if [ "${#images[@]}" -ne 1 ]; then
    echo "::error::linuxdeploy must produce exactly one AppImage (found ${#images[@]})"
    exit 1
fi
image_name="$(basename -- "${images[0]}")"
chmod +x "${images[0]}"
(cd -- "$work_dir" && sha256sum -- "$image_name") > "$work_dir/$image_name.sha256"
mv -f -- "${images[0]}" "$out_dir/$image_name"
mv -f -- "$work_dir/$image_name.sha256" "$out_dir/$image_name.sha256"
cat "$out_dir/$image_name.sha256"
echo "built $out_dir/$image_name"
