#!/usr/bin/env lua
-- Sigmos session fixture generator (Lua 5.3+, standard library only).
--
--   lua tools/session_fixture.lua --out /tmp/demo.sigmos
--   lua tools/session_fixture.lua --check        # round-trip the writer below
--
-- Writes the same text format src/core/Session.cpp reads (`key<TAB>value`), so the Session page
-- can be exercised without clicking through the UI, and a broken writer is caught by --check.

local out = nil
local check = false
do
    local i = 1
    while i <= #arg do
        if arg[i] == "--out" and arg[i + 1] then
            out = arg[i + 1]
            i = i + 1
        elseif arg[i] == "--check" then
            check = true
        end
        i = i + 1
    end
end

local function escape(text)
    local escaped = text:gsub("\\", "\\\\")
    escaped = escaped:gsub("\n", "\\n")
    escaped = escaped:gsub("\t", "\\t")
    return escaped
end

local function unescape(text)
    local result = {}
    local i = 1
    while i <= #text do
        local character = text:sub(i, i)
        if character == "\\" and i < #text then
            local nextCharacter = text:sub(i + 1, i + 1)
            if nextCharacter == "n" then
                result[#result + 1] = "\n"
            elseif nextCharacter == "t" then
                result[#result + 1] = "\t"
            elseif nextCharacter == "\\" then
                result[#result + 1] = "\\"
            else
                result[#result + 1] = nextCharacter
            end
            i = i + 2
        else
            result[#result + 1] = character
            i = i + 1
        end
    end
    return table.concat(result)
end

local equations = {
    { "Standard error", "SE = s/\\sqrt{n}" },
    { "Test statistic", "t = \\frac{\\bar{x} - \\mu_0}{s/\\sqrt{n}}" },
    { "Confidence interval", "CI = \\bar{x} \\pm t_{1-\\alpha/2} \\cdot SE" },
}

local runs = {
    { 1, "Hypothesis test", "lab04_scores.csv · n = 36 · t-test · two-tailed",
      "t = 2.7455 · p = 0.0095 · CI [79.1508, 85.6825] · REJECT H0", true },
    { 2, "Probability Lab", "Normal mu = 100 sigma = 15 · x = 115",
      "P(X <= 115) = 0.8413 · z = 1.0000", true },
    { 3, "Probability Lab", "Binomial n = 10 p = 0.5 · k = 5",
      "P(X = 5) = 0.2461 · P(X <= 5) = 0.6230", true },
    { 4, "Calculator", "1.96*sqrt(9.65^2/36)", "3.152666667", true },
    { 5, "Hypothesis test", "manual entry · sigma = 0", "input error", false },
}

local function build()
    local lines = {}
    lines[#lines + 1] = "sigmos-session 1"
    lines[#lines + 1] = "title\t" .. escape("lab_04 demo session")
    lines[#lines + 1] = "notes\t" .. escape(
        "Mean score 82.4167 against mu0 = 78.\n" ..
        "SE = 1.6087, t = 2.7455, p = 0.0095 at alpha = 0.05.")
    lines[#lines + 1] = "export\t" .. escape("")
    for _, equation in ipairs(equations) do
        lines[#lines + 1] = "equation\t" .. escape(equation[1]) .. "\t" .. escape(equation[2])
    end
    for _, run in ipairs(runs) do
        lines[#lines + 1] = table.concat({
            "run",
            tostring(run[1]),
            escape(run[2]),
            escape(run[3]),
            escape(run[4]),
            run[5] and "1" or "0",
        }, "\t")
    end
    return table.concat(lines, "\n") .. "\n"
end

local function parse(text)
    local parsed = { equations = {}, runs = {} }
    local first = true
    for line in text:gmatch("[^\n]*") do
        if first then
            if line ~= "sigmos-session 1" then
                return nil, "missing header"
            end
            first = false
        elseif line ~= "" then
            local fields = {}
            for field in (line .. "\t"):gmatch("(.-)\t") do
                fields[#fields + 1] = field
            end
            if fields[1] == "title" then
                parsed.title = unescape(fields[2] or "")
            elseif fields[1] == "notes" then
                parsed.notes = unescape(fields[2] or "")
            elseif fields[1] == "export" then
                parsed.export = unescape(fields[2] or "")
            elseif fields[1] == "equation" then
                parsed.equations[#parsed.equations + 1] =
                    { unescape(fields[2] or ""), unescape(fields[3] or "") }
            elseif fields[1] == "run" then
                parsed.runs[#parsed.runs + 1] = {
                    tonumber(fields[2]) or 0,
                    unescape(fields[3] or ""),
                    unescape(fields[4] or ""),
                    unescape(fields[5] or ""),
                    fields[6] == "1",
                }
            else
                return nil, "unknown entry " .. tostring(fields[1])
            end
        end
    end
    return parsed
end

local text = build()

if check then
    local parsed, error = parse(text)
    if not parsed then
        print("session_fixture.lua: " .. error)
        os.exit(1)
    end
    if #parsed.runs ~= #runs or #parsed.equations ~= #equations then
        print("session_fixture.lua: round-trip lost entries")
        os.exit(1)
    end
    if parsed.title ~= "lab_04 demo session" then
        print("session_fixture.lua: title did not round-trip")
        os.exit(1)
    end
    if parsed.notes:find("\n") == nil then
        print("session_fixture.lua: notes newline did not round-trip")
        os.exit(1)
    end
    if parsed.runs[#runs][5] ~= false then
        print("session_fixture.lua: invalid run flag did not round-trip")
        os.exit(1)
    end
    print(string.format("session_fixture.lua: %d runs and %d equations round-trip",
                        #parsed.runs, #parsed.equations))
    os.exit(0)
end

if not out then
    io.write(text)
    os.exit(0)
end

local file, error = io.open(out, "w")
if not file then
    print("session_fixture.lua: " .. tostring(error))
    os.exit(1)
end
file:write(text)
file:close()
print("session_fixture.lua: wrote " .. out)
os.exit(0)
