#!/usr/bin/env lua
-- Version guard: the release number is written in four places by hand.
--
-- `project(Sigmos VERSION x.y.z)` in CMakeLists.txt is the truth; README.md, packaging/check-deb.sh
-- and docs/ARCHITECTURE.md each repeat it because a reader needs it where they are. Repeating a
-- number is how numbers drift - a README that says 0.2.0 beside a build that produces 0.3.0 is a
-- lie with a two-week delay - so every x.y.z in those three files has to be the one in CMakeLists.
--
-- Usage: check_versions.lua [--root DIR]

local root = "."

local function usage()
    io.write("usage: check_versions.lua [--root DIR]\n")
    os.exit(0)
end

local i = 1
while i <= #arg do
    if arg[i] == "--root" and arg[i + 1] then
        root = arg[i + 1]
        i = i + 2
    elseif arg[i] == "--help" or arg[i] == "-h" then
        usage()
    elseif arg[i]:sub(1, 2) == "--" then
        io.stderr:write("check_versions.lua: unknown argument: " .. arg[i] .. "\n")
        os.exit(2)
    else
        i = i + 1   -- a script path from the test runner, not an input
    end
end

local function readFile(path)
    local handle = io.open(path, "r")
    if not handle then
        return nil
    end
    local text = handle:read("*a")
    handle:close()
    return text
end

local cmake = readFile(root .. "/CMakeLists.txt")
if not cmake then
    io.stderr:write("check_versions.lua: cannot read CMakeLists.txt\n")
    os.exit(1)
end

local version = cmake:match("project%(Sigmos%s+VERSION%s+([%d%.]+)")
if not version then
    io.stderr:write("check_versions.lua: no project(Sigmos VERSION x.y.z) in CMakeLists.txt\n")
    os.exit(1)
end

local files = {
    "README.md",
    "packaging/check-deb.sh",
    "docs/ARCHITECTURE.md",
}

local violations = 0
for _, name in ipairs(files) do
    local text = readFile(root .. "/" .. name)
    if not text then
        io.stderr:write("check_versions.lua: cannot read " .. name .. "\n")
        os.exit(1)
    end
    -- Only the release number is judged: a tool version (SQLite 3.38.2, Lucide 1.91.0) is another
    -- fact about the project, not a claim about which release a reader is looking at.
    local found_any = {}
    for found in text:gmatch("sigmos[_-](%d+%.%d+%.%d+)") do
        found_any[#found_any + 1] = found
    end
    for found in text:gmatch("[vV](%d+%.%d+%.%d+)") do
        found_any[#found_any + 1] = found
    end
    for _, found in ipairs(found_any) do
        if found ~= version then
            violations = violations + 1
            io.write(string.format("%s: mentions %s, but CMakeLists.txt says %s\n", name, found, version))
        end
    end
end

if violations > 0 then
    io.write(string.format("check_versions.lua: %d stale version(s); the release is %s\n",
        violations, version))
    os.exit(1)
end

io.write(string.format("check_versions.lua: version %s is the same in CMakeLists.txt and %d files\n",
    version, #files))
