#include "Session.h"

#include <algorithm>
#include <cctype>
#include <sstream>

namespace sigmos {
namespace {

constexpr const char* kMagic = "sigmos-session 1";

std::string escape(const std::string& text) {
    std::string out;
    out.reserve(text.size());
    for (char character : text) {
        switch (character) {
        case '\\':
            out += "\\\\";
            break;
        case '\n':
            out += "\\n";
            break;
        case '\t':
            out += "\\t";
            break;
        default:
            out.push_back(character);
        }
    }
    return out;
}

std::string unescape(const std::string& text) {
    std::string out;
    out.reserve(text.size());
    for (std::size_t i = 0; i < text.size(); ++i) {
        if (text[i] != '\\' || i + 1 >= text.size()) {
            out.push_back(text[i]);
            continue;
        }
        ++i;
        switch (text[i]) {
        case 'n':
            out.push_back('\n');
            break;
        case 't':
            out.push_back('\t');
            break;
        case '\\':
            out.push_back('\\');
            break;
        default:
            out.push_back(text[i]);
        }
    }
    return out;
}

bool splitFields(const std::string& line, std::vector<std::string>& fields) {
    fields.clear();
    std::string current;
    for (char character : line) {
        if (character == '\t') {
            fields.push_back(current);
            current.clear();
        } else {
            current.push_back(character);
        }
    }
    fields.push_back(current);
    return true;
}

int toInt(const std::string& text) {
    try {
        return std::stoi(text);
    } catch (...) {
        return 0;
    }
}

} // namespace

namespace {

/// Percent-encodes the three characters a payload uses as punctuation.
std::string encodeValue(const std::string& value) {
    std::string out;
    out.reserve(value.size());
    for (char character : value) {
        switch (character) {
        case '%':
            out += "%25";
            break;
        case ';':
            out += "%3B";
            break;
        case '=':
            out += "%3D";
            break;
        default:
            out.push_back(character);
            break;
        }
    }
    return out;
}

bool decodeValue(const std::string& value, std::string& out) {
    out.clear();
    out.reserve(value.size());
    for (std::size_t i = 0; i < value.size(); ++i) {
        if (value[i] != '%') {
            out.push_back(value[i]);
            continue;
        }
        if (i + 2 >= value.size()) return false;
        std::string code = value.substr(i + 1, 2);
        std::transform(code.begin(), code.end(), code.begin(),
                       [](unsigned char ch) { return static_cast<char>(std::toupper(ch)); });
        if (code == "25") out.push_back('%');
        else if (code == "3B") out.push_back(';');
        else if (code == "3D") out.push_back('=');
        else return false;
        i += 2;
    }
    return true;
}

} // namespace

std::string encodePayload(const std::vector<std::pair<std::string, std::string>>& fields) {
    std::string out;
    for (const auto& field : fields) {
        if (!out.empty()) {
            out += ';';
        }
        out += encodeValue(field.first);
        out += '=';
        out += encodeValue(field.second);
    }
    return out;
}

bool decodePayload(const std::string& payload, std::map<std::string, std::string>& fields) {
    if (payload.empty()) return false;
    std::map<std::string, std::string> decoded;
    std::stringstream stream(payload);
    std::string item;
    while (std::getline(stream, item, ';')) {
        const std::size_t equals = item.find('=');
        if (equals == std::string::npos || item.find('=', equals + 1) != std::string::npos) return false;
        std::string key, value;
        if (!decodeValue(item.substr(0, equals), key) || key.empty()
            || !decodeValue(item.substr(equals + 1), value)) return false;
        if (!decoded.emplace(std::move(key), std::move(value)).second) return false;
    }
    if (decoded.empty()) return false;
    fields.swap(decoded);
    return true;
}

std::string payloadValue(const std::map<std::string, std::string>& fields, const std::string& key,
                         const std::string& fallback) {
    const auto found = fields.find(key);
    return found == fields.end() ? fallback : found->second;
}

RunRecord& Session::addRun(const std::string& area, const std::string& description,
                           const std::string& result, bool valid, const std::string& payload) {
    RunRecord record;
    record.id = nextId_++;
    record.area = area;
    record.description = description;
    record.result = result;
    record.valid = valid;
    record.payload = payload;
    runs_.push_back(record);
    return runs_.back();
}

std::vector<RunRecord> Session::recent(std::size_t count) const {
    std::vector<RunRecord> out;
    const std::size_t take = std::min(count, runs_.size());
    out.reserve(take);
    for (std::size_t i = 0; i < take; ++i) {
        out.push_back(runs_[runs_.size() - 1 - i]);
    }
    return out;
}

bool Session::removeRun(int id) {
    const auto it = std::find_if(runs_.begin(), runs_.end(),
                                 [id](const RunRecord& record) { return record.id == id; });
    if (it == runs_.end()) {
        return false;
    }
    runs_.erase(it);
    return true;
}

std::string Session::toText() const {
    std::ostringstream out;
    out << kMagic << "\n";
    out << "title\t" << escape(title_) << "\n";
    out << "notes\t" << escape(notes_) << "\n";
    out << "export\t" << escape(lastExport_) << "\n";
    for (const EquationNote& note : equations_) {
        out << "equation\t" << escape(note.title) << "\t" << escape(note.latex) << "\n";
    }
    for (const RunRecord& run : runs_) {
        out << "run\t" << run.id << "\t" << escape(run.area) << "\t" << escape(run.description)
            << "\t" << escape(run.result) << "\t" << (run.valid ? "1" : "0");
        if (!run.payload.empty()) {
            out << "\t" << escape(run.payload);
        }
        out << "\n";
    }
    return out.str();
}

bool Session::fromText(const std::string& text, Session& session, std::string* error) {
    const auto fail = [error](const std::string& message) {
        if (error != nullptr) {
            *error = message;
        }
        return false;
    };

    std::istringstream input(text);
    std::string line;
    if (!std::getline(input, line)) {
        return fail("The session file is empty.");
    }
    while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) {
        line.pop_back();
    }
    if (line != kMagic) {
        return fail("This is not a Sigmos session file (missing header).");
    }

    Session parsed;
    int lineNumber = 1;
    int maxId = 0;
    while (std::getline(input, line)) {
        ++lineNumber;
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }
        std::vector<std::string> fields;
        splitFields(line, fields);
        const std::string& key = fields.front();
        if (key == "title" && fields.size() >= 2) {
            parsed.title_ = unescape(fields[1]);
        } else if (key == "notes" && fields.size() >= 2) {
            parsed.notes_ = unescape(fields[1]);
        } else if (key == "export" && fields.size() >= 2) {
            parsed.lastExport_ = unescape(fields[1]);
        } else if (key == "equation" && fields.size() >= 3) {
            parsed.equations_.push_back({unescape(fields[1]), unescape(fields[2])});
        } else if (key == "run" && fields.size() >= 6) {
            RunRecord record;
            record.id = toInt(fields[1]);
            record.area = unescape(fields[2]);
            record.description = unescape(fields[3]);
            record.result = unescape(fields[4]);
            record.valid = fields[5] == "1";
            if (fields.size() >= 7) {
                record.payload = unescape(fields[6]);
            }
            maxId = std::max(maxId, record.id);
            parsed.runs_.push_back(record);
        } else {
            return fail("Line " + std::to_string(lineNumber) + ": unknown entry '" + key + "'.");
        }
    }

    parsed.nextId_ = maxId + 1;
    session = parsed;
    return true;
}

std::string Session::slug(const std::string& text) {
    std::string out;
    bool lastDash = false;
    for (char character : text) {
        const unsigned char byte = static_cast<unsigned char>(character);
        if (std::isalnum(byte) != 0) {
            out.push_back(static_cast<char>(std::tolower(byte)));
            lastDash = false;
        } else if (!lastDash && !out.empty()) {
            out.push_back('-');
            lastDash = true;
        }
    }
    while (!out.empty() && out.back() == '-') {
        out.pop_back();
    }
    return out.empty() ? "session" : out;
}

} // namespace sigmos
