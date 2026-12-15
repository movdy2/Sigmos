// Session model + text format: the `.sigmos` file round-trips, and bad files are rejected.
#include "Report.h"
#include "Session.h"

#include <cstdlib>
#include <map>

#include <iostream>
#include <string>

namespace {

int failures = 0;

#define CHECK(condition)                                                                           \
    do {                                                                                           \
        if (!(condition)) {                                                                        \
            ++failures;                                                                            \
            std::cerr << "FAIL line " << __LINE__ << ": " #condition "\n";                         \
        }                                                                                          \
    } while (0)

#define CHECK_EQUAL(actual, expected)                                                              \
    do {                                                                                           \
        const std::string value_ = (actual);                                                       \
        const std::string wanted_ = (expected);                                                    \
        if (value_ != wanted_) {                                                                   \
            ++failures;                                                                            \
            std::cerr << "FAIL line " << __LINE__ << ": got '" << value_ << "' wanted '" << wanted_ \
                      << "'\n";                                                                    \
        }                                                                                          \
    } while (0)

bool contains(const std::string& text, const std::string& fragment) {
    return text.find(fragment) != std::string::npos;
}

void testRuns() {
    sigmos::Session session;
    CHECK(session.runCount() == 0);
    CHECK(session.recent(5).empty());

    const sigmos::RunRecord& first = session.addRun("Hypothesis test", "n = 36 · t-test", "p = 0.0095");
    CHECK(first.id == 1);
    session.addRun("Probability Lab", "Normal μ = 100 σ = 15", "P(X ≤ 115) = 0.8413");
    const sigmos::RunRecord& third = session.addRun("Calculator", "1.96*sqrt(9.65^2/36)", "3.1526");
    CHECK(third.id == 3);
    CHECK(session.runCount() == 3);

    const std::vector<sigmos::RunRecord> recent = session.recent(2);
    CHECK(recent.size() == 2);
    CHECK(recent.front().id == 3);
    CHECK(recent.back().id == 2);

    CHECK(session.removeRun(2));
    CHECK(!session.removeRun(2));
    CHECK(session.runCount() == 2);

    const sigmos::RunRecord& fourth = session.addRun("Probability Lab", "Poisson λ = 3", "P(X = 2) = 0.2240");
    CHECK(fourth.id == 4);   // ids never reuse a removed id
}

void testRoundTrip() {
    sigmos::Session session;
    session.setTitle("lab_04 · t-test and notes");
    session.setNotes("Mean score rose to 82.4.\nSecond line with a tab\tinside.");
    session.addEquation({"Standard error", "SE = s/\\sqrt{n}"});
    session.addEquation({"Test statistic", "t = \\frac{\\bar{x} - \\mu_0}{s/\\sqrt{n}}"});
    session.addRun("Hypothesis test", "n = 36, s = 9.6522, μ0 = 78", "t = 2.7455 · p = 0.0095", true);
    session.addRun("Calculator", "bad input", "input error", false);
    session.setLastExport("/tmp/sigmos-report.md");

    const std::string text = session.toText();
    CHECK(contains(text, "sigmos-session 1"));
    CHECK(contains(text, "run\t1"));

    sigmos::Session restored;
    std::string error;
    CHECK(sigmos::Session::fromText(text, restored, &error));
    CHECK(error.empty());
    CHECK_EQUAL(restored.title(), session.title());
    CHECK_EQUAL(restored.notes(), session.notes());
    CHECK_EQUAL(restored.lastExport(), session.lastExport());
    CHECK(restored.equations().size() == 2);
    CHECK_EQUAL(restored.equations()[1].title, "Test statistic");
    CHECK(restored.runCount() == 2);
    CHECK(!restored.runs()[1].valid);

    // Re-serialising the parsed session reproduces the file byte for byte.
    CHECK_EQUAL(restored.toText(), text);

    // A restored session keeps counting ids where the file stopped.
    const sigmos::RunRecord& next = restored.addRun("Calculator", "2+2", "4");
    CHECK(next.id == 3);
}

void testBadInput() {
    sigmos::Session session;
    std::string error;

    CHECK(!sigmos::Session::fromText("", session, &error));
    CHECK(contains(error, "empty"));

    CHECK(!sigmos::Session::fromText("something else\n", session, &error));
    CHECK(contains(error, "header"));

    CHECK(!sigmos::Session::fromText("sigmos-session 1\nmystery\t1\n", session, &error));
    CHECK(contains(error, "unknown entry"));
    CHECK(session.runCount() == 0);   // untouched on failure
}

void testSlug() {
    CHECK_EQUAL(sigmos::Session::slug("Lab 04 · t-test"), "lab-04-t-test");
    CHECK_EQUAL(sigmos::Session::slug("   "), "session");
    CHECK_EQUAL(sigmos::Session::slug("A/B"), "a-b");
}

void testReports() {
    sigmos::Session session;
    session.setTitle("lab_04");
    session.setNotes("Notes body");
    session.addEquation({"Standard error", "SE = s/\\sqrt{n}"});
    session.addRun("Hypothesis test", "n = 36 · t-test", "p = 0.0095");

    const std::string markdown = sigmos::sessionMarkdown(session, "2026-12-12 22:41");
    CHECK(contains(markdown, "# SIGMOS"));
    CHECK(contains(markdown, "Notes body"));
    CHECK(contains(markdown, "SE = s/\\sqrt{n}"));
    CHECK(contains(markdown, "sqrt(n)"));
    CHECK(contains(markdown, "| 1 | Hypothesis test |"));

    const std::string text = sigmos::sessionPlainText(session, "2026-12-12 22:41");
    CHECK(contains(text, "SIGMOS · SESSION REPORT"));
    CHECK(contains(text, "#1  Hypothesis test"));
    CHECK(contains(text, "input  n = 36 · t-test"));
    CHECK(text.find('<') == std::string::npos);   // never HTML

    sigmos::Session empty;
    CHECK(contains(sigmos::sessionPlainText(empty, ""), "No run saved yet"));
}

/// Sets or (with a null value) removes an environment variable. `_putenv_s` takes an empty string to
/// remove one and rejects a null pointer, which is not the same contract as `unsetenv`.
void setEnvironment(const char* name, const char* value) {
#if defined(_WIN32)
    _putenv_s(name, value != nullptr ? value : "");
#else
    if (value != nullptr) {
        setenv(name, value, 1);
    } else {
        unsetenv(name);
    }
#endif
}

void testBuildLabelPin() {
    // The screenshot modes pin the build label; the report has to honour it, or every commit would
    // render a different metadata line and no baseline could match.
    setEnvironment("SIGMOS_BUILD_COMMIT", "pinned-commit");
    sigmos::Session session;
    const std::string text = sigmos::sessionPlainText(session, "2026-06-13 12:00");
    CHECK(text.find("pinned-commit") != std::string::npos);
    setEnvironment("SIGMOS_BUILD_COMMIT", nullptr);
    const std::string live = sigmos::sessionPlainText(session, "2026-06-13 12:00");
    CHECK(live.find("pinned-commit") == std::string::npos);
}

} // namespace

void testRunsCsv() {
    sigmos::Session session;
    session.setTitle("Lab 04");
    session.addRun("Hypothesis test", "n = 36 \u00b7 t-test", "p = 0.0095 \u00b7 REJECT H0", true);
    session.addRun("Analysis", "x = 1,2,3", "quotes \"inside\"", false);

    const std::string csv = sigmos::runsCsv(session);
    CHECK(csv.rfind("id,area,input,result,valid", 0) == 0);
    CHECK(csv.find("Hypothesis test,n = 36") != std::string::npos);
    CHECK(csv.find("true") != std::string::npos && csv.find("false") != std::string::npos);
    // A field with a comma and one with quotes are both quoted the RFC 4180 way.
    CHECK(csv.find("\"x = 1,2,3\"") != std::string::npos);
    CHECK(csv.find("\"quotes \"\"inside\"\"\"") != std::string::npos);
    CHECK(sigmos::runsCsv(sigmos::Session{}) == "id,area,input,result,valid\n");
    sigmos::Session simple;
    simple.addRun("Calculator", "1+1", "2", true);
    CHECK(sigmos::runsCsv(simple) == "id,area,input,result,valid\n1,Calculator,1+1,2,true\n");
    sigmos::Session multiline;
    multiline.addRun("Analysis", "first\nsecond", "a;b", false);
    CHECK(sigmos::runsCsv(multiline)
          == "id,area,input,result,valid\n1,Analysis,\"first\nsecond\",a;b,false\n");
}

void testPayload() {
    // Encoding survives the punctuation the payload itself uses.
    const std::string encoded = sigmos::encodePayload(
        {{"kind", "t"}, {"n", "36"}, {"note", "a;b=c%d"}, {"empty", ""}});
    CHECK(encoded == "kind=t;n=36;note=a%3Bb%3Dc%25d;empty=");

    std::map<std::string, std::string> fields;
    CHECK(sigmos::decodePayload(encoded, fields));
    CHECK(fields.at("kind") == "t");
    CHECK(fields.at("note") == "a;b=c%d");
    CHECK(fields.at("empty").empty());
    CHECK(sigmos::payloadValue(fields, "n", "?") == "36");
    CHECK(sigmos::payloadValue(fields, "missing", "?") == "?");

    CHECK(!sigmos::decodePayload("", fields));
    CHECK(!sigmos::decodePayload("no-equals-here", fields));

    // A run keeps its payload through the session file, and a payload-free run still round-trips.
    sigmos::Session session;
    session.addRun("Hypothesis test", "n = 36", "p = 0.0095", true, encoded);
    session.addRun("Calculator", "1 + 1", "2");
    sigmos::Session loaded;
    std::string error;
    CHECK(sigmos::Session::fromText(session.toText(), loaded, &error));
    CHECK(loaded.runs().size() == 2);
    CHECK(loaded.runs()[0].payload == encoded);
    CHECK(loaded.runs()[1].payload.empty());
    CHECK(loaded.toText() == session.toText());
}

void testStrictPayloads() {
    std::map<std::string, std::string> fields = {{"preserved", "untouched"}};
    const auto before = fields;
    for (const std::string text : {"", "plain", "=value", "a=1;broken", "a=1;;b=2", ";a=1",
                                  "a=1;;", "a=1;a=2", "a=b=c", "a=%", "a=%2", "a=%ZZ",
                                  "a=%20", "a=1;%ZZ=b", "a%3B=1;a%3b=2"}) {
        CHECK(!sigmos::decodePayload(text, fields));
        CHECK(fields == before);
    }
    CHECK(sigmos::decodePayload("a=1;", fields));
    CHECK(fields.size() == 1 && fields.at("a") == "1");
    CHECK(sigmos::decodePayload("key%3bpart=semi%3bcolon%3dvalue%25;empty=", fields));
    CHECK(fields.at("key;part") == "semi;colon=value%");
    CHECK(fields.at("empty").empty());
    const std::vector<std::pair<std::string, std::string>> original = {
        {"key;=%", "a;b=c%3B"}, {"Arabic", "احتمال"}, {"lines", "line1\nline2\tend"}};
    CHECK(sigmos::decodePayload(sigmos::encodePayload(original), fields));
    CHECK(fields.size() == original.size());
    for (const auto& pair : original) CHECK(fields.at(pair.first) == pair.second);
}

int main() {
    testBuildLabelPin();
    testRuns();
    testRoundTrip();
    testBadInput();
    testSlug();
    testReports();
    testRunsCsv();
    testPayload();
    testStrictPayloads();

    if (failures == 0) {
        std::cout << "test_session: all checks passed\n";
        return 0;
    }
    std::cerr << "test_session: " << failures << " failure(s)\n";
    return 1;
}
