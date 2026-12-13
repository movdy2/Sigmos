#include "XlsWriter.h"

#include <cstdint>
#include <cstdio>
#include <fstream>
#include <sstream>

namespace sigmos {
namespace {

// ------------------------------------------------------------------ ZIP --------------------------

uint32_t crc32(const std::string& data) {
    static uint32_t table[256];
    static bool ready = false;
    if (!ready) {
        for (uint32_t index = 0; index < 256; ++index) {
            uint32_t value = index;
            for (int bit = 0; bit < 8; ++bit) {
                value = (value & 1U) != 0U ? 0xEDB88320U ^ (value >> 1U) : value >> 1U;
            }
            table[index] = value;
        }
        ready = true;
    }
    uint32_t value = 0xFFFFFFFFU;
    for (const char character : data) {
        value = table[(value ^ static_cast<uint8_t>(character)) & 0xFFU] ^ (value >> 8U);
    }
    return value ^ 0xFFFFFFFFU;
}

void put16(std::string& out, uint16_t value) {
    out.push_back(static_cast<char>(value & 0xFFU));
    out.push_back(static_cast<char>((value >> 8U) & 0xFFU));
}

void put32(std::string& out, uint32_t value) {
    put16(out, static_cast<uint16_t>(value & 0xFFFFU));
    put16(out, static_cast<uint16_t>((value >> 16U) & 0xFFFFU));
}

struct ZipEntry {
    std::string name;
    std::string data;
    uint32_t crc = 0;
    uint32_t offset = 0;
};

// ------------------------------------------------------------------ XML --------------------------

/// XML text: the five entities, and nothing that a control character would break.
std::string escapeXml(const std::string& text) {
    std::string out;
    out.reserve(text.size());
    for (const char character : text) {
        switch (character) {
        case '&': out += "&amp;"; break;
        case '<': out += "&lt;"; break;
        case '>': out += "&gt;"; break;
        case '"': out += "&quot;"; break;
        case '\'': out += "&apos;"; break;
        case '\t':
        case '\n':
        case '\r': out += ' '; break;   // a cell holds one line; the newline is not part of it
        default:
            if (static_cast<unsigned char>(character) < 0x20U) {
                break;                    // other control characters are not XML characters
            }
            out += character;
        }
    }
    return out;
}

/// A sheet name Excel accepts: no `[]:*?/\`, and never longer than 31 characters.
std::string sheetName(const std::string& requested, std::size_t index) {
    std::string clean;
    for (const char character : requested) {
        if (std::string("[]:*?/\\").find(character) != std::string::npos) {
            continue;
        }
        clean.push_back(character);
        if (clean.size() == 31) {
            break;
        }
    }
    if (clean.empty()) {
        clean = "Sheet" + std::to_string(index + 1);
    }
    return clean;
}

std::string contentTypes(std::size_t sheets) {
    std::ostringstream out;
    out << "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
        << "<Types xmlns=\"http://schemas.openxmlformats.org/package/2006/content-types\">"
        << "<Default Extension=\"rels\" "
           "ContentType=\"application/vnd.openxmlformats-package.relationships+xml\"/>"
        << "<Default Extension=\"xml\" ContentType=\"application/xml\"/>"
        << "<Override PartName=\"/xl/workbook.xml\" "
           "ContentType=\"application/vnd.openxmlformats-officedocument.spreadsheetml.sheet.main+xml\"/>"
        << "<Override PartName=\"/xl/styles.xml\" "
           "ContentType=\"application/vnd.openxmlformats-officedocument.spreadsheetml.styles+xml\"/>";
    for (std::size_t index = 0; index < sheets; ++index) {
        out << "<Override PartName=\"/xl/worksheets/sheet" << (index + 1) << ".xml\" "
            << "ContentType=\"application/vnd.openxmlformats-officedocument.spreadsheetml.worksheet+xml\"/>";
    }
    out << "</Types>";
    return out.str();
}

std::string packageRelationships() {
    return "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
           "<Relationships xmlns=\"http://schemas.openxmlformats.org/package/2006/relationships\">"
           "<Relationship Id=\"rId1\" "
           "Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/officeDocument\" "
           "Target=\"xl/workbook.xml\"/>"
           "</Relationships>";
}

std::string workbook(const std::vector<std::string>& names) {
    std::ostringstream out;
    out << "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
        << "<workbook xmlns=\"http://schemas.openxmlformats.org/spreadsheetml/2006/main\" "
        << "xmlns:r=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships\">"
        << "<sheets>";
    for (std::size_t index = 0; index < names.size(); ++index) {
        out << "<sheet name=\"" << escapeXml(names[index]) << "\" sheetId=\"" << (index + 1)
            << "\" r:id=\"rId" << (index + 1) << "\"/>";
    }
    out << "</sheets></workbook>";
    return out.str();
}

std::string workbookRelationships(std::size_t sheets) {
    std::ostringstream out;
    out << "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
        << "<Relationships xmlns=\"http://schemas.openxmlformats.org/package/2006/relationships\">";
    for (std::size_t index = 0; index < sheets; ++index) {
        out << "<Relationship Id=\"rId" << (index + 1) << "\" "
            << "Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/worksheet\" "
            << "Target=\"worksheets/sheet" << (index + 1) << ".xml\"/>";
    }
    out << "<Relationship Id=\"rId" << (sheets + 1) << "\" "
        << "Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/styles\" "
        << "Target=\"styles.xml\"/>"
        << "</Relationships>";
    return out.str();
}

/// Two fonts (normal, bold) and the two cell formats that use them.
std::string styles() {
    return "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
           "<styleSheet xmlns=\"http://schemas.openxmlformats.org/spreadsheetml/2006/main\">"
           "<fonts count=\"2\">"
           "<font><sz val=\"11\"/><name val=\"Calibri\"/></font>"
           "<font><b/><sz val=\"11\"/><name val=\"Calibri\"/></font>"
           "</fonts>"
           "<fills count=\"2\">"
           "<fill><patternFill patternType=\"none\"/></fill>"
           "<fill><patternFill patternType=\"gray125\"/></fill>"
           "</fills>"
           "<borders count=\"1\"><border/></borders>"
           "<cellStyleXfs count=\"1\"><xf numFmtId=\"0\" fontId=\"0\" fillId=\"0\" borderId=\"0\"/></cellStyleXfs>"
           "<cellXfs count=\"2\">"
           "<xf numFmtId=\"0\" fontId=\"0\" fillId=\"0\" borderId=\"0\" xfId=\"0\"/>"
           "<xf numFmtId=\"0\" fontId=\"1\" fillId=\"0\" borderId=\"0\" xfId=\"0\" applyFont=\"1\"/>"
           "</cellXfs>"
           "</styleSheet>";
}

std::string worksheet(const SpreadsheetSheet& sheet) {
    std::ostringstream out;
    out << "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
        << "<worksheet xmlns=\"http://schemas.openxmlformats.org/spreadsheetml/2006/main\">"
        << "<sheetData>";
    for (std::size_t row = 0; row < sheet.rows.size(); ++row) {
        out << "<row r=\"" << (row + 1) << "\">";
        const std::vector<SpreadsheetCell>& cells = sheet.rows[row];
        for (std::size_t column = 0; column < cells.size(); ++column) {
            const SpreadsheetCell& cell = cells[column];
            if (cell.kind == SpreadsheetCell::Kind::Empty) {
                continue;
            }
            out << "<c r=\"" << columnName(static_cast<int>(column)) << (row + 1) << "\"";
            if (cell.bold) {
                out << " s=\"1\"";
            }
            if (cell.kind == SpreadsheetCell::Kind::Text) {
                out << " t=\"inlineStr\"><is><t xml:space=\"preserve\">"
                    << escapeXml(cell.text) << "</t></is></c>";
            } else {
                // %.15g keeps a double round-trippable without exponents Excel misreads.
                char buffer[64];
                std::snprintf(buffer, sizeof(buffer), "%.15g", cell.number);
                out << "><v>" << buffer << "</v></c>";
            }
        }
        out << "</row>";
    }
    out << "</sheetData></worksheet>";
    return out.str();
}

} // namespace

SpreadsheetCell SpreadsheetCell::blank() {
    return SpreadsheetCell{};
}

SpreadsheetCell SpreadsheetCell::numerical(double value, bool bold) {
    SpreadsheetCell cell;
    cell.kind = Kind::Number;
    cell.number = value;
    cell.bold = bold;
    return cell;
}

SpreadsheetCell SpreadsheetCell::literal(std::string value, bool bold) {
    SpreadsheetCell cell;
    cell.kind = Kind::Text;
    cell.text = std::move(value);
    cell.bold = bold;
    return cell;
}

std::string columnName(int index) {
    std::string name;
    int value = index + 1;
    while (value > 0) {
        const int remainder = (value - 1) % 26;
        name.insert(name.begin(), static_cast<char>('A' + remainder));
        value = (value - 1) / 26;
    }
    return name;
}

bool writeWorkbook(const std::string& path, const std::vector<SpreadsheetSheet>& sheets,
                   std::string& error) {
    error.clear();
    if (sheets.empty()) {
        error = "a workbook needs at least one sheet";
        return false;
    }

    std::vector<std::string> names;
    names.reserve(sheets.size());
    for (std::size_t index = 0; index < sheets.size(); ++index) {
        names.push_back(sheetName(sheets[index].name, index));
    }

    // The parts, in the order Excel expects to find them.
    std::vector<ZipEntry> entries;
    const auto add = [&entries](const std::string& name, const std::string& data) {
        ZipEntry entry;
        entry.name = name;
        entry.data = data;
        entry.crc = crc32(data);
        entries.push_back(entry);
    };
    add("[Content_Types].xml", contentTypes(sheets.size()));
    add("_rels/.rels", packageRelationships());
    add("xl/workbook.xml", workbook(names));
    add("xl/_rels/workbook.xml.rels", workbookRelationships(sheets.size()));
    add("xl/styles.xml", styles());
    for (std::size_t index = 0; index < sheets.size(); ++index) {
        add("xl/worksheets/sheet" + std::to_string(index + 1) + ".xml", worksheet(sheets[index]));
    }

    // Local headers and the data, then the central directory, then the end record. The entries are
    // stored, so every part appears in the file exactly as it was generated.
    std::string archive;
    for (ZipEntry& entry : entries) {
        entry.offset = static_cast<uint32_t>(archive.size());
        put32(archive, 0x04034b50U);                    // local file header
        put16(archive, 20);                             // version needed
        put16(archive, 0);                              // flags
        put16(archive, 0);                              // method: stored
        put16(archive, 0);                              // time
        put16(archive, 0x21);                           // date: 1980-01-01
        put32(archive, entry.crc);
        put32(archive, static_cast<uint32_t>(entry.data.size()));
        put32(archive, static_cast<uint32_t>(entry.data.size()));
        put16(archive, static_cast<uint16_t>(entry.name.size()));
        put16(archive, 0);                              // extra field length
        archive += entry.name;
        archive += entry.data;
    }

    const uint32_t directoryStart = static_cast<uint32_t>(archive.size());
    for (const ZipEntry& entry : entries) {
        put32(archive, 0x02014b50U);                    // central directory header
        put16(archive, 20);                             // version made by
        put16(archive, 20);                             // version needed
        put16(archive, 0);                              // flags
        put16(archive, 0);                              // method: stored
        put16(archive, 0);                              // time
        put16(archive, 0x21);                           // date
        put32(archive, entry.crc);
        put32(archive, static_cast<uint32_t>(entry.data.size()));
        put32(archive, static_cast<uint32_t>(entry.data.size()));
        put16(archive, static_cast<uint16_t>(entry.name.size()));
        put16(archive, 0);                              // extra
        put16(archive, 0);                              // comment
        put16(archive, 0);                              // disk number
        put16(archive, 0);                              // internal attributes
        put32(archive, 0);                              // external attributes
        put32(archive, entry.offset);
        archive += entry.name;
    }
    const uint32_t directorySize = static_cast<uint32_t>(archive.size()) - directoryStart;

    put32(archive, 0x06054b50U);                        // end of central directory
    put16(archive, 0);                                  // disk number
    put16(archive, 0);                                  // disk with the directory
    put16(archive, static_cast<uint16_t>(entries.size()));
    put16(archive, static_cast<uint16_t>(entries.size()));
    put32(archive, directorySize);
    put32(archive, directoryStart);
    put16(archive, 0);                                  // comment length

    std::ofstream file(path, std::ios::binary | std::ios::trunc);
    if (!file) {
        error = "cannot open " + path + " for writing";
        return false;
    }
    file.write(archive.data(), static_cast<std::streamsize>(archive.size()));
    if (!file) {
        error = "cannot write " + path;
        return false;
    }
    return true;
}

} // namespace sigmos
