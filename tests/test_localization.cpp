// The Arabic interface table: complete, unique, written in Arabic, and reversible in both
// directions so a language switch never leaves a half-translated label behind.
#include "Localization.h"
#include "FormulaSheet.h"

#include <algorithm>
#include <iostream>
#include <set>
#include <string>
#include <vector>

namespace {

int failures = 0;

void check(bool condition, const std::string& what) {
    if (!condition) {
        std::cerr << "FAIL: " << what << '\n';
        ++failures;
    }
}

/// True when `text` holds at least one character in the Arabic block.
bool hasArabicLetters(const std::string& text) {
    for (std::size_t i = 0; i + 1 < text.size();) {
        const auto leadUnused = static_cast<unsigned char>(text[i]);
        (void)leadUnused;
        unsigned int codepoint = 0;
        unsigned int length = 0;
        const auto byte = static_cast<unsigned char>(text[i]);
        if ((byte & 0x80U) == 0) {
            codepoint = byte;
            length = 1;
        } else if ((byte & 0xE0U) == 0xC0U) {
            codepoint = byte & 0x1FU;
            length = 2;
        } else if ((byte & 0xF0U) == 0xE0U) {
            codepoint = byte & 0x0FU;
            length = 3;
        } else {
            codepoint = byte & 0x07U;
            length = 4;
        }
        if (length > 1) {
            for (unsigned int k = 1; k < length && i + k < text.size(); ++k) {
                codepoint = (codepoint << 6U) | (static_cast<unsigned char>(text[i + k]) & 0x3FU);
            }
        }
        if (codepoint >= 0x0600U && codepoint <= 0x06FFU) {
            return true;
        }
        i += length;
    }
    return false;
}

std::vector<std::string> placeholders(const std::string& text) {
    std::vector<std::string> found;
    for (std::size_t i = 0; i + 1 < text.size(); ++i) {
        if (text[i] == '%' && text[i + 1] >= '1' && text[i + 1] <= '9') {
            found.push_back(text.substr(i, 2));
        }
    }
    std::sort(found.begin(), found.end());
    return found;
}

void testTable() {
    for (const auto& heading : sigmos::formulaChapters(sigmos::allFormulas())) {
        const auto arabic = sigmos::localize(heading, sigmos::Language::Arabic);
        check(arabic != heading && hasArabicLetters(arabic), "translated catalogue heading: " + heading);
        check(sigmos::localize(arabic, sigmos::Language::English) == heading,
              "reversible catalogue heading: " + heading);
    }

    const auto& table = sigmos::translationTable();
    check(table.size() >= 180, "the table covers the interface (" +
                                   std::to_string(table.size()) + " strings)");

    std::set<std::string> english;
    for (const sigmos::Translation& entry : table) {
        const std::string key = entry.english;
        const std::string value = entry.arabic;
        check(!key.empty(), "an entry has an English key");
        check(english.insert(key).second, "duplicate English key: " + key);
        check(!value.empty(), "no empty translation for: " + key);
        check(value != key, "a translated entry differs from its English source: " + key);
        check(placeholders(key) == placeholders(value), "format placeholders preserved: " + key);
        check(hasArabicLetters(value), "the Arabic text is Arabic: " + key);
        check(key == key.c_str(), "the key is not truncated: " + key);
        check(key.find_first_not_of(' ') == 0 && key.front() != ' ' && key.back() != ' ',
              "no stray space around: " + key);
    }
}

void testLookup() {
    check(sigmos::toArabic("STUDY HUB") == "مركز الدراسة", "STUDY HUB translates");
    check(sigmos::toEnglish("مركز الدراسة") == "STUDY HUB", "and comes back");
    check(sigmos::toArabic("not in the table") == "not in the table",
          "an unknown string stays untouched");
    check(sigmos::toEnglish("غير معروف") == "غير معروف", "an unknown Arabic string stays untouched");

    check(sigmos::localize("RUN TEST", sigmos::Language::Arabic) == "نفّذ الاختبار",
          "localize() goes to Arabic");
    check(sigmos::localize("نفّذ الاختبار", sigmos::Language::English) == "RUN TEST",
          "localize() goes back to English");
    check(sigmos::localize("RUN TEST", sigmos::Language::English) == "RUN TEST",
          "English input is already English");
    check(sigmos::localize("%1 run(s) saved", sigmos::Language::Arabic) ==
              "عدد العمليات المحفوظة: %1",
          "dynamic workspace count text translates");
    check(sigmos::localize("Division by zero", sigmos::Language::Arabic) == "القسمة على صفر",
          "calculator errors translate");

    check(sigmos::isTranslated("SOLVE"), "isTranslated knows an English key");
    check(sigmos::isTranslated("احسب"), "isTranslated knows an Arabic value");
    check(!sigmos::isTranslated(""), "the empty string is not a translation");
}

void testEveryEntryReverses() {
    for (const sigmos::Translation& entry : sigmos::translationTable()) {
        const std::string key = entry.english;
        const std::string value = entry.arabic;
        const std::string again =
            sigmos::localize(sigmos::localize(key, sigmos::Language::Arabic),
                             sigmos::Language::English);
        check(sigmos::toArabic(again) == sigmos::toArabic(key), "round trip: " + key);
        // Several English spellings may share one Arabic sentence (the menu's sentence case and
        // the button's capitals); resolving back only has to land on that same sentence.
        check(sigmos::toArabic(sigmos::toEnglish(value)) == value,
              "the Arabic resolves to an English key that leads back to it: " + value);
    }
}

void testLanguageTags() {
    check(sigmos::languageFromTag("ar") == sigmos::Language::Arabic, "ar is Arabic");
    check(sigmos::languageFromTag("AR-EG") == sigmos::Language::Arabic, "AR-EG is Arabic");
    check(sigmos::languageFromTag("en") == sigmos::Language::English, "en is English");
    check(sigmos::languageFromTag("") == sigmos::Language::English, "the empty tag is English");
    check(sigmos::languageTag(sigmos::Language::Arabic) == "ar", "the Arabic tag");
    check(sigmos::languageTag(sigmos::Language::English) == "en", "the English tag");
    check(!sigmos::languageName(sigmos::Language::Arabic).empty(), "the Arabic name is written");
}

} // namespace

int main() {
    testTable();
    testLookup();
    testEveryEntryReverses();
    testLanguageTags();

    if (failures == 0) {
        std::cout << "test_localization: all checks passed\n";
        return 0;
    }
    std::cerr << "test_localization: " << failures << " failure(s)\n";
    return 1;
}
