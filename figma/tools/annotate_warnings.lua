#!/usr/bin/env lua
-- Turn the compiler warnings in a build log into GitHub Actions annotations (Lua 5.3+,
-- standard library only).
--
--   lua tools/annotate_warnings.lua build.log [--limit N] [--self-test]
--
-- A warning is a line holding "warning:"; each distinct message is annotated once, in the order it
-- first appears, because the same header is reached from every translation unit that includes it.
-- The build keeps working afterwards: annotations are information, not a failure, so the tool
-- always exits 0 unless it was called wrongly.
--
-- `--self-test` runs the parser over a synthetic log and checks the annotation count, so `ctest`
-- covers this tool the way it covers the other Lua helpers.

local limit = 20
local path = nil
local self_test = false

do
    local i = 1
    while i <= #arg do
        if arg[i] == "--limit" and arg[i + 1] then
            limit = tonumber(arg[i + 1]) or limit
            i = i + 1
        elseif arg[i] == "--self-test" then
            self_test = true
        elseif arg[i] == "--help" or arg[i] == "-h" then
            print("usage: lua tools/annotate_warnings.lua <build.log> [--limit N] [--self-test]")
            os.exit(0)
        else
            path = arg[i]
        end
        i = i + 1
    end
end

local function readFile(name)
    local handle = io.open(name, "rb")
    if not handle then
        return nil
    end
    local content = handle:read("*a")
    handle:close()
    return content
end

-- Replaces bytes that are not valid UTF-8 with U+FFFD, so the annotation text stays readable when
-- the log holds a compiler's byte offset of a broken string literal.
local function validUtf8(data)
    if not data:find("[\128-\255]") then
        return data
    end
    local out, i, n = {}, 1, #data
    while i <= n do
        local byte = data:byte(i)
        local length = 1
        if byte >= 0xF0 then
            length = 4
        elseif byte >= 0xE0 then
            length = 3
        elseif byte >= 0xC0 then
            length = 2
        end
        local chunk = data:sub(i, i + length - 1)
        if #chunk == length and length > 1 and not chunk:find("[\128-\191]", 2) then
            out[#out + 1] = "\239\191\189"
            i = i + 1
        else
            out[#out + 1] = chunk
            i = i + length
        end
    end
    return table.concat(out)
end

local function trim(text)
    return (text:gsub("^%s+", ""):gsub("%s+$", ""))
end

--- A path the annotation can point at: the repository-relative tail of an absolute CI path.
local function relativePath(file)
    local tail = file:match("(/src/.*)$") or file:match("(/tests/.*)$") or
                 file:match("(/tools/.*)$")
    if tail then
        return tail:sub(2)
    end
    return file
end

--- Every distinct warning in `log`, in first-seen order: `{ file, line, message }`.
local function warnings(log)
    local seen, order = {}, {}
    for line in log:gmatch("[^\n]+") do
        local at = line:find("warning:", 1, true)
        if at then
            local message = trim(line:sub(at + #"warning:"))
            local file, number = line:match("^(.-):(%d+):%d*:?%s*warning:")
            -- "0 warnings generated" style summaries carry no location and no problem.
            if message ~= "" and not message:match("^%s*%d+ warning") and not seen[message] then
                seen[message] = true
                order[#order + 1] = {
                    file = file and relativePath(trim(file)) or nil,
                    line = number,
                    message = message,
                }
            end
        end
    end
    return order
end

local function annotate(log)
    local found = warnings(log)
    for index = 1, math.min(#found, limit) do
        local warning = found[index]
        local where = ""
        if warning.file then
            where = " file=" .. warning.file
            if warning.line then
                where = where .. ",line=" .. warning.line
            end
        end
        print("::warning" .. where .. "::" .. validUtf8(warning.message))
    end
    if #found > limit then
        print(("annotate_warnings.lua: %d further warnings not annotated (limit %d)")
                  :format(#found - limit, limit))
    end
    print(("annotate_warnings.lua: %d distinct warning(s)"):format(#found))
    return #found
end

if self_test then
    local sample = table.concat({
        "[1/9] Building CXX object src/core/CMakeFiles/sigmos_core.dir/Stats.cpp.o",
        "/src/core/Inference.cpp:36:12: warning: unused function 'rejects' [-Wunused-function]",
        "/src/core/Inference.cpp:36:12: warning: unused function 'rejects' [-Wunused-function]",
        "/src/ui/MainWindow.cpp:9:1: warning: \"signal\" is deprecated",
        "2 warnings generated.",
        "ninja: build stopped: subcommand failed.",
    }, "\n")
    local unique = warnings(sample)
    if #unique ~= 2 then
        io.stderr:write(("self-test: expected 2 distinct warnings, got %d\n"):format(#unique))
        os.exit(1)
    end
    if unique[1].message ~= "unused function 'rejects' [-Wunused-function]" then
        io.stderr:write("self-test: the first message was not trimmed as expected\n")
        os.exit(1)
    end
    if unique[1].file ~= "core/Inference.cpp" and unique[1].file ~= "src/core/Inference.cpp" then
        io.stderr:write("self-test: the location was not mapped to the repository path\n")
        os.exit(1)
    end
    if unique[1].line ~= "36" then
        io.stderr:write("self-test: the line number was not read\n")
        os.exit(1)
    end
    if warnings("2 warnings generated.")[1] ~= nil then
        io.stderr:write("self-test: the summary line was treated as a warning\n")
        os.exit(1)
    end
    print("annotate_warnings.lua: self-test OK")
    os.exit(0)
end

if not path then
    io.stderr:write("usage: lua tools/annotate_warnings.lua <build.log> [--limit N] [--self-test]\n")
    os.exit(2)
end

local log = readFile(path)
if not log then
    os.exit(0)   -- no log, nothing to annotate; this runs after a failed step
end
annotate(log)
