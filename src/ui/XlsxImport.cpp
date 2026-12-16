#include "XlsxImport.h"

#include "miniz.h"

#include <QByteArray>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QMap>
#include <QStringList>
#include <QXmlStreamReader>

#include <algorithm>
#include <vector>

namespace sigmos::ui {
namespace {

CsvParseResult fail(const QString& message) {
    CsvParseResult result;
    result.error = message.toStdString();
    return result;
}

QByteArray extract(mz_zip_archive& zip, const QString& name) {
    const QByteArray path = name.toUtf8();
    size_t size = 0;
    void* bytes = mz_zip_reader_extract_file_to_heap(&zip, path.constData(), &size, 0);
    if (!bytes) {
        return {};
    }
    const QByteArray result(static_cast<const char*>(bytes), static_cast<qsizetype>(size));
    mz_free(bytes);
    return result;
}

QString attribute(const QXmlStreamReader& xml, const QString& key) {
    return xml.attributes().value(key).toString();
}

int columnIndex(const QString& cellRef) {
    int column = 0;
    for (const QChar ch : cellRef) {
        if (!ch.isLetter()) break;
        column = column * 26 + ch.toUpper().unicode() - QLatin1Char('A').unicode() + 1;
    }
    return column - 1;
}

QString csvEscape(const QString& value) {
    QString escaped = value;
    escaped.replace(QLatin1Char('"'), QStringLiteral("\"\""));
    return QStringLiteral("\"") + escaped + QStringLiteral("\"");
}

} // namespace

CsvParseResult parseXlsxFile(const QString& path) {
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        return fail(QStringLiteral("Could not open workbook: %1").arg(file.errorString()));
    }
    const QByteArray archiveBytes = file.readAll();
    mz_zip_archive zip{};
    if (!mz_zip_reader_init_mem(&zip, archiveBytes.constData(), static_cast<size_t>(archiveBytes.size()), 0)) {
        return fail(QStringLiteral("The file is not a valid .xlsx workbook."));
    }
    const auto finish = [&zip] { mz_zip_reader_end(&zip); };

    QByteArray workbook = extract(zip, QStringLiteral("xl/workbook.xml"));
    QByteArray relationships = extract(zip, QStringLiteral("xl/_rels/workbook.xml.rels"));
    if (workbook.isEmpty() || relationships.isEmpty()) {
        finish();
        return fail(QStringLiteral("The workbook is missing its sheet metadata."));
    }

    QString relationshipId;
    QXmlStreamReader workbookXml(workbook);
    while (!workbookXml.atEnd()) {
        workbookXml.readNext();
        if (workbookXml.isStartElement() && workbookXml.name() == QStringLiteral("sheet")) {
            relationshipId = attribute(workbookXml, QStringLiteral("r:id"));
            if (relationshipId.isEmpty()) {
                for (const auto& a : workbookXml.attributes()) {
                    if (a.name() == QStringLiteral("id")) relationshipId = a.value().toString();
                }
            }
            break;
        }
    }
    QString sheetTarget;
    QXmlStreamReader relXml(relationships);
    while (!relXml.atEnd()) {
        relXml.readNext();
        if (relXml.isStartElement() && relXml.name() == QStringLiteral("Relationship") &&
            attribute(relXml, QStringLiteral("Id")) == relationshipId) {
            sheetTarget = attribute(relXml, QStringLiteral("Target"));
            break;
        }
    }
    if (relationshipId.isEmpty() || sheetTarget.isEmpty()) {
        finish();
        return fail(QStringLiteral("Could not locate the first worksheet in this workbook."));
    }
    QString sheetPath = sheetTarget.startsWith(QLatin1Char('/'))
                            ? sheetTarget.mid(1)
                            : QDir::cleanPath(QStringLiteral("xl/") + sheetTarget);
    const QByteArray sheet = extract(zip, sheetPath);
    const QByteArray sharedXml = extract(zip, QStringLiteral("xl/sharedStrings.xml"));
    finish();
    if (sheet.isEmpty()) {
        return fail(QStringLiteral("The first worksheet could not be read."));
    }

    QStringList sharedStrings;
    if (!sharedXml.isEmpty()) {
        QXmlStreamReader stringsXml(sharedXml);
        bool inString = false;
        QString current;
        while (!stringsXml.atEnd()) {
            stringsXml.readNext();
            if (stringsXml.isStartElement() && stringsXml.name() == QStringLiteral("si")) {
                inString = true;
                current.clear();
            } else if (inString && stringsXml.isStartElement() && stringsXml.name() == QStringLiteral("t")) {
                current += stringsXml.readElementText(QXmlStreamReader::IncludeChildElements);
            } else if (inString && stringsXml.isEndElement() && stringsXml.name() == QStringLiteral("si")) {
                sharedStrings.append(current);
                inString = false;
            }
        }
        if (stringsXml.hasError()) return fail(QStringLiteral("The shared-string table is malformed."));
    }

    QString csv;
    QXmlStreamReader sheetXml(sheet);
    while (!sheetXml.atEnd()) {
        sheetXml.readNext();
        if (!sheetXml.isStartElement() || sheetXml.name() != QStringLiteral("row")) continue;
        QMap<int, QString> cells;
        int nextColumn = 0;
        while (!(sheetXml.isEndElement() && sheetXml.name() == QStringLiteral("row")) && !sheetXml.atEnd()) {
            sheetXml.readNext();
            if (!sheetXml.isStartElement() || sheetXml.name() != QStringLiteral("c")) continue;
            const QString reference = attribute(sheetXml, QStringLiteral("r"));
            const QString type = attribute(sheetXml, QStringLiteral("t"));
            const int col = reference.isEmpty() ? nextColumn : columnIndex(reference);
            nextColumn = col + 1;
            QString value;
            while (!(sheetXml.isEndElement() && sheetXml.name() == QStringLiteral("c")) && !sheetXml.atEnd()) {
                sheetXml.readNext();
                if (sheetXml.isStartElement() && sheetXml.name() == QStringLiteral("v")) {
                    value = sheetXml.readElementText();
                } else if (sheetXml.isStartElement() && sheetXml.name() == QStringLiteral("t") && type == QStringLiteral("inlineStr")) {
                    value += sheetXml.readElementText(QXmlStreamReader::IncludeChildElements);
                }
            }
            if (type == QStringLiteral("s")) {
                bool ok = false;
                const int index = value.toInt(&ok);
                value = ok && index >= 0 && index < sharedStrings.size() ? sharedStrings.at(index) : QString();
            }
            cells.insert(col, value);
        }
        if (!cells.isEmpty()) {
            const int lastColumn = cells.lastKey();
            for (int col = 0; col <= lastColumn; ++col) {
                if (col) csv += QLatin1Char(',');
                csv += csvEscape(cells.value(col));
            }
            csv += QLatin1Char('\n');
        }
    }
    if (sheetXml.hasError()) return fail(QStringLiteral("The first worksheet is malformed."));
    if (csv.isEmpty()) return fail(QStringLiteral("The first worksheet contains no tabular data."));

    CsvParseResult result = parseCsv(csv.toUtf8().toStdString());
    if (!result.ok) return result;
    if (result.columns.empty()) return fail(QStringLiteral("No numeric columns were found in the first worksheet."));
    return result;
}

} // namespace sigmos::ui
