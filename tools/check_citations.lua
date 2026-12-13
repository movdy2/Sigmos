#!/usr/bin/env lua
-- Sigmos citation guard (Lua 5.3+, standard library only).
--
--   lua tools/check_citations.lua --root .
--
-- The course text is written from two textbooks, and every chapter says which one it follows
-- (`chapter.reference` in src/core/StudyContent.cpp, e.g. "Walpole 9e, ch. 9"). This check keeps
-- that honest:
--
--   1. Every chapter carries a reference.
--   2. The reference names one of the books the bibliography in docs/FORMULAS.md introduces, so a
--      chapter cannot cite a source the documentation never mentions.
--   3. The reference names a locator: `ch. <n>` or `§<n>[.<n>]`, optionally with `.<n>` or a
--      `, p. <n>` tail.
--
-- Exits 1 on a violation, 2 when the files cannot be read.

local root = "."
do
    local i = 1
    while i <= #arg do
        if arg[i] == "--root" and arg[i + 1] then
            root = arg[i + 1]
            i = i + 1
        elseif arg[i] == "--help" or arg[i] == "-h" then
            print("usage: lua tools/check_citations.lua [--root DIR]")
            os.exit(0)
        end
        i = i + 1
    end
end

if root:sub(-1) == "/" then
    root = root:sub(1, -2)
end

local function readFile(path)
    local handle = io.open(path, "rb")
    if not handle then
        return nil
    end
    local content = handle:read("*a")
    handle:close()
    return content
end

local source = readFile(root .. "/src/core/StudyContent.cpp")
local formulas = readFile(root .. "/docs/FORMULAS.md")
if not source then
    print("error: cannot read src/core/StudyContent.cpp")
    os.exit(2)
end
if not formulas then
    print("error: cannot read docs/FORMULAS.md")
    os.exit(2)
end

-- The bibliography: every author surname the reference section names.
local bibliography = formulas:match("\n## Bibliography(.*)$")
if not bibliography then
    print("VIOLATION  docs/FORMULAS.md has no '## Bibliography' section")
    os.exit(1)
end

local books = {}
for line in bibliography:gmatch("[^\n]+") do
    -- `match`, not `gmatch`: an anchored pattern is not a scan.
    local surname = line:match("^%*%s+([%a][%a%-]+)")
    if surname then
        books[#books + 1] = surname:lower()
    end
end
if #books == 0 then
    print("VIOLATION  the bibliography names no book")
    os.exit(1)
end

local function bookMatches(surname)
    for _, book in ipairs(books) do
        if surname:lower() == book then
            return true
        end
    end
    return false
end

local violations = 0
local function violation(message)
    violations = violations + 1
    print("VIOLATION  " .. message)
end

-- Every `chapter.reference = "..."` in the catalogue, with the chapter it belongs to.
local references = 0
local chapters = 0
local pendingTitle = nil
for line in source:gmatch("[^\n]+") do
    local title = line:match('chapter%.title%s*=%s*"([^"]*)"')
    if title then
        pendingTitle = title
        chapters = chapters + 1
    end
    local reference = line:match('chapter%.reference%s*=%s*"([^"]*)"')
    if reference then
        references = references + 1
        local surname, edition, locator = reference:match("^(%a[%a%-&%. ]-)%s+(%d+e),%s*(.+)$")
        if not surname then
            violation(("chapter %q: %q is not '<book> <edition>e, <locator>'"):format(
                pendingTitle or "?", reference))
        else
            if not bookMatches((surname:gsub("%s+$", ""))) then
                violation(("chapter %q cites %q, which the bibliography does not list (%s)")
                              :format(pendingTitle or "?", surname, table.concat(books, ", ")))
            end
            if not (locator:match("^ch%.%s*%d+") or locator:match("^§%d") or
                    locator:match("^ch%. %d+")) then
                violation(("chapter %q: %q carries no chapter or section locator"):format(
                    pendingTitle or "?", reference))
            end
        end
    end
end

if chapters == 0 then
    violation("no chapters were parsed from src/core/StudyContent.cpp")
end
if references < chapters then
    violation(("%d chapter(s) but only %d reference(s)"):format(chapters, references))
end

if violations > 0 then
    print(("check_citations.lua: %d violation(s)"):format(violations))
    os.exit(1)
end

print(("check_citations.lua: citations OK (%d chapters, %d references, %d books)")
          :format(chapters, references, #books))
