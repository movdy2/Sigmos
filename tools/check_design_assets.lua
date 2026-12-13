#!/usr/bin/env lua
-- The design forms paint their pictures and diagrams by resource URL. A form that names a picture the
-- bundle does not carry renders an empty box and says nothing, so this guard compares the two.
--
--   lua tools/check_design_assets.lua --root . src/ui/design/*.ui
--
-- ctest calls it with the forms CMake already knows. Rules:
--   1. Every url(:/design/...) a form paints must be an alias of the design bundle.
--   2. A form must not name a prefix the bundle does not declare.
--
-- Unused aliases are reported, not failed: the export ships @2x variants no form asks for.
--
-- Exits 1 on a violation, 2 when no form was passed.

local root = "."
local forms = {}
local bundle = nil

do
    local i = 1
    while i <= #arg do
        if arg[i] == "--root" and arg[i + 1] then
            root = arg[i + 1]
            i = i + 1
        elseif arg[i] == "--bundle" and arg[i + 1] then
            bundle = arg[i + 1]
            i = i + 1
        elseif arg[i] == "--help" or arg[i] == "-h" then
            print("usage: lua tools/check_design_assets.lua [--root DIR] [--bundle QRC] FORM...")
            os.exit(0)
        elseif arg[i]:sub(-3) == ".ui" then
            forms[#forms + 1] = arg[i]
        end
        i = i + 1
    end
end

if #forms == 0 then
    print("check_design_assets.lua: no form given")
    print("usage: lua tools/check_design_assets.lua [--root DIR] [--bundle QRC] FORM...")
    os.exit(2)
end

if root:sub(-1) == "/" then
    root = root:sub(1, -2)
end
bundle = bundle or (root .. "/assets/design.qrc")

local function read(path)
    local handle = io.open(path, "rb")
    if not handle then
        return nil
    end
    local text = handle:read("*a")
    handle:close()
    return text
end

local qrc = read(bundle)
if not qrc then
    print(string.format("check_design_assets.lua: cannot read %s", bundle))
    os.exit(1)
end

-- The prefixes the bundle declares, and the alias of every file inside them.
local prefixes = {}
local aliases = {}
for prefix in qrc:gmatch('<qresource%s+prefix="([^"]*)"') do
    prefixes[prefix] = true
end
for alias in qrc:gmatch('<file%s+alias="([^"]*)"') do
    aliases[alias:sub(1, 1) == "/" and alias:sub(2) or alias] = true
end

local violations = 0
local used = {}
local usedCount = 0

for _, form in ipairs(forms) do
    local text = read(form)
    if not text then
        print(string.format("check_design_assets.lua: cannot read %s", form))
        violations = violations + 1
    else
        local name = form:gsub("^%./", "")
        for url in text:gmatch("url%(:/([^')]+)%)") do
            usedCount = usedCount + 1
            -- A URL is ::/<prefix>/<alias>; the design bundle is the one this guard owns.
            local prefix, rest = url:match("^([^/]+)/(.+)$")
            if prefix == "design" then
                used[rest] = true
                if not aliases[rest] then
                    violations = violations + 1
                    print(string.format("VIOLATION  %s paints /design/%s, which the bundle does not name",
                        name, rest))
                end
            elseif prefix and not prefixes[prefix] then
                violations = violations + 1
                print(string.format("VIOLATION  %s paints /%s/..., and no bundle declares that prefix",
                    name, prefix))
            end
        end
    end
end

local unused = {}
for alias in pairs(aliases) do
    if not used[alias] then
        unused[#unused + 1] = alias
    end
end
table.sort(unused)

if violations > 0 then
    print(string.format("check_design_assets.lua: %d violation(s)", violations))
    os.exit(1)
end

local painted = 0
for _ in pairs(used) do
    painted = painted + 1
end
local carried = 0
for _ in pairs(aliases) do
    carried = carried + 1
end

local note = ""
if #unused > 0 then
    note = string.format("; %d unused, e.g. %s", #unused, unused[1])
end
print(string.format("check_design_assets.lua: design assets OK (%d of %d aliases painted from %d forms, %d urls%s)",
    painted, carried, #forms, usedCount, note))
