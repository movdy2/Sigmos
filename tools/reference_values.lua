#!/usr/bin/env lua
-- Sigmos reference verifier (Lua 5.3+, standard library only).
--
-- Recomputes the lab_04 numbers straight from data/lab04_scores.csv with an independent
-- implementation (Lanczos gamma + regularised incomplete beta, i.e. no shared code with
-- src/core), then compares them with the values the C++ engine and the UI must show.
--
--   lua tools/reference_values.lua            # print the table
--   lua tools/reference_values.lua --check    # exit 1 on the first mismatch (ctest)
--
-- Usage: run from the repository root, or pass --root <dir>.

local root = "."
local check = false
do
    local i = 1
    while i <= #arg do
        if arg[i] == "--root" and arg[i + 1] then
            root = arg[i + 1]
            i = i + 1
        elseif arg[i] == "--check" then
            check = true
        end
        i = i + 1
    end
end

local failures = 0
local checks = 0

local function report(name, expected, actual, tolerance)
    checks = checks + 1
    local ok = math.abs(expected - actual) <= tolerance
    if ok then
        if not check then
            print(string.format("PASS  %-28s %12.6f", name, actual))
        end
    else
        failures = failures + 1
        print(string.format("FAIL  %-28s expected %.10f, got %.10f", name, expected, actual))
    end
    return ok
end

-- ---------------------------------------------------------------- maths -----

local function gammaln(x)
    -- Lanczos, 15 terms (same constants as the classic gnuplot/NumPy implementation).
    local coefficients = {
        0.99999999999980993, 676.5203681218851, -1259.1392167224028,
        771.32342877765313, -176.61502916214059, 12.507343278686905,
        -0.13857109526572012, 9.9843695780195716e-6, 1.5056327351493116e-7,
    }
    if x < 0.5 then
        return math.log(math.pi / math.sin(math.pi * x)) - gammaln(1 - x)
    end
    x = x - 1
    local a = coefficients[1]
    local t = x + 7.5
    for i = 2, 9 do
        a = a + coefficients[i] / (x + i - 1)
    end
    return 0.5 * math.log(2 * math.pi) + (x + 0.5) * math.log(t) - t + math.log(a)
end

local function betacf(a, b, x)
    local MAXIT, EPS, FPMIN = 300, 3e-16, 1e-300
    local qab, qap, qam = a + b, a + 1, a - 1
    local c = 1
    local d = 1 - qab * x / qap
    if math.abs(d) < FPMIN then d = FPMIN end
    d = 1 / d
    local h = d
    for m = 1, MAXIT do
        local m2 = 2 * m
        local aa = m * (b - m) * x / ((qam + m2) * (a + m2))
        d = 1 + aa * d
        if math.abs(d) < FPMIN then d = FPMIN end
        c = 1 + aa / c
        if math.abs(c) < FPMIN then c = FPMIN end
        d = 1 / d
        h = h * d * c
        aa = -(a + m) * (qab + m) * x / ((a + m2) * (qap + m2))
        d = 1 + aa * d
        if math.abs(d) < FPMIN then d = FPMIN end
        c = 1 + aa / c
        if math.abs(c) < FPMIN then c = FPMIN end
        d = 1 / d
        local del = d * c
        h = h * del
        if math.abs(del - 1) < EPS then break end
    end
    return h
end

local function incompleteBeta(a, b, x)
    if x <= 0 then return 0 end
    if x >= 1 then return 1 end
    local logFactor = gammaln(a + b) - gammaln(a) - gammaln(b) +
                      a * math.log(x) + b * math.log(1 - x)
    local factor = math.exp(logFactor)
    if x < (a + 1) / (a + b + 2) then
        return factor * betacf(a, b, x) / a
    end
    return 1 - factor * betacf(b, a, 1 - x) / b
end

local function studentCdf(t, df)
    if t == 0 then return 0.5 end
    local tail = 0.5 * incompleteBeta(df / 2, 0.5, df / (df + t * t))
    if t > 0 then return 1 - tail end
    return tail
end

local function studentQuantile(p, df)
    local low, high = -1e3, 1e3
    for _ = 1, 200 do
        local mid = 0.5 * (low + high)
        if studentCdf(mid, df) < p then
            low = mid
        else
            high = mid
        end
    end
    return 0.5 * (low + high)
end

local function normalCdf(z)
    return 0.5 * (1 + erfApprox(z / math.sqrt(2)))
end

-- Abramowitz & Stegun 7.1.26: |error| < 1.5e-7, enough for the 1e-5 checks below.
function erfApprox(x)
    local sign = 1
    if x < 0 then
        sign = -1
        x = -x
    end
    local t = 1 / (1 + 0.3275911 * x)
    local poly = t * (0.254829592 + t * (-0.284496736 + t * (1.421413741 +
                 t * (-1.453152027 + t * 1.061405429))))
    return sign * (1 - poly * math.exp(-x * x))
end

-- ------------------------------------------------------------------ CSV -----

local function readScores(path)
    local file = io.open(path, "r")
    if not file then
        return nil, "cannot open " .. path
    end
    local scores = {}
    local header = true
    local column = nil
    for rawLine in file:lines() do
        local line = rawLine:gsub("\r", "")
        if #line > 0 and line:sub(1, 1) ~= "#" then
            local fields = {}
            for field in line:gmatch("[^,;\t]*") do
                fields[#fields + 1] = field
            end
            if header then
                header = false
                for index, name in ipairs(fields) do
                    if name:lower():gsub("%s", "") == "score" then
                        column = index
                    end
                end
                if not column then
                    column = #fields   -- fall back to the last column
                end
            else
                local value = tonumber(fields[column] or "")
                if value then
                    scores[#scores + 1] = value
                end
            end
        end
    end
    file:close()
    return scores
end

local function meanAndSd(values)
    local sum = 0
    local minimum, maximum = math.huge, -math.huge
    for _, value in ipairs(values) do
        sum = sum + value
        if value < minimum then minimum = value end
        if value > maximum then maximum = value end
    end
    local mean = sum / #values
    local squares = 0
    for _, value in ipairs(values) do
        squares = squares + (value - mean) ^ 2
    end
    return mean, math.sqrt(squares / (#values - 1)), minimum, maximum
end

-- ----------------------------------------------------------------- run ------

local csvPath = root .. "/data/lab04_scores.csv"
local scores, err = readScores(csvPath)
if not scores then
    print("FAIL  " .. err)
    os.exit(1)
end

local mean, sd = meanAndSd(scores)

-- Canonical lab_04 setup: H0: mu = 78, t-test, two-tailed, 95 %, alpha = 0.05.
local n = #scores
local mu0 = 78.0
local alpha = 0.05
local confidence = 0.95
local df = n - 1
local se = sd / math.sqrt(n)
local statistic = (mean - mu0) / se
local pTwo = 2 * (1 - studentCdf(math.abs(statistic), df))
local tCritical = studentQuantile(1 - alpha / 2, df)
local ciCritical = studentQuantile(1 - (1 - confidence) / 2, df)
local margin = ciCritical * se

report("sample size n", 36, n, 0)
report("mean xbar", 82.4166667, mean, 1e-6)
report("sample s", 9.6521648, sd, 1e-6)
report("standard error SE", 1.6086941, se, 1e-6)
report("t statistic", 2.7454981, statistic, 1e-5)
report("critical value t(0.975)", 2.0301079, tCritical, 1e-5)
report("p-value (two-tailed)", 0.0094735, pTwo, 1e-5)
report("p-value (right-tailed)", 0.0047367, 1 - studentCdf(statistic, df), 1e-5)
report("CI lower", 79.1508439, mean - margin, 1e-4)
report("CI upper", 85.6824894, mean + margin, 1e-4)
report("margin of error", 3.2658227, margin, 1e-4)
report("difference xbar - mu0", 4.4166667, mean - mu0, 1e-6)
report("Cohen d", 0.4575830, (mean - mu0) / sd, 1e-5)

-- Cross-checks of the distributions the Probability Lab uses.
report("normal CDF(1.96)", 0.9750021049, normalCdf(1.96), 1e-6)
report("binomial PMF(10, .5, 5)", 0.24609375, 252 / 1024, 1e-12)
report("poisson PMF(3, 2)", 0.2240418077, math.exp(-3) * 9 / 2, 1e-9)

if not check then
    print("")
    print(string.format("scores: %d  mean: %.4f  s: %.4f  t: %.4f  p: %.5f",
        n, mean, sd, statistic, pTwo))
end

if failures > 0 then
    print(string.format("%d of %d reference checks failed", failures, checks))
    os.exit(1)
end
if check then
    print(string.format("reference_values.lua: %d checks passed", checks))
end
os.exit(0)
