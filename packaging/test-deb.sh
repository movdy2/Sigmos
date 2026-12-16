#!/usr/bin/env bash
# Build small real Debian packages, including misleading names that substring checks accepted.
set -euo pipefail
source_dir="$(cd -- "${1:-$(dirname -- "${BASH_SOURCE[0]}")/..}" && pwd)"
fixture="$(mktemp -d)"
trap 'rm -rf -- "$fixture"' EXIT
root="$fixture/good"
mkdir -p "$root/DEBIAN"
cat > "$root/DEBIAN/control" <<'CONTROL'
Package: sigmos-check-fixture
Version: 1.0.0
Architecture: all
Maintainer: Sigmos tests <tests@example.invalid>
Description: local package-layout fixture, never published
CONTROL
required=(usr/bin/Sigmos usr/bin/data/lab04_scores.csv usr/bin/data/lab04_scores.sql
          usr/bin/data/penguins.sql usr/share/applications/sigmos.desktop
          usr/share/icons/hicolor/scalable/apps/sigmos.svg usr/share/sigmos/sigmos.qss
          usr/bin/sources/iris.csv usr/bin/sources/penguins.csv
          usr/share/doc/sigmos/LICENSE usr/share/doc/sigmos/NOTICE
          usr/share/doc/sigmos/Lucide-LICENSE
          usr/share/doc/sigmos/Inter-OFL.txt usr/share/doc/sigmos/JetBrainsMono-OFL.txt)
for path in "${required[@]}"; do
    mkdir -p "$(dirname "$root/$path")"
    printf 'fixture content\n' > "$root/$path"
done
chmod 755 "$root/usr/bin/Sigmos"
# Extra backups must be harmless when the exact required file is also present.
printf 'backup\n' > "$root/usr/share/doc/sigmos/NOTICE.backup"
check="$source_dir/packaging/check-deb.sh"
package="$fixture/package with spaces.deb"
make_package() {
    dpkg-deb --build --root-owner-group "$1" "$package" > "$fixture/build.log" 2>&1
}
make_package "$root"
"$check" "$package" > "$fixture/check.log"

expect_bad() {
    local label="$1"
    make_package "$fixture/bad"
    if "$check" "$package" > "$fixture/check.log" 2>&1; then
        echo "unexpectedly accepted package: $label"
        exit 1
    fi
    grep -Fq '::error::the package must contain' "$fixture/check.log"
    rm -rf "$fixture/bad"
}
for path in "${required[@]}"; do
    cp -a "$root" "$fixture/bad"
    mv "$fixture/bad/$path" "$fixture/bad/$path.backup"
    expect_bad "only backup exists: $path"
done
cp -a "$root" "$fixture/bad"
mv "$fixture/bad/usr/share/sigmos/sigmos.qss" "$fixture/bad/usr/share/sigmos/sigmosXqss"
expect_bad 'regex lookalike stylesheet'
cp -a "$root" "$fixture/bad"
rm "$fixture/bad/usr/share/doc/sigmos/NOTICE"
ln -s NOTICE.backup "$fixture/bad/usr/share/doc/sigmos/NOTICE"
expect_bad 'notice symlink instead of regular file'
cp -a "$root" "$fixture/bad"
rm "$fixture/bad/usr/bin/data/lab04_scores.csv"
mkdir "$fixture/bad/usr/bin/data/lab04_scores.csv"
expect_bad 'directory instead of dataset'
cp -a "$root" "$fixture/bad"
: > "$fixture/bad/usr/bin/data/lab04_scores.csv"
expect_bad 'empty dataset'
cp -a "$root" "$fixture/bad"
chmod 644 "$fixture/bad/usr/bin/Sigmos"
expect_bad 'non-executable binary'
printf 'not a package\n' > "$package"
if "$check" "$package" > "$fixture/check.log" 2>&1; then
    echo 'unexpectedly accepted invalid package bytes'
    exit 1
fi
if "$check" "$fixture/missing.deb" > "$fixture/check.log" 2>&1; then
    echo 'unexpectedly accepted missing package'
    exit 1
fi
echo 'Debian exact-path, type, content and executable regression checks passed'
