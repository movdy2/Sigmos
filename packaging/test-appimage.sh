#!/usr/bin/env bash
# Regression checks for the assembly script, not a substitute for real linuxdeploy smoke in CI.
set -euo pipefail
source_dir="$(cd -- "${1:-$(dirname -- "${BASH_SOURCE[0]}")/..}" && pwd)"
fixture="$(mktemp -d)"
trap 'rm -rf -- "$fixture"' EXIT
mkdir -p "$fixture/bin" "$fixture/build tree/src/core" "$fixture/output folder" "$fixture/elsewhere"
touch "$fixture/build tree/CMakeCache.txt"
printf 'inline constexpr const char* kVersion = "9.8.7";\n' > "$fixture/build tree/src/core/version.h"

cat > "$fixture/bin/cmake" <<'CMAKE'
#!/usr/bin/env bash
set -euo pipefail
[ "$1" = --install ]
[ -f "$2/CMakeCache.txt" ]
[ "$3" = --prefix ]
prefix="$4"
mkdir -p "$prefix/bin" "$prefix/share/applications" "$prefix/share/icons/hicolor/scalable/apps"
mkdir -p "$prefix/share/doc/sigmos"
printf 'fixture notice\n' > "$prefix/share/doc/sigmos/NOTICE"
printf 'Omar Ali\n' > "$prefix/share/doc/sigmos/AUTHORS"
cat > "$prefix/bin/Sigmos" <<'APP'
#!/bin/sh
printf '%s\n' "$@"
APP
chmod +x "$prefix/bin/Sigmos"
CMAKE

cat > "$fixture/bin/linuxdeploy" <<'DEPLOY'
#!/usr/bin/env bash
set -euo pipefail
[ "$VERSION" = 9.8.7 ]
[ "$APPIMAGE_EXTRACT_AND_RUN" = 1 ]
[ "$NO_STRIP" = 1 ]
[ "$1" = --appdir ]
[ -x "$2/AppRun" ]
[ -f "$2/sigmos.svg" ]
[ -f "$2/usr/share/doc/sigmos/NOTICE" ]
grep -Fxq 'Omar Ali' "$2/usr/share/doc/sigmos/AUTHORS"
case "${DEPLOY_MODE:-success}" in
    fail) exit 42 ;;
    empty) exit 0 ;;
    multiple) touch first.AppImage second.AppImage ;;
    success) printf 'new fixture image\n' > Sigmos-fixture.AppImage ;;
    *) exit 99 ;;
esac
DEPLOY
chmod +x "$fixture/bin/cmake" "$fixture/bin/linuxdeploy"
export PATH="$fixture/bin:$PATH"
script="$source_dir/packaging/build-appimage.sh"
build="$fixture/build tree"
output="$fixture/output folder"
# Caller cwd must not determine where the desktop entry/icon come from.
cd "$fixture/elsewhere"
printf 'unrelated download\n' > "$output/unrelated.AppImage"
printf 'unrelated checksum\n' > "$output/unrelated.AppImage.sha256"
"$script" "$build" "$output" > "$fixture/success.log" 2>&1
(cd "$output" && sha256sum -c Sigmos-fixture.AppImage.sha256)
[ -x "$output/Sigmos-fixture.AppImage" ]
[ "$(cat "$output/unrelated.AppImage")" = 'unrelated download' ]
[ "$(cat "$output/unrelated.AppImage.sha256")" = 'unrelated checksum' ]
[ "$("$output/AppDir/AppRun" 'argument with spaces' '--smoke')" = $'argument with spaces\n--smoke' ]
cp "$output/Sigmos-fixture.AppImage.sha256" "$fixture/expected.sha256"

expect_failure() {
    local label="$1"
    shift
    if "$@" > "$fixture/failure.log" 2>&1; then
        echo "unexpected success: $label"
        exit 1
    fi
}
for mode in fail empty multiple; do
    expect_failure "$mode deploy" env DEPLOY_MODE="$mode" "$script" "$build" "$output"
    # Old output is not accepted as a new image, nor damaged by failed deployment.
    cmp "$fixture/expected.sha256" "$output/Sigmos-fixture.AppImage.sha256"
    (cd "$output" && sha256sum -c Sigmos-fixture.AppImage.sha256)
    [ -d "$output/AppDir" ]
done
if find "$output" -maxdepth 1 -name '.sigmos-image.*' | grep -q .; then
    echo 'temporary deployment output leaked'
    exit 1
fi
expect_failure 'missing build' "$script" "$fixture/missing" "$output"
rm "$build/src/core/version.h"
expect_failure 'missing version header' "$script" "$build" "$output"
printf 'inline constexpr const char* kVersion = "bad";\n' > "$build/src/core/version.h"
expect_failure 'invalid version' "$script" "$build" "$output"
printf 'inline constexpr const char* kVersion = "9.8.7";\ninline constexpr const char* kVersion = "1.2.3";\n' > "$build/src/core/version.h"
expect_failure 'ambiguous version' "$script" "$build" "$output"
echo 'AppImage assembly regression checks passed (cmake install and linuxdeploy mocked)'
