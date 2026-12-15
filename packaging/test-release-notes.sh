#!/usr/bin/env bash
# Exercise the actual CLI, including exit status, stderr and absence of partial notes on failure.
set -euo pipefail
lua="${1:?usage: test-release-notes.sh <lua> <source-dir>}"
source_dir="${2:?usage: test-release-notes.sh <lua> <source-dir>}"
script="$source_dir/tools/release_notes.lua"
fixture="$(mktemp -d)"
trap 'rm -rf -- "$fixture"' EXIT
cat > "$fixture/CHANGELOG.md" <<'NOTES'
# Changes

```markdown
## [0.3.0]
This is an example, not release notes.
```

## [0.3.0] - 2026-12-14

### Fixed
- A real fix.

## Appendix
This must not be published as part of the release.
NOTES
printf '### Fixed\n- A real fix.\n' > "$fixture/expected"
"$lua" "$script" v0.3.0 "$fixture/CHANGELOG.md" > "$fixture/stdout" 2> "$fixture/stderr"
cmp "$fixture/expected" "$fixture/stdout"
[ ! -s "$fixture/stderr" ]
"$lua" "$script" 0.3.0 "$fixture/CHANGELOG.md" > "$fixture/stdout" 2> "$fixture/stderr"
cmp "$fixture/expected" "$fixture/stdout"

expect_status() {
    local expected="$1"
    shift
    local actual=0
    "$lua" "$script" "$@" > "$fixture/stdout" 2> "$fixture/stderr" || actual=$?
    if [ "$actual" -ne "$expected" ] || [ -s "$fixture/stdout" ] || [ ! -s "$fixture/stderr" ]; then
        echo "release notes CLI: expected exit $expected with stderr only, got $actual"
        cat "$fixture/stdout" "$fixture/stderr"
        exit 1
    fi
}
expect_status 2
expect_status 2 v0.3
expect_status 2 v0.3.0 "$fixture/CHANGELOG.md" unexpected
expect_status 2 --self-test unexpected
expect_status 1 v0.3.0 "$fixture/missing.md"
expect_status 1 v0.3.0 "$fixture"
expect_status 1 v9.9.9 "$fixture/CHANGELOG.md"
printf '## [0.3.0]\nFirst\n## [0.3.0]\nSecond\n' > "$fixture/duplicate.md"
expect_status 1 v0.3.0 "$fixture/duplicate.md"
printf '## [0.3.0]\n```\nUnfinished example\n' > "$fixture/unfinished.md"
expect_status 1 v0.3.0 "$fixture/unfinished.md"
printf '## [0.3.0]\n\n## Appendix\nNot release notes\n' > "$fixture/empty.md"
expect_status 1 v0.3.0 "$fixture/empty.md"
echo 'Release-notes CLI output and failure regression checks passed'
