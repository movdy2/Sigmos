#include "LatexPreview.h"

#include "Latex.h"
#include "Theme.h"

#include <QFontMetricsF>
#include <QPainter>
#include <QPaintEvent>

#include <algorithm>
#include <QtGlobal>

#include <vector>

namespace sigmos::ui {
namespace {

struct Item;

using Row = std::vector<Item>;

/// One laid-out piece of a formula. Rows live in the child members, so a formula is a tree.
struct Item {
    enum class Kind { Text, Fraction, Radical, Superscript, Subscript, Accent, Space };

    Kind kind = Kind::Text;
    QString text;    // Text
    QChar accent;    // Accent: 'm' macron, 'h' hat, 'v' arrow
    Row above;       // Fraction numerator / Radical body / script body
    Row below;       // Fraction denominator
};

struct Metrics {
    qreal width = 0.0;
    qreal ascent = 0.0;
    qreal descent = 0.0;
};

struct Parser {
    const QString& source;
    qsizetype pos = 0;

    explicit Parser(const QString& text) : source(text) {}

    static bool isCommandLetter(QChar character) {
        return character.isLetter() && character.unicode() < 128;
    }

    Row parseRowUntil(QChar terminator) {
        Row row;
        QString pending;
        const auto flush = [&row, &pending] {
            if (!pending.isEmpty()) {
                Item item;
                item.kind = Item::Kind::Text;
                item.text = pending;
                row.push_back(item);
                pending.clear();
            }
        };

        while (pos < source.size()) {
            const QChar current = source.at(pos);
            if (current == terminator) {
                break;
            }
            if (current == '\\') {
                flush();
                row.push_back(parseCommand());
                continue;
            }
            if (current == '{') {
                flush();
                ++pos;
                Row group = parseRowUntil('}');
                if (pos < source.size()) {
                    ++pos;   // closing brace
                }
                for (Item& item : group) {
                    row.push_back(item);
                }
                continue;
            }
            if (current == '^' || current == '_') {
                flush();
                ++pos;
                Item item;
                item.kind = current == '^' ? Item::Kind::Superscript : Item::Kind::Subscript;
                item.above = parseArgument();
                row.push_back(item);
                continue;
            }
            pending.append(current);
            ++pos;
        }
        flush();
        return row;
    }

    Row parseArgument() {
        while (pos < source.size() && source.at(pos) == ' ') {
            ++pos;
        }
        if (pos >= source.size()) {
            return {};
        }
        if (source.at(pos) == '{') {
            ++pos;
            Row row = parseRowUntil('}');
            if (pos < source.size()) {
                ++pos;
            }
            return row;
        }
        Row row;
        Item item;
        item.kind = Item::Kind::Text;
        item.text = QString(source.at(pos));
        ++pos;
        row.push_back(item);
        return row;
    }

    Item parseCommand() {
        ++pos;   // backslash
        QString name;
        while (pos < source.size() && isCommandLetter(source.at(pos))) {
            name.append(source.at(pos));
            ++pos;
        }
        if (name.isEmpty() && pos < source.size()) {   // \{ \} \% etc.
            Item item;
            item.kind = Item::Kind::Text;
            item.text = QString(source.at(pos));
            ++pos;
            return item;
        }

        Item item;
        if (name == "frac" || name == "dfrac") {
            item.kind = Item::Kind::Fraction;
            item.above = parseArgument();
            item.below = parseArgument();
            return item;
        }
        if (name == "sqrt") {
            item.kind = Item::Kind::Radical;
            item.above = parseArgument();
            return item;
        }
        if (name == "bar" || name == "hat" || name == "vec") {
            item.kind = Item::Kind::Accent;
            item.accent = name == "bar" ? QChar('m') : (name == "hat" ? QChar('h') : QChar('v'));
            item.above = parseArgument();
            return item;
        }
        if (name == "text" || name == "mathrm") {
            Row row = parseArgument();
            if (row.empty()) {
                item.kind = Item::Kind::Space;
                return item;
            }
            item.kind = Item::Kind::Text;
            for (const Item& part : row) {
                item.text += part.text;
            }
            return item;
        }
        if (name == "left" || name == "right") {
            // Brackets are ordinary text here; skip the sizing keyword.
            item.kind = Item::Kind::Text;
            return item;
        }

        const QString command = QStringLiteral("\\") + name;
        const QString plain = QString::fromStdString(Latex::toPlainText(command.toStdString()));
        item.kind = Item::Kind::Text;
        item.text = plain.isEmpty() ? QStringLiteral("\\") + name : plain;
        return item;
    }
};

QFont mathFont(const QFont& base, qreal scale, bool italic) {
    QFont font = base;
    font.setPointSizeF(std::max<qreal>(5.0, base.pointSizeF() * scale));
    font.setItalic(italic);
    return font;
}

Metrics measureRow(const QFont& base, const Row& row, qreal scale);

struct FractionLayout {
    Metrics numerator;
    Metrics denominator;
    qreal width = 0.0;
    qreal ascent = 0.0;
    qreal descent = 0.0;
    qreal gap = 0.0;
    qreal barThickness = 0.0;
};

FractionLayout measureFraction(const QFont& base, const Item& item, qreal scale);
qreal radicalSymbolWidth(const QFont& base, qreal scale);

Metrics measureItem(const QFont& base, const Item& item, qreal scale) {
    const QFontMetricsF metrics(mathFont(base, scale, false));
    Metrics result;
    switch (item.kind) {
    case Item::Kind::Text: {
        const QFontMetricsF textMetrics(mathFont(base, scale, true));
        result.width = item.text.isEmpty() ? 0.0 : textMetrics.horizontalAdvance(item.text);
        result.ascent = textMetrics.ascent();
        result.descent = textMetrics.descent();
        return result;
    }
    case Item::Kind::Space:
        result.width = metrics.horizontalAdvance(QChar(' '));
        result.ascent = metrics.ascent();
        result.descent = metrics.descent();
        return result;
    case Item::Kind::Fraction: {
        const FractionLayout layout = measureFraction(base, item, scale);
        result.width = layout.width;
        result.ascent = layout.ascent;
        result.descent = layout.descent;
        return result;
    }
    case Item::Kind::Radical: {
        const Metrics body = measureRow(base, item.above, scale);
        const QFontMetricsF rootMetrics(mathFont(base, scale, false));
        const qreal rootWidth = radicalSymbolWidth(base, scale);
        const qreal gap = std::max<qreal>(1.0, scale * 0.6);
        const qreal overhang = std::max<qreal>(1.0, scale);
        result.width = rootWidth + gap + body.width + overhang;
        result.ascent = std::max(body.ascent + 2.0 * scale, rootMetrics.ascent());
        result.descent = std::max(body.descent, rootMetrics.descent());
        return result;
    }
    case Item::Kind::Superscript:
    case Item::Kind::Subscript: {
        const Metrics script = measureRow(base, item.above, scale * 0.7);
        result.width = script.width + 2.0 * scale;
        if (item.kind == Item::Kind::Superscript) {
            const qreal offset = metrics.ascent() * 0.55;
            result.ascent = std::max(metrics.ascent(), offset + script.ascent);
            result.descent = std::max(metrics.descent(), script.descent - offset);
        } else {
            const qreal offset = metrics.descent() + 2.0 * scale;
            result.ascent = std::max(metrics.ascent(), script.ascent - offset);
            result.descent = std::max(metrics.descent(), offset + script.descent);
        }
        return result;
    }
    case Item::Kind::Accent: {
        const Metrics body = measureRow(base, item.above, scale);
        result.width = body.width;
        result.ascent = body.ascent + 4.0 * scale;
        result.descent = body.descent;
        return result;
    }
    }
    return result;
}

Metrics measureRow(const QFont& base, const Row& row, qreal scale) {
    Metrics result;
    for (const Item& item : row) {
        const Metrics metrics = measureItem(base, item, scale);
        result.width += metrics.width;
        result.ascent = std::max(result.ascent, metrics.ascent);
        result.descent = std::max(result.descent, metrics.descent);
    }
    return result;
}

FractionLayout measureFraction(const QFont& base, const Item& item, qreal scale) {
    FractionLayout layout;
    layout.numerator = measureRow(base, item.above, scale * 0.92);
    layout.denominator = measureRow(base, item.below, scale * 0.92);
    layout.width = std::max(layout.numerator.width, layout.denominator.width) + 10.0 * scale;
    layout.gap = 2.0 * scale;
    layout.barThickness = std::max<qreal>(1.0, 1.4 * scale);

    const qreal height = layout.numerator.ascent + layout.numerator.descent +
                         layout.denominator.ascent + layout.denominator.descent +
                         2.0 * layout.gap + layout.barThickness;
    layout.ascent = height / 2.0;
    layout.descent = height - layout.ascent;
    return layout;
}

qreal radicalSymbolWidth(const QFont& base, qreal scale) {
    return QFontMetricsF(mathFont(base, scale, false)).horizontalAdvance(QStringLiteral("√"));
}

qreal drawRow(QPainter& painter, const QFont& base, const Row& row, qreal x, qreal baseline,
              qreal scale);

qreal drawItem(QPainter& painter, const QFont& base, const Item& item, qreal x, qreal baseline,
               qreal scale) {
    switch (item.kind) {
    case Item::Kind::Text: {
        painter.setFont(mathFont(base, scale, true));
        painter.drawText(QPointF(x, baseline), item.text);
        return measureItem(base, item, scale).width;
    }
    case Item::Kind::Space: {
        return measureItem(base, item, scale).width;
    }
    case Item::Kind::Fraction: {
        const FractionLayout layout = measureFraction(base, item, scale);
        const qreal top = baseline - layout.ascent;
        const qreal numeratorHeight = layout.numerator.ascent + layout.numerator.descent;
        const qreal numeratorBaseline = top + layout.numerator.ascent;
        const qreal barY = top + numeratorHeight + layout.gap + layout.barThickness / 2.0;
        const qreal denominatorBaseline = barY + layout.barThickness / 2.0 + layout.gap +
                                         layout.denominator.ascent;
        const qreal numeratorX = x + layout.width / 2.0 - layout.numerator.width / 2.0;
        const qreal denominatorX = x + layout.width / 2.0 - layout.denominator.width / 2.0;

        painter.save();
        drawRow(painter, base, item.above, numeratorX, numeratorBaseline, scale * 0.92);
        drawRow(painter, base, item.below, denominatorX, denominatorBaseline, scale * 0.92);
        painter.setPen(QPen(painter.pen().color(), layout.barThickness));
        painter.drawLine(QPointF(x + 3.0 * scale, barY),
                         QPointF(x + layout.width - 3.0 * scale, barY));
        painter.restore();
        return layout.width;
    }
    case Item::Kind::Radical: {
        const Metrics whole = measureItem(base, item, scale);
        const Metrics body = measureRow(base, item.above, scale);
        const qreal rootWidth = radicalSymbolWidth(base, scale);
        const qreal gap = std::max<qreal>(1.0, scale * 0.6);
        const qreal overhang = std::max<qreal>(1.0, scale);
        const qreal bodyX = x + rootWidth + gap;

        painter.save();
        painter.setFont(mathFont(base, scale, false));
        painter.drawText(QPointF(x, baseline), QStringLiteral("√"));
        drawRow(painter, base, item.above, bodyX, baseline, scale);
        painter.setPen(QPen(painter.pen().color(), std::max(1.0, scale * 1.2)));
        const qreal lineY = baseline - body.ascent - 1.5 * scale;
        painter.drawLine(QPointF(x + rootWidth * 0.72, lineY),
                         QPointF(bodyX + body.width + overhang, lineY));
        painter.restore();
        return whole.width;
    }
    case Item::Kind::Superscript:
    case Item::Kind::Subscript: {
        const Metrics whole = measureItem(base, item, scale);
        const QFontMetricsF metrics(mathFont(base, scale, false));
        const qreal offset = item.kind == Item::Kind::Superscript
                                 ? metrics.ascent() * 0.55
                                 : metrics.descent() + 2.0 * scale;
        const qreal scriptBaseline = item.kind == Item::Kind::Superscript ? baseline - offset
                                                                           : baseline + offset;
        painter.save();
        drawRow(painter, base, item.above, x + 1.0 * scale, scriptBaseline, scale * 0.7);
        painter.restore();
        return whole.width;
    }
    case Item::Kind::Accent: {
        const Metrics whole = measureItem(base, item, scale);
        const Metrics body = measureRow(base, item.above, scale);
        painter.save();
        drawRow(painter, base, item.above, x, baseline, scale);
        painter.setPen(QPen(painter.pen().color(), std::max(1.0, scale * 1.2)));
        const qreal y = baseline - body.ascent - 2.0 * scale;
        if (item.accent == QChar('m')) {
            painter.drawLine(QPointF(x, y), QPointF(x + whole.width, y));
        } else if (item.accent == QChar('h')) {
            painter.drawLine(QPointF(x + whole.width * 0.25, y + scale),
                             QPointF(x + whole.width * 0.5, y - scale));
            painter.drawLine(QPointF(x + whole.width * 0.5, y - scale),
                             QPointF(x + whole.width * 0.75, y + scale));
        } else {
            painter.drawLine(QPointF(x, y + scale), QPointF(x + whole.width, y + scale));
            painter.drawLine(QPointF(x + whole.width, y + scale),
                             QPointF(x + whole.width - 3.0 * scale, y));
            painter.drawLine(QPointF(x + whole.width, y + scale),
                             QPointF(x + whole.width - 3.0 * scale, y + 2.0 * scale));
        }
        painter.restore();
        return whole.width;
    }
    }
    return 0.0;
}

qreal drawRow(QPainter& painter, const QFont& base, const Row& row, qreal x, qreal baseline,
              qreal scale) {
    qreal cursor = x;
    for (const Item& item : row) {
        cursor += drawItem(painter, base, item, cursor, baseline, scale);
    }
    return cursor - x;
}

} // namespace

LatexPreview::LatexPreview(QWidget* parent) : QWidget(parent) {
    setObjectName(QStringLiteral("latexPreview"));
    setMinimumHeight(120);
    setAccessibleName(QStringLiteral("LaTeX preview"));
    setAccessibleDescription(QStringLiteral("No formula yet."));
}

void LatexPreview::setLatex(const QString& latex) {
    latex_ = latex;
    setAccessibleDescription(latex.isEmpty() ? QStringLiteral("No formula yet.") : latex);
    update();
}

void LatexPreview::setPointSize(qreal points) {
    points_ = points < 6.0 ? 6.0 : points;
    updateGeometry();
    update();
}

void LatexPreview::setAlignment(Qt::Alignment alignment) {
    alignment_ = alignment;
    update();
}

void LatexPreview::setCompact(bool compact) {
    if (compact_ == compact) {
        return;
    }
    compact_ = compact;
    setMinimumHeight(compact ? 52 : 120);
    setMaximumHeight(compact ? 72 : QWIDGETSIZE_MAX);
    updateGeometry();
    update();
}

void LatexPreview::setErrorText(const QString& text) {
    errorText_ = text;
    setAccessibleDescription(!text.isEmpty() ? text
                                             : (latex_.isEmpty() ? QStringLiteral("No formula yet.")
                                                                 : latex_));
    update();
}

QSize LatexPreview::sizeHint() const {
    return compact_ ? QSize(420, 66) : QSize(420, 170);
}

QSize LatexPreview::minimumSizeHint() const {
    return compact_ ? QSize(180, 52) : QSize(180, 110);
}

void LatexPreview::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setRenderHint(QPainter::TextAntialiasing, true);
    painter.fillRect(rect(), Palette::panelDeep());

    const qreal inset = compact_ ? 6.0 : 14.0;
    const QRectF canvas = QRectF(rect()).adjusted(inset, compact_ ? 5.0 : 12.0,
                                                 -inset, compact_ ? -5.0 : -12.0);
    painter.setPen(compact_ ? Palette::accent() : Palette::border());
    painter.drawRoundedRect(canvas, compact_ ? 5.0 : 6.0, compact_ ? 5.0 : 6.0);

    if (!errorText_.isEmpty()) {
        painter.setPen(Palette::red());
        QFont errorFont = font();
        errorFont.setPointSizeF(10.0);
        painter.setFont(errorFont);
        painter.drawText(canvas.adjusted(10, 8, -10, -8), Qt::AlignCenter | Qt::TextWordWrap,
                         errorText_);
        return;
    }

    QString latex = latex_;
    if (latex.isEmpty()) {
        painter.setPen(Palette::muted());
        painter.setFont(font());
        painter.drawText(canvas, Qt::AlignCenter, QStringLiteral("Write an equation to preview it"));
        return;
    }

    // The preview accepts both bare LaTeX and the delimiters the notes use.
    latex.replace(QStringLiteral("$$"), QString());
    latex.replace(QStringLiteral("\\["), QString());
    latex.replace(QStringLiteral("\\]"), QString());
    latex.replace(QStringLiteral("\\("), QString());
    latex.replace(QStringLiteral("\\)"), QString());
    latex.replace(QStringLiteral("$"), QString());

    Parser parser(latex);
    const Row row = parser.parseRowUntil(QChar());

    QFont base = font();
    base.setPointSizeF(points_);
    const Metrics metrics = measureRow(base, row, 1.0);
    const qreal availableWidth = std::max<qreal>(1.0, canvas.width() - (compact_ ? 18.0 : 28.0));
    const qreal renderScale = metrics.width > availableWidth
                                  ? std::max<qreal>(0.45, availableWidth / metrics.width)
                                  : 1.0;
    const qreal renderedWidth = metrics.width * renderScale;
    const qreal renderedAscent = metrics.ascent * renderScale;
    const qreal renderedDescent = metrics.descent * renderScale;

    qreal x = canvas.left() + (compact_ ? 9.0 : 14.0);
    if (alignment_ & Qt::AlignHCenter) {
        x = canvas.center().x() - renderedWidth / 2.0;
    } else if (alignment_ & Qt::AlignRight) {
        x = canvas.right() - (compact_ ? 9.0 : 14.0) - renderedWidth;
    }
    const qreal baseline = canvas.center().y() + (renderedAscent - renderedDescent) / 2.0;

    painter.setClipRect(canvas.adjusted(2.0, 2.0, -2.0, -2.0), Qt::IntersectClip);
    painter.setPen(Palette::accentSoft());
    drawRow(painter, base, row, x, baseline, renderScale);
}

} // namespace sigmos::ui
