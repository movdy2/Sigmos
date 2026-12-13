#!/usr/bin/env bash
# Unpacks a .deb built by `cpack -G DEB` and fails unless every installed file is inside it.
# Usage: packaging/check-deb.sh build/sigmos_0.3.0_amd64.deb
set -euo pipefail

deb="${1:?usage: check-deb.sh <package.deb>}"
if [ ! -f "$deb" ]; then
    echo "::error::no package at $deb"
    exit 1
fi

listing=$(mktemp)
trap 'rm -f "$listing"' EXIT
dpkg-deb --contents "$deb" | tee "$listing"

# The binary, the data folder it reads beside itself, the menu entry, the icon and the stylesheet.
for path in ./usr/bin/Sigmos \
            ./usr/bin/data/lab04_scores.csv \
            ./usr/share/applications/sigmos.desktop \
            ./usr/share/icons/hicolor/scalable/apps/sigmos.svg \
            ./usr/share/sigmos/sigmos.qss; do
    if ! grep -q -- "$path" "$listing"; then
        echo "::error::the package is missing $path"
        exit 1
    fi
done

sha256sum "$deb"
