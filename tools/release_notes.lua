#!/usr/bin/env lua
-- Extract one exact version from CHANGELOG.md, respecting ATX sections and fenced examples.
-- Usage: lua tools/release_notes.lua v0.3.0 [CHANGELOG.md]
local function visibleLine(line)
    local spaces = line:match("^( *)")
    if #spaces > 3 then return nil end -- four-space indented code is not a heading/fence
    return line:sub(#spaces + 1)
end

local function fenceRun(line)
    local run, tail = line:match("^(`+)(.*)$")
    if not run then run, tail = line:match("^(~+)(.*)$") end
    if run and #run >= 3 then return run, tail end
end

local function section(content, version)
    content = content:gsub("^\239\187\191", "") -- UTF-8 BOM
    local found, collecting, lines = 0, false, {}
    local fence, fenceLength, fenceInSection = nil, 0, false
    for raw in (content .. "\n"):gmatch("([^\n]*)\n") do
        local line = raw:gsub("\r$", "")
        local visible = visibleLine(line)
        local run, tail
        if visible then run, tail = fenceRun(visible) end
        if fence then
            if collecting then lines[#lines + 1] = line end
            if run and run:sub(1, 1) == fence and #run >= fenceLength and tail:match("^%s*$") then
                fence = nil
            end
        elseif run and (run:sub(1, 1) ~= "`" or not tail:find("`", 1, true)) then
            fence, fenceLength, fenceInSection = run:sub(1, 1), #run, collecting
            if collecting then lines[#lines + 1] = line end
        else
            local hashes, title
            if visible then hashes, title = visible:match("^(#+)[ \t]+(.-)%s*$") end
            if hashes and #hashes <= 2 then
                collecting = false
                local heading, suffix
                if #hashes == 2 then heading, suffix = title:match("^%[([^%]]+)%](.*)$") end
                if heading == version and (suffix == "" or suffix:match("^%s")) then
                    found = found + 1
                    collecting = true
                end
            elseif collecting then
                lines[#lines + 1] = line
            end
        end
    end
    if fence and fenceInSection then return nil, "unterminated fenced block in release notes" end
    local body = table.concat(lines, "\n"):match("^%s*(.-)%s*$")
    if found ~= 1 or not body or body == "" then
        return nil, "expected one non-empty changelog section for " .. version
    end
    return body .. "\n"
end

if arg[1] == "--self-test" and #arg == 1 then
    local fixture = "# Changes\n\n## [Unreleased]\nFuture\n\n## [0.3.0] - date\n\n### Added\n- Sheet\n\n## [0.2.0]\nOld\n"
    assert(section(fixture, "0.3.0") == "### Added\n- Sheet\n")
    assert(not section(fixture, "0.3"))
    assert(not section("## [0.3.0]\n\n", "0.3.0"))
    assert(not section(fixture .. "## [0.3.0]\nDuplicate\n", "0.3.0"))
    assert(section(fixture:gsub("\n", "\r\n"), "0.3.0") == "### Added\n- Sheet\n")
    assert(section("\239\187\191## [0.3.0]\nNotes\n", "0.3.0") == "Notes\n")
    assert(section("## [0.3.0]\nNotes\n## Appendix\nNot release notes\n", "0.3.0") == "Notes\n")
    assert(section("## [0.3.0]\nNotes\n# Appendix\nNot release notes\n", "0.3.0") == "Notes\n")
    assert(not section("## [0.3.0]junk\nWrong heading\n", "0.3.0"))
    assert(not section("    ## [0.3.0]\nIndented example only\n", "0.3.0"))
    assert(section("   ## [0.3.0] ###\nNotes\n", "0.3.0") == "Notes\n")
    for _, marker in ipairs({"```", "~~~", "````"}) do
        local example = marker .. "markdown\n## [0.3.0]\nExample, not a real release\n" .. marker .. "\n"
        assert(not section(example, "0.3.0"))
        assert(section(example .. fixture, "0.3.0") == "### Added\n- Sheet\n")
        local body = "Notes\n\n" .. example
        assert(section("## [0.3.0]\n" .. body .. "## Appendix\nSkip\n", "0.3.0") == body)
    end
    local longer = "````\n```\n## [0.3.0]\nNot a heading\n````\n"
    assert(section(longer .. fixture, "0.3.0") == "### Added\n- Sheet\n")
    assert(not section("## [0.3.0]\nNotes\n```\nunfinished\n", "0.3.0"))
    print("release_notes: all checks passed")
    os.exit(0)
end

local version = (arg[1] or ""):gsub("^v", "")
if #arg < 1 or #arg > 2 or not version:match("^%d+%.%d+%.%d+$") then
    io.stderr:write("usage: lua tools/release_notes.lua vX.Y.Z [CHANGELOG.md]\n")
    os.exit(2)
end
local file, error = io.open(arg[2] or "CHANGELOG.md", "r")
if not file then
    io.stderr:write(error .. "\n")
    os.exit(1)
end
local content, readError = file:read("*a")
file:close()
if not content then
    io.stderr:write((readError or "cannot read changelog") .. "\n")
    os.exit(1)
end
local notes, problem = section(content, version)
if not notes then
    io.stderr:write(problem .. "\n")
    os.exit(1)
end
io.write(notes)
