#!/usr/bin/env lua
-- Sigmos architecture guard (Lua 5.3+, standard library only).
--
--   lua tools/check_layering.lua --root . $(find src tools -type f)
--
-- ctest calls it with the source list CMake already knows, so no Lua file-system module and no
-- shell helper is required. Rules:
--   1. src/core and src/data never include Qt (they must build with -DSIGMOS_BUILD_GUI=OFF).
--   2. src/core never reaches into src/ui, and src/data never touches Qt widgets or printing.
--   3. No PHY104/optics leftovers.
--   4. No HTML/JS: the UI and the reports are native Qt/C++ (no web views, no browser mirror).
--   5. tools/ holds Lua only - no Python or shell helper scripts.
--   6. src/ui is made of Qt Designer .ui forms (AUTOUIC), at least one of them.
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
            print("usage: lua tools/check_layering.lua [--root DIR] FILE...")
            os.exit(0)
        else
            files[#files + 1] = arg[i]
        end
        i = i + 1
    end
end

if #files == 0 then
    print("check_layering.lua: no files given")
    print("usage: lua tools/check_layering.lua [--root DIR] FILE...")
    os.exit(2)
end

if root:sub(-1) == "/" then
    root = root:sub(1, -2)
end

local violations = 0
local scanned = 0
local forms = 0
local luaTools = 0

local function violation(message)
    violations = violations + 1
    print("VIOLATION  " .. message)
end

local function extensionOf(path)
    return path:match("%.([%w]+)$") or ""
end

local function relative(path)
    if path:sub(1, #root) == root then
        local trimmed = path:sub(#root + 2)
        if trimmed ~= "" then
            return trimmed
        end
    end
    return path
end

local function readFile(path)
    local file = io.open(path, "r")
    if not file then
        return nil
    end
    local content = file:read("*a")
    file:close()
    return content
end

local function isSource(path)
    local extension = extensionOf(path)
    return extension == "cpp" or extension == "h" or extension == "hpp"
end

local function inLayer(path, layer)
    if path:find("/" .. layer .. "/", 1, true) then
        return true
    end
    return path:sub(1, #layer + 1) == layer .. "/"
end

local rules = {
    { layer = "src/core", needles = { "#include <Q", '#include "Q', "QString", "QWidget" },
      rule = "core must stay Qt-free" },
    { layer = "src/core", needles = { "../ui/", "MainWindow", "WorkbenchPage" },
      rule = "core must not depend on the UI" },
    { layer = "src/data", needles = { "#include <Q", '#include "Q', "QString", "QWidget" },
      rule = "data must stay Qt-free" },
    { layer = "src/data", needles = { "MainWindow", "WorkbenchPage", "QPrinter" },
      rule = "data must not depend on the UI" },
    { layer = "src", needles = { "phy104", "PHY104", "Snell", "wavelength", "OpticalAssistant" },
      rule = "no PHY104 optics leftovers" },
    { layer = "src", needles = { "<html", "<!DOCTYPE", "QWebEngineView", "setHtml(" },
      rule = "no HTML/web UI or reports" },
}

for _, path in ipairs(files) do
    local extension = extensionOf(path)

    if extension == "ui" then
        forms = forms + 1
    end
    if inLayer(path, "tools") and extension == "lua" then
        luaTools = luaTools + 1
    end

    if extension == "html" or extension == "htm" or extension == "js" then
        violation(relative(path) .. " is a web asset; Sigmos is a native Qt application")
    end
    if inLayer(path, "tools") and (extension == "py" or extension == "sh" or extension == "pl") then
        violation(relative(path) .. " is not a Lua tool (tools/ is Lua only)")
    end

    if isSource(path) then
        scanned = scanned + 1
        local content = readFile(path)
        if content then
            local lineNumber = 0
            for line in content:gmatch("[^\n]*") do
                lineNumber = lineNumber + 1
                for _, rule in ipairs(rules) do
                    if inLayer(path, rule.layer) then
                        for _, needle in ipairs(rule.needles) do
                            local at = line:find(needle, 1, true)
                            if at then
                                violation(string.format("%s:%d (%s): %s",
                                    relative(path), lineNumber, rule.rule, line))
                            end
                        end
                    end
                end
            end
        end
    end
end

-- Every form must be a Designer file processed by AUTOUIC, never a hand-edited ui_*.h.
local uiCMake = io.open(root .. "/src/ui/CMakeLists.txt", "r")
if uiCMake then
    local content = uiCMake:read("*a")
    uiCMake:close()
    if not content:find("AUTOUIC", 1, true) then
        violation("src/ui/CMakeLists.txt must enable AUTOUIC")
    end
    if content:find("ui_", 1, true) then
        violation("src/ui must not reference generated ui_* headers")
    end
end
if luaTools == 0 then
    violation("no Lua helper script found in tools/")
end

if violations > 0 then
    print(string.format("check_layering.lua: %d violation(s) over %d C++ files",
                        violations, scanned))
    os.exit(1)
end

print(string.format("check_layering.lua: architecture OK (%d C++ files, %d .ui forms, %d Lua tools)",
                    scanned, forms, luaTools))
os.exit(0)
