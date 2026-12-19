#include "I18n.h"

#include <QAbstractButton>
#include <QAbstractSpinBox>
#include <QAction>
#include <QComboBox>
#include <QGroupBox>
#include <QLabel>
#include <QLineEdit>
#include <QMainWindow>
#include <QMenu>
#include <QMenuBar>
#include <QSettings>
#include <QSignalBlocker>
#include <QTabWidget>
#include <QWidget>

#include <QStringList>

namespace sigmos::ui {
namespace {

const char* kSettingsGroup = "ui";
const char* kLanguageKey = "language";

/// Widgets whose content is a value, a formula or a drawing: always left-to-right, whatever the
/// interface language does to the surrounding labels.
bool staysLeftToRight(const QWidget& widget) {
    static const QStringList names = {
        QStringLiteral("formulaText"),      QStringLiteral("solverResult"),
        QStringLiteral("solverSubstitution"), QStringLiteral("chapterFormula"),
        QStringLiteral("chapterFormulaCondition"), QStringLiteral("chapterMeta"),
        QStringLiteral("tileRunsValue"),    QStringLiteral("tileEquationsValue"),
        QStringLiteral("tileFormulasValue"), QStringLiteral("tileAreasValue"),
        QStringLiteral("latexEdit"),        QStringLiteral("calcInput"),
        QStringLiteral("calcResult"),       QStringLiteral("calculatorAns"),
        QStringLiteral("runsTable"),        QStringLiteral("chapterList"),
        QStringLiteral("lcdN"),              QStringLiteral("lcdTest"),
        QStringLiteral("lcdStat"),           QStringLiteral("lcdDf"),
        QStringLiteral("lcdSe"),             QStringLiteral("lcdCrit"),
        QStringLiteral("lcdCiLow"),          QStringLiteral("lcdCiHigh"),
        QStringLiteral("lcdMargin"),         QStringLiteral("lcdDiff"),
        QStringLiteral("lcdEffect"),         QStringLiteral("reportView"),
        QStringLiteral("sessionList"),
        QStringLiteral("residualTable"),   QStringLiteral("tablesText"),
        QStringLiteral("summaryCi"), QStringLiteral("chartSubtitle"),
    };
    return names.contains(widget.objectName());
}

QString translate(const QString& text, sigmos::Language language) {
    if (text.isEmpty()) {
        return text;
    }
    return QString::fromStdString(sigmos::localize(text.toStdString(), language));
}

void applyToWidget(QWidget& widget, sigmos::Language language) {
    if (auto* label = qobject_cast<QLabel*>(&widget)) {
        label->setText(translate(label->text(), language));
    } else if (auto* button = qobject_cast<QAbstractButton*>(&widget)) {
        button->setText(translate(button->text(), language));
    } else if (auto* box = qobject_cast<QGroupBox*>(&widget)) {
        box->setTitle(translate(box->title(), language));
    } else if (auto* edit = qobject_cast<QLineEdit*>(&widget)) {
        edit->setPlaceholderText(translate(edit->placeholderText(), language));
    } else if (auto* tabs = qobject_cast<QTabWidget*>(&widget)) {
        for (int index = 0; index < tabs->count(); ++index) {
            tabs->setTabText(index, translate(tabs->tabText(index), language));
        }
    }

    if (auto* combo = qobject_cast<QComboBox*>(&widget);
        combo != nullptr && combo->objectName() == QStringLiteral("formulaChapterCombo")) {
        const QSignalBlocker blocker(combo);
        for (int row = 0; row < combo->count(); ++row) {
            combo->setItemText(row, translate(combo->itemText(row), language));
        }
    }

    // Inputs, read-outs and canvases keep the numbers in reading order.
    if (qobject_cast<QLineEdit*>(&widget) != nullptr ||
        qobject_cast<QComboBox*>(&widget) != nullptr ||
        qobject_cast<QAbstractSpinBox*>(&widget) != nullptr || staysLeftToRight(widget)) {
        widget.setLayoutDirection(Qt::LeftToRight);
    }
}

void applyToChildren(QWidget& parent, sigmos::Language language) {
    applyToWidget(parent, language);
    const auto children = parent.findChildren<QWidget*>();
    for (QWidget* child : children) {
        applyToWidget(*child, language);
    }
    for (QAction* action : parent.findChildren<QAction*>()) {
        if (action->isSeparator()) {
            continue;
        }
        action->setText(translate(action->text(), language));
    }
}

} // namespace

sigmos::Language loadLanguage() {
    QSettings settings;
    const QString tag = settings.value(QString::fromLatin1(kSettingsGroup) + "/" +
                                           QString::fromLatin1(kLanguageKey),
                                       QStringLiteral("en"))
                            .toString();
    return sigmos::languageFromTag(tag.toStdString());
}

void saveLanguage(sigmos::Language language) {
    QSettings settings;
    settings.setValue(QString::fromLatin1(kSettingsGroup) + "/" + QString::fromLatin1(kLanguageKey),
                      QString::fromStdString(sigmos::languageTag(language)));
}

QString localized(const QString& text, sigmos::Language language) {
    return translate(text, language);
}

void applyLanguage(QWidget& root, sigmos::Language language) {
    const Qt::LayoutDirection direction =
        language == sigmos::Language::Arabic ? Qt::RightToLeft : Qt::LeftToRight;

    root.setLayoutDirection(direction);
    applyToChildren(root, language);

    if (auto* menuBar = root.findChild<QMenuBar*>()) {
        menuBar->setLayoutDirection(direction);
        for (QAction* action : menuBar->actions()) {
            if (QMenu* menu = action->menu()) {
                menu->setLayoutDirection(direction);
                menu->setTitle(translate(menu->title(), language));
            }
        }
    }
    root.setWindowTitle(translate(root.windowTitle(), language));
}

} // namespace sigmos::ui
