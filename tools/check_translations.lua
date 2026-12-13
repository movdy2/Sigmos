#!/usr/bin/env lua
-- Sigmos translation guard (Lua 5.3+, standard library only).
--
--   lua tools/check_translations.lua --root . $(find src tools -type f)
--
-- Rules:
--   1. Every user-visible label of a Designer form has an entry in src/core/Localization.cpp,
--      so switching to Arabic never leaves a button or a caption in English.
--   2. Every entry is used somewhere in the sources: a translation nothing shows is a lie about
--      coverage.
--   3. An entry whose Arabic equals its English is rejected, and so is Arabic without Arabic
--      letters.
--
-- Data placeholders are listed in `allowed` with the reason they stay as they are: worked-example
-- values, keypad glyphs, shortcuts, file masks, product and course names, and mathematical
-- notation that is read left-to-right in both languages.
--
-- Exits 1 on a violation, 2 when no files were passed.

local root = "."
local files = {}
do
    local i = 1
    while i <= #arg do
        if arg[i] == "--root" and arg[i + 1] then
            root = arg[i + 1]
            i = i + 1
        elseif arg[i] == "--help" or arg[i] == "-h" then
            print("usage: lua tools/check_translations.lua [--root DIR] FILE...")
            os.exit(0)
        else
            files[#files + 1] = arg[i]
        end
        i = i + 1
    end
end

if #files == 0 then
    print("check_translations.lua: no files given")
    print("usage: lua tools/check_translations.lua [--root DIR] FILE...")
    os.exit(2)
end

if root:sub(-1) == "/" then
    root = root:sub(1, -2)
end

-- Strings that are data or symbols, never language.
local allowed = {
    ["Σ"] = "app mark",
    ["Sigmos"] = "product name",
    ["SIGMOS"] = "product name",
    ["MATH 105"] = "course code",
    ["LCD-04"] = "display tag",
    ["CSV"] = "file format",
    ["MARKDOWN + LATEX"] = "file format",
    ["— lab_04.math105"] = "document tag",
    ["—"] = "empty value",
    ["–"] = "window control",
    ["□"] = "window control",
    ["✕"] = "window control",
    ["⌫"] = "keypad glyph",
    ["π"] = "keypad glyph",
    ["√"] = "keypad glyph",
    ["−"] = "keypad operator",
    ["*"] = "keypad operator",
    ["/"] = "keypad operator",
    ["+"] = "keypad operator",
    ["="] = "keypad operator",
    ["^"] = "keypad operator",
    ["."] = "keypad decimal point",
    ["( )"] = "keypad parentheses",
    ["Ans"] = "calculator register",
    ["AC"] = "calculator key",
    ["Ans = 0"] = "calculator register",
    ["#"] = "table header index",
    ["n₁"] = "mathematical notation",
    ["n₂"] = "mathematical notation",
    ["df"] = "statistical notation",
    ["F"] = "statistical notation",
    ["R²"] = "statistical notation",
    ["X"] = "axis label",
    ["x"] = "axis label",
    ["f(x)"] = "axis label",
    ["p"] = "symbol",
    ["k"] = "symbol",
    ["n"] = "symbol",
    ["s"] = "symbol",
    ["t"] = "symbol",
    ["z"] = "symbol",
    ["r"] = "symbol",
    ["μ"] = "symbol",
    ["σ"] = "symbol",
    ["λ"] = "symbol",
    ["α"] = "symbol",
    ["P(X = x) / f(x)"] = "mathematical notation",
    ["P(X ≤ x) —"] = "mathematical notation with an empty read-out",
    ["P(X < x) —"] = "mathematical notation with an empty read-out",
    ["P(X > x) —"] = "mathematical notation with an empty read-out",
    ["n —"] = "read-out placeholder",
    ["d = —"] = "read-out placeholder",
    ["df —"] = "read-out placeholder",
    ["v0.2.0"] = "version injected by the build",
    ["lab_04 session"] = "session title from the data file",
    ["μ = 100.00  σ = 15.00"] = "worked-example subtitle",
    ["1.96*sqrt(9.6522^2/36)"] = "worked-example calculator input",
    ["3.152333333"] = "worked-example calculator result",
    ["SE = \\frac{s}{\\sqrt{n}}"] = "worked-example LaTeX",
    [ [[SE = s / √n
t = (x̄ − μ0) / SE
CI = x̄ ± t(1 − α/2, n−1) · SE]] ] = "formula card, cited material",
    ["H₀ undefined"] = "data state",
    ["t · df 35"] = "data read-out",
    ["sigmos-hypothesis.md"] = "file name",
    ["sigmos-probability.md"] = "file name",
    ["sigmos-result.csv"] = "file name",
    ["sigmos-session.md"] = "file name",
    ["/data/lab04_scores.csv"] = "data path",
    ["sin"] = "calculator function key",
    ["cos"] = "calculator function key",
    ["sqrt"] = "calculator function key",
    ["pow"] = "calculator function key",
    ["ln"] = "calculator function key",
    ["log"] = "calculator function key",
    ["exp"] = "calculator function key",
    ["abs"] = "calculator function key",
    ["ans"] = "calculator register",
    ["Ctrl+O"] = "shortcut",
    ["Ctrl+L"] = "shortcut",
    ["Ctrl+S"] = "shortcut",
    ["Ctrl+Shift+O"] = "shortcut",
    ["Ctrl+E"] = "shortcut",
    ["Ctrl+P"] = "shortcut",
    ["Ctrl+Q"] = "shortcut",
    ["Ctrl+R"] = "shortcut",
    ["Ctrl+1"] = "shortcut",
    ["F5"] = "shortcut",
}

-- Worked-example numbers on the forms: the fields start filled with the lab_04 values.
for _, number in ipairs({ "36", "82.4167", "9.6522", "78", "95", "0.05", "100", "15", "10", "0.5",
                          "3", "115", "30", "400", "0", "1", "2", "4", "5", "6", "7", "8", "9" }) do
    allowed[number] = "worked-example value"
end

local function encodeUtf8(codepoint)
    if codepoint < 0x80 then
        return string.char(codepoint)
    elseif codepoint < 0x800 then
        return string.char(0xC0 + math.floor(codepoint / 0x40), 0x80 + codepoint % 0x40)
    elseif codepoint < 0x10000 then
        return string.char(0xE0 + math.floor(codepoint / 0x1000),
                           0x80 + math.floor(codepoint / 0x40) % 0x40, 0x80 + codepoint % 0x40)
    end
    return string.char(0xF0 + math.floor(codepoint / 0x40000),
                       0x80 + math.floor(codepoint / 0x1000) % 0x40,
                       0x80 + math.floor(codepoint / 0x40) % 0x40, 0x80 + codepoint % 0x40)
end

local function decodeXml(text)
    local map = {
        ["&amp;"] = "&",
        ["&lt;"] = "<",
        ["&gt;"] = ">",
        ["&quot;"] = '"',
        ["&apos;"] = "'",
    }
    local value = text
    for entity, character in pairs(map) do
        value = value:gsub(entity:gsub("%p", "%%%0"), character)
    end
    value = value:gsub("&#(%d+);", function(code)
        return encodeUtf8(tonumber(code))
    end)
    value = value:gsub("&#x(%x+);", function(code)
        return encodeUtf8(tonumber(code, 16))
    end)
    return value
end

-- C++ literals write `\u00b7` and `\n`; the corpus is decoded so a plain substring search works.
local function decodeCpp(text)
    local value = text:gsub("\\u(%x%x%x%x)", function(code)
        return encodeUtf8(tonumber(code, 16))
    end)
    value = value:gsub("\\n", "\n")
    value = value:gsub('\\"', '"')
    value = value:gsub("\\\\", "\\")
    return value
end

local function trim(text)
    return (text:gsub("^%s+", ""):gsub("%s+$", ""))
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

local function hasArabicLetter(text)
    -- The Arabic block (U+0600..U+06FF) starts with a byte in 0xD8..0xDA.
    return text:find("[\216\217\218]") ~= nil
end

local function looksLikeLanguage(text)
    if text == "" or allowed[text] ~= nil then
        return false
    end
    if text:match("^[%d%.%-−%s%%]+$") then
        return false
    end
    if text:match("^Ctrl%+") or text:match("^F%d$") then
        return false
    end
    return text:find("%a") ~= nil
end

local violations = 0
local function violation(message)
    violations = violations + 1
    print("VIOLATION  " .. message)
end

-- The table.
local translations = {}
local source = readFile(root .. "/src/core/Localization.cpp")
if not source then
    violation("cannot read src/core/Localization.cpp")
    os.exit(1)
end
for english, arabic in source:gmatch('{"([^"\n]*)",%s*\n%s*"([^"\n]*)"%s*}') do
    if translations[english] ~= nil then
        violation("duplicate translation for: " .. english)
    end
    translations[english] = arabic
end
local translated = 0
for english, arabic in pairs(translations) do
    translated = translated + 1
    if english == arabic then
        violation("translation equals its source: " .. english)
    end
    if not hasArabicLetter(arabic) then
        violation("no Arabic letters in the translation of: " .. english)
    end
end
if translated == 0 then
    violation("no translations parsed from src/core/Localization.cpp")
end

-- Pass 1: every form label is translated; build the corpus the sources spell out.
local corpus = {}
local forms = 0
for _, path in ipairs(files) do
    local extension = path:match("%.([%w]+)$") or ""
    local content = readFile(path)
    if content ~= nil then
        if extension == "ui" and path:find("src/ui/") then
            forms = forms + 1
            for raw in content:gmatch("<string>([^<]*)</string>") do
                local text = trim(decodeXml(raw))
                if looksLikeLanguage(text) then
                    if translations[text] == nil then
                        violation(("missing Arabic for %q (%s)"):format(text, path))
                    end
                end
            end
            corpus[#corpus + 1] = decodeCpp(decodeXml(content))
        elseif extension == "cpp" or extension == "h" then
            corpus[#corpus + 1] = decodeCpp(content)
        end
    end
end

if forms == 0 then
    violation("no .ui forms were passed, so nothing was checked")
end

-- Pass 2: no dead entries. A translation nothing shows is a claim the interface cannot keep.
local haystack = table.concat(corpus, "\n")
for english in pairs(translations) do
    if not haystack:find(english, 1, true) then
        violation(("translation never used by the interface: %q"):format(english))
    end
end

if violations > 0 then
    print(("check_translations.lua: %d violation(s), %d translations"):format(violations,
                                                                             translated))
    os.exit(1)
end

print(("check_translations.lua: Arabic OK (%d strings, %d forms)"):format(translated, forms))
