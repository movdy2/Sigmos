#pragma once
// Interface language: the English source strings the widgets carry, and their Arabic text.
//
// The table is the whole translation layer, so it is Qt-free and unit tested: `localize()` maps an
// English label to Arabic and back, and a string that is not in the table is returned unchanged.
// Textbook content (the Study Hub chapters, formulas and the report) is not translated here: it is
// cited material and stays in the language of the book.
#include <string>
#include <vector>

namespace sigmos {

enum class Language { English, Arabic };

/// A language tag the interface understands: "en", "en-US", "ar", "ar-EG" (case-insensitive).
Language languageFromTag(const std::string& tag);

/// "en" or "ar".
std::string languageTag(Language language);

/// "English" / "العربية", for the language switch.
std::string languageName(Language language);

struct Translation {
    const char* english;
    const char* arabic;
};

/// Every translated string, in source order. The guard tool compares this against the widgets.
const std::vector<Translation>& translationTable();

/// The Arabic text for `english`, or `english` itself when the table has no entry.
std::string toArabic(const std::string& english);

/// The English text for `arabic`, or the argument when it is not a translated string.
std::string toEnglish(const std::string& arabic);

/// Translates in either direction, so switching language twice returns the original label.
std::string localize(const std::string& text, Language language);

/// True when `text` has a translation (either side of the table).
bool isTranslated(const std::string& text);

} // namespace sigmos
