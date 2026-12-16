#!/usr/bin/env bash
# Check exact, regular, non-empty installed files without extracting a package onto the host.
# Usage: packaging/check-deb.sh build/sigmos_0.4.0_amd64.deb
set -euo pipefail
export LC_ALL=C

deb="${1:?usage: check-deb.sh <package.deb>}"
if [ ! -f "$deb" ]; then
    echo "::error::no package at $deb"
    exit 1
fi
listing=$(mktemp)
trap 'rm -f "$listing"' EXIT
# Escaping names and pinning time/owner formats keeps filenames out of the metadata columns.
dpkg-deb --fsys-tarfile "$deb" \
    | tar --list --verbose --numeric-owner --full-time --quoting-style=escape --file=- > "$listing"
cat "$listing"

for path in ./usr/bin/Sigmos \
            ./usr/bin/data/lab04_scores.csv \
            ./usr/bin/data/lab04_scores.sql \
            ./usr/bin/data/penguins.sql \
            ./usr/share/applications/sigmos.desktop \
            ./usr/share/icons/hicolor/scalable/apps/sigmos.svg \
            ./usr/share/sigmos/sigmos.qss \
            ./usr/share/doc/sigmos/LICENSE \
            ./usr/share/doc/sigmos/NOTICE \
            ./usr/share/doc/sigmos/Lucide-LICENSE \
            ./usr/bin/sources/iris.csv \
            ./usr/bin/sources/penguins.csv \
            ./usr/share/doc/sigmos/Inter-OFL.txt \
            ./usr/share/doc/sigmos/JetBrainsMono-OFL.txt; do
    matches=0
    valid=0
    while read -r mode owner size date time name extra; do
        if [ "$name" != "$path" ]; then continue; fi
        matches=$((matches + 1))
        # A suffix, directory, link target or similarly named backup is not the required file.
        if [[ "$mode" != -* || -n "$extra" || ! "$size" =~ ^[0-9]+$ || "$size" -eq 0 ]]; then
            continue
        fi
        if [ "$path" = ./usr/bin/Sigmos ] && [[ "$mode" != *x* ]]; then continue; fi
        valid=$((valid + 1))
    done < "$listing"
    if [ "$matches" -ne 1 ] || [ "$valid" -ne 1 ]; then
        echo "::error::the package must contain exactly one non-empty regular file $path (executable for Sigmos)"
        exit 1
    fi
done
sha256sum "$deb"
