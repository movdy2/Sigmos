// Screenshots and the headless smoke walk for the main window.
#include "MainWindow.h"

#include "AnalysisPage.h"
#include "Database.h"
#include "DistributionChart.h"
#include "FormulaSheet.h"
#include "HypothesisPage.h"
#include "I18n.h"
#include "LatexPreview.h"
#include "MainWindow.h"
#include "NotesPage.h"
#include "ProbabilityChart.h"
#include "ProbabilityLabPage.h"
#include "SessionPage.h"
#include "SessionStore.h"
#include "StudyContent.h"
#include "StudyHubPage.h"
#include "Theme.h"
#include "UiSupport.h"
#include "design/DesignPreview.h"
#include "ui_MainWindow.h"
#include "version.h"
#include <QAbstractButton>
#include <QButtonGroup>
#include <QCloseEvent>
#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QHash>
#include <QIcon>
#include <QImage>
#include <QKeySequence>
#include <QMessageBox>
#include <QPixmap>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QShortcut>
#include <QStringList>
#include <QTimer>
#include <QVBoxLayout>
#include <QtGlobal>
#include <algorithm>
#include <cstdlib>
#include <iostream>

#include <iostream>
#include <QCryptographicHash>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QImage>
#include <QStringList>

bool MainWindow::smokeVisitPages() {
    // The packaged build has to find its own data folder: this is the check that would have caught
    // the sample CSV being looked up in the compiler's directory.
    const QString dataDir = dataDirectory();
    if (!QFileInfo::exists(dataDir + QStringLiteral("/lab04_scores.csv"))) {
        std::cerr << "sigmos smoke: no data directory (looked in " << dataDir.toStdString() << ")\n";
        return false;
    }

    // The sidebar glyphs are SVG, which Qt reads through the qsvg image plugin. A package that ships
    // without that plugin loads no icon and shows blank buttons - no error, no crash, just a sidebar
    // that looks unfinished. Ask each icon for a pixmap instead of trusting the resource path.
    for (QAbstractButton* button : navGroup_->buttons()) {
        if (button->icon().isNull() || button->icon().pixmap(16, 16).isNull()) {
            std::cerr << "sigmos smoke: no icon for " << button->text().toStdString()
                      << " (is the qsvg image plugin installed?)\n";
            return false;
        }
    }

    // A lone '&' in a button label is a keyboard mnemonic, not text: it disappears and underlines
    // the letter after it, which is how "Notes & calculator" once rendered as "Notes calculator".
    for (QAbstractButton* button : navGroup_->buttons()) {
        const QString label = button->text();
        for (int index = 0; index < label.size();) {
            if (label[index] != QLatin1Char('&')) {
                ++index;
                continue;
            }
            if (index + 1 < label.size() && label[index + 1] == QLatin1Char('&')) {
                index += 2;   // a doubled ampersand is how a literal one is written
                continue;
            }
            std::cerr << "sigmos smoke: the nav label '" << label.toStdString()
                      << "' carries a mnemonic marker instead of an ampersand\n";
            return false;
        }
    }

    const sigmos::Language saved = language_;
    const int pages = static_cast<int>(navGroup_->buttons().size());
    for (int index = 0; index < pages; ++index) {
        showPage(index);
        QCoreApplication::processEvents();
        if (index != 5) {
            resetActivePage();
            QCoreApplication::processEvents();
        }
    }

    setLanguage(sigmos::Language::Arabic);
    QCoreApplication::processEvents();
    setLanguage(sigmos::Language::English);
    QCoreApplication::processEvents();
    setLanguage(saved);

    showPage(0);
    QCoreApplication::processEvents();

    if (!studyHubPage_->placeholderHidden()) {
        std::cerr << "sigmos smoke: the chapter help text is still shown behind an open chapter\n";
        return false;
    }

    // The widgets the last few batches added: a renamed field or a dropped form shows up here.
    const QStringList widgets = {
        QStringLiteral("expRateEdit"),   QStringLiteral("fDf2Edit"),
        QStringLiteral("estKindCombo"),  QStringLiteral("estMarginEdit"),
        QStringLiteral("residualTable"), QStringLiteral("tablesText"),
        QStringLiteral("btnExportChapter"), QStringLiteral("btnExportRunsCsv"),
        QStringLiteral("btnExportWorkbook")};
    for (const QString& name : widgets) {
        if (findChild<QWidget*>(name) == nullptr) {
            std::cerr << "sigmos smoke: missing widget " << name.toStdString() << '\n';
            return false;
        }
    }

    // Painted canvases expose nothing on their own, so they must carry a description. They are
    // found by type: the Designer names the instances `chart`, not the names the classes set.
    const QList<QWidget*> canvases = {findChild<ProbabilityChart*>(),
                                      findChild<DistributionChart*>(),
                                      findChild<LatexPreview*>()};
    const QStringList labels = {QStringLiteral("ProbabilityChart"),
                                QStringLiteral("DistributionChart"),
                                QStringLiteral("LatexPreview")};
    for (int index = 0; index < canvases.size(); ++index) {
        const QWidget* canvas = canvases.at(index);
        if (canvas == nullptr || canvas->accessibleName().isEmpty() ||
            canvas->accessibleDescription().isEmpty()) {
            std::cerr << "sigmos smoke: " << labels.at(index).toStdString()
                      << " has no accessible name or description\n";
            return false;
        }
    }

    // A logged run replays: the payload refills its page, the page recalculates, and the replay
    // neither fails nor writes a second copy of the run into the activity log.
    const auto runsBefore = session_.runs().size();
    if (!hypothesisPage_->loadPayload(
            "kind=t;tail=two;n=36;mean=82.4167;spread=9.6522;mu0=78;conf=95;alpha=0.05")) {
        std::cerr << "sigmos smoke: the hypothesis run did not replay\n";
        return false;
    }
    if (!probabilityPage_->loadPayload("dist=norm;x=115;mu=100;sigma=15")) {
        std::cerr << "sigmos smoke: the probability run did not replay\n";
        return false;
    }
    if (!analysisPage_->loadPayload("mode=3;f.estConfEdit=95")) {
        std::cerr << "sigmos smoke: the analysis run did not replay\n";
        return false;
    }
    if (!notesPage_->loadPayload("expr=2+3*4")) {
        std::cerr << "sigmos smoke: the calculator run did not replay\n";
        return false;
    }
    if (!studyHubPage_->loadPayload("formula=standard-error;unknown=n;v.SE=2;v.s=9.6")) {
        std::cerr << "sigmos smoke: the formula-solver run did not replay\n";
        return false;
    }
    // The solver panel shows the working: formula, substitution, answer and the round-trip check.
    const auto* working = findChild<QLabel*>(QStringLiteral("solverSubstitution"));
    if (working == nullptr || working->text().count(QChar('\n')) != 3 ||
        !working->text().contains(QStringLiteral("\u2713"))) {
        std::cerr << "sigmos smoke: the formula solver shows no working\n";
        return false;
    }
    QCoreApplication::processEvents();
    if (session_.runs().size() != runsBefore) {
        std::cerr << "sigmos smoke: replaying a run logged a duplicate\n";
        return false;
    }
    if (!probabilityPage_->loadPayload("sim=clt;n=30;trials=400")) {
        std::cerr << "sigmos smoke: the CLT run did not replay\n";
        return false;
    }
    if (hypothesisPage_->loadPayload("nonsense=1") ||
        probabilityPage_->loadPayload("kind=t;n=36") ||
        analysisPage_->loadPayload("mode=9") ||
        notesPage_->loadPayload("note=hello") ||
        studyHubPage_->loadPayload("formula=no-such-formula")) {
        std::cerr << "sigmos smoke: a foreign payload was accepted\n";
        return false;
    }
    return true;
}

namespace {

/// A page's shape without its pixels: how many widgets it has and where they sit. Two renders can
/// agree on every colour and still be wrong - a form that loses a hundred labels paints a cleaner
/// picture - so the baseline folder carries this beside the PNGs and the comparison reads both.
QString pageShape(QWidget* page) {
    QCryptographicHash hash(QCryptographicHash::Sha1);
    const QList<QWidget*> widgets = page->findChildren<QWidget*>();
    for (QWidget* widget : widgets) {
        const QRect geometry = widget->geometry();
        hash.addData(QByteArrayView(widget->metaObject()->className()));
        hash.addData(QByteArrayView(reinterpret_cast<const char*>(&geometry),
                                    static_cast<qsizetype>(sizeof(geometry))));
    }
    return QStringLiteral("%1 %2").arg(widgets.size()).arg(QString::fromLatin1(hash.result().toHex()));
}

}  // namespace

bool MainWindow::captureScreens(const QString& directory) {
    QDir folder;
    if (!folder.mkpath(directory)) {
        std::cerr << "sigmos screenshots: cannot create " << directory.toStdString() << '\n';
        return false;
    }
    folder = QDir(directory);

    const sigmos::Language saved = language_;
    resize(kScreenWidth, kScreenHeight);
    bool ok = true;
    QStringList manifest;
    const int pages = static_cast<int>(navGroup_->buttons().size());
    for (const sigmos::Language language : {sigmos::Language::English, sigmos::Language::Arabic}) {
        setLanguage(language);
        for (int page = 0; page < pages; ++page) {
            showPage(page);
            QCoreApplication::processEvents();
            const QString path = folder.filePath(screenFileName(page, language));
            if (!grab().save(path, "PNG")) {
                std::cerr << "sigmos screenshots: cannot write " << path.toStdString() << '\n';
                ok = false;
            }
            const QString name = screenFileName(page, language).section(QLatin1Char('.'), 0, 0);
            manifest << name + QLatin1Char(' ') + pageShape(ui_->pages->currentWidget());
        }
    }
    setLanguage(saved);
    showPage(0);
    QCoreApplication::processEvents();

    QFile shapes(folder.filePath(QStringLiteral("pages.txt")));
    if (shapes.open(QIODevice::WriteOnly | QIODevice::Text)) {
        shapes.write(manifest.join(QLatin1Char('\n')).toUtf8());
        shapes.write("\n");
        shapes.close();
    } else {
        std::cerr << "sigmos screenshots: cannot write pages.txt\n";
        ok = false;
    }

    if (ok) {
        std::cout << "sigmos screenshots: " << (pages * 2) << " screens written to "
                  << directory.toStdString() << '\n';
    }
    return ok;
}

bool MainWindow::compareScreens(const QString& directory) {
    const sigmos::Language saved = language_;
    resize(kScreenWidth, kScreenHeight);
    bool ok = true;
    int compared = 0;

    // The structural half of the comparison. Pixels catch a moved pixel; shape catches a page that
    // lost a hundred labels and painted something that still looks tidy. Absent manifest, the
    // comparison is the pixels alone, which is how the folder was before this existed.
    QHash<QString, QString> expectedShapes;
    QFile shapes(QDir(directory).filePath(QStringLiteral("pages.txt")));
    if (shapes.open(QIODevice::ReadOnly | QIODevice::Text)) {
        const QStringList lines =
            QString::fromUtf8(shapes.readAll()).split(QLatin1Char('\n'), Qt::SkipEmptyParts);
        for (const QString& line : lines) {
            const QStringList parts = line.split(QLatin1Char(' '));
            if (parts.size() == 3) {
                expectedShapes.insert(parts.at(0), parts.at(1) + QLatin1Char(' ') + parts.at(2));
            }
        }
        shapes.close();
    }
    int shapeChecks = 0;
    const int pages = static_cast<int>(navGroup_->buttons().size());
    for (const sigmos::Language language : {sigmos::Language::English, sigmos::Language::Arabic}) {
        setLanguage(language);
        for (int page = 0; page < pages; ++page) {
            showPage(page);
            QCoreApplication::processEvents();
            const QString name = screenFileName(page, language);
            const QImage fresh = grab().toImage().convertToFormat(QImage::Format_RGB32);
            // After the grab, not before: grab() forces the layout pass that creates whatever the
            // page builds on first show, and a shape measured earlier is a shape of a half-built page.
            const QString leaf = name.section(QLatin1Char('.'), 0, 0);
            if (expectedShapes.contains(leaf)) {
                const QString actual = pageShape(ui_->pages->currentWidget());
                ++shapeChecks;
                if (actual != expectedShapes.value(leaf)) {
                    std::cerr << "sigmos screenshots: " << name.toStdString()
                              << " changed shape (" << expectedShapes.value(leaf).toStdString()
                              << " -> " << actual.toStdString() << ")\n";
                    ok = false;
                }
            }
            const QImage baseline =
                QImage(QDir(directory).filePath(name)).convertToFormat(QImage::Format_RGB32);
            if (baseline.isNull()) {
                std::cerr << "sigmos screenshots: no baseline for " << name.toStdString() << '\n';
                ok = false;
                continue;
            }
            if (baseline.size() != fresh.size()) {
                std::cerr << "sigmos screenshots: " << name.toStdString() << " changed size ("
                          << baseline.width() << 'x' << baseline.height() << " -> "
                          << fresh.width() << 'x' << fresh.height() << ")\n";
                ok = false;
                continue;
            }
            const sigmos::ui::ScreenDifference difference =
                sigmos::ui::compareScreen(fresh, baseline, kChannelTolerance);
            ++compared;
            const double share = difference.share(fresh.width(), fresh.height());
            if (share > kMaxMovedPercent) {
                std::cerr << "sigmos screenshots: " << name.toStdString() << " moved ("
                          << QString::number(share, 'f', 3).toStdString() << "% of the pixels, "
                          << difference.moved << " px in x=" << difference.left << ".."
                          << difference.right << ", y=" << difference.top << ".." << difference.bottom
                          << ")\n";
                ok = false;
            }
        }
    }
    setLanguage(saved);
    showPage(0);
    QCoreApplication::processEvents();
    if (ok) {
        std::cout << "sigmos screenshots: " << compared << " screens match the baselines\n";
    }
    return ok;
}
