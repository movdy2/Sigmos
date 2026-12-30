#include "MainWindow.h"

#include "design/DesignPreview.h"
#include "DistributionChart.h"
#include "LatexPreview.h"
#include "ProbabilityChart.h"

#include "ui_MainWindow.h"

#include "AnalysisPage.h"
#include "HypothesisPage.h"
#include "StudyHubPage.h"
#include "NotesPage.h"
#include "ProbabilityLabPage.h"
#include "SessionPage.h"
#include "Database.h"
#include "FormulaSheet.h"
#include "I18n.h"
#include "SessionStore.h"
#include "StudyContent.h"
#include "Theme.h"
#include "UiSupport.h"
#include "version.h"

#include <QAbstractButton>
#include <QAction>
#include <QCheckBox>
#include <QComboBox>
#include <QCloseEvent>
#include <QButtonGroup>
#include <QIcon>
#include <QColor>
#include <QPainter>
#include <QMessageBox>
#include <QPushButton>
#include <QLineEdit>
#include <QListWidget>
#include <QTableWidget>
#include <QScrollArea>
#include <QStackedWidget>
#include <QTabWidget>
#include <QLabel>
#include <QCoreApplication>
#include <QCryptographicHash>
#include <QFile>
#include <QFileDialog>
#include <QPlainTextEdit>
#include <QVBoxLayout>
#include <QDialogButtonBox>
#include <QDialog>
#include <QEvent>
#include <QHash>
#include <QDir>
#include <QImage>
#include <QPixmap>
#include <QKeySequence>
#include <QShortcut>
#include <QStringList>
#include <QTemporaryDir>

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <QTimer>
#include <QtGlobal>

namespace sigmos::ui {

namespace {

/// The glyph drawn twice: the guide's primary text for the resting button, and the canvas colour for
/// the checked one, where the accent plate sits behind it and #ebdbb2 on #458588 is thin.
QIcon navGlyph(const QString& path) {
    const QPixmap base(path);
    if (base.isNull()) {
        return QIcon(path);   // --smoke reports a null icon, and it should stay reportable
    }
    const QPixmap scaled = base.scaled(16, 16, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    QIcon icon(scaled);
    QPixmap on(scaled.size());
    on.fill(Qt::transparent);
    QPainter painter(&on);
    painter.drawPixmap(0, 0, scaled);
    painter.setCompositionMode(QPainter::CompositionMode_SourceIn);
    painter.fillRect(on.rect(), QColor(0x28, 0x28, 0x28));
    painter.end();
    icon.addPixmap(on, QIcon::Normal, QIcon::On);
    return icon;
}

}  // namespace

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent), ui_(new Ui::MainWindow) {
    ui_->setupUi(this);
    setWindowTitle(QStringLiteral("Sigmos \u00b7 Math 105 Probability & Statistics"));
    engineCaption_ = ui_->statusLeft->text();
    language_ = loadLanguage();

    openDatabase();
    buildPages();
    connectSignals();
    connectActions();
    refreshSidebar();

    restoreUiState();
    showStatus(engineCaption_, QStringLiteral("ready"));
    ui_->appDocument->setText(QStringLiteral("\u2014 %1").arg(QString::fromStdString(session_.title())));
    ui_->statusRight->setText(QStringLiteral("%1 %2")
                                  .arg(QString::fromLatin1(kAppName),
                                       QString::fromLatin1(kVersion)));
    setLanguage(language_);
}

namespace {

/// One fixed size for every screen: a grab of a resized window is what the baselines hold.
constexpr int kScreenWidth = 1360;
constexpr int kScreenHeight = 860;
/// The tolerance lives with the comparison in UiSupport.h, so the design screens are measured with
/// the same eye as the pages.
constexpr int kChannelTolerance = sigmos::ui::kScreenshotChannelTolerance;
constexpr double kMaxMovedPercent = sigmos::ui::kScreenshotMaxMovedPercent;

QString screenFileName(int page, sigmos::Language language) {
    return QStringLiteral("%1_%2.png")
        .arg(page, 2, 10, QLatin1Char('0'))
        .arg(language == sigmos::Language::Arabic ? QStringLiteral("ar") : QStringLiteral("en"));
}

} // namespace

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
    const auto* testEquation =
        hypothesisPage_->findChild<LatexPreview*>(QStringLiteral("testEquationPreview"));
    if (testEquation == nullptr || !testEquation->latex().contains(QStringLiteral("\\frac")) ||
        !testEquation->latex().contains(QStringLiteral("\\bar{x}"))) {
        std::cerr << "sigmos smoke: the hypothesis result is missing its rendered test equation\n";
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
    const auto* solvedEquation =
        findChild<LatexPreview*>(QStringLiteral("solverResultPreview"));
    if (solvedEquation == nullptr || !solvedEquation->latex().contains(QStringLiteral("="))) {
        std::cerr << "sigmos smoke: the formula result is missing its rendered equation\n";
        return false;
    }
    const auto* working = findChild<QWidget*>(QStringLiteral("solverWorkingContainer"));
    const QList<LatexPreview*> workingSteps = working == nullptr
                                                  ? QList<LatexPreview*>{}
                                                  : working->findChildren<LatexPreview*>(
                                                        QStringLiteral("solverStepPreview"));
    if (workingSteps.size() != 4 ||
        !workingSteps.constLast()->accessibleDescription().contains(QStringLiteral("\u2713"))) {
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
    const int auditWidth = qEnvironmentVariableIntValue("SIGMOS_AUDIT_W");
    const int auditHeight = qEnvironmentVariableIntValue("SIGMOS_AUDIT_H");
    if (auditWidth > 0 || auditHeight > 0) {
        // MainWindow.ui sets a 1280x760 minimum for the regular desktop app. Audit renders need to
        // exercise narrower viewports too; relax only the runtime constraints for this capture.
        setMinimumSize(1, 1);
        ui_->centralWidget->setMinimumSize(1, 1);
    }
    resize(auditWidth > 0 ? auditWidth : kScreenWidth,
           auditHeight > 0 ? auditHeight : kScreenHeight);
    QCoreApplication::processEvents();
    if (auditWidth > 0 || auditHeight > 0) {
        std::cout << "sigmos audit capture: requested "
                  << (auditWidth > 0 ? auditWidth : kScreenWidth) << "x"
                  << (auditHeight > 0 ? auditHeight : kScreenHeight) << ", effective " << width()
                  << "x" << height() << '\n';
    }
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

void MainWindow::openDatabase() {
    database_ = std::make_unique<sigmos::data::Database>();
    std::string error;
    if (!database_->open(sigmos::data::Database::defaultPath(), &error)) {
        database_.reset();
        return;
    }
    if (!database_->prepare(sigmos::formulaSheet(), sigmos::studyChapters(), &error)) {
        database_.reset();
    }
}

void MainWindow::restoreUiState() {
    int page = 0;
    std::string value;
    if (database_ != nullptr && database_->isOpen() && database_->setting("ui.lastPage", value)) {
        bool ok = false;
        const int stored = QString::fromStdString(value).toInt(&ok);
        const int pages = static_cast<int>(navGroup_->buttons().size());
        if (ok && stored >= 0 && stored < pages) {
            page = stored;
        }
    }
    showPage(page);

    if (database_ != nullptr && database_->isOpen() && database_->setting("ui.geometry", value) &&
        !value.empty()) {
        restoreGeometry(QByteArray::fromBase64(QByteArray::fromStdString(value)));
    }
}

void MainWindow::saveUiState() {
    if (database_ == nullptr || !database_->isOpen()) {
        return;
    }
    database_->setSetting("ui.lastPage", std::to_string(ui_->pages->currentIndex()));
    database_->setSetting("ui.geometry", saveGeometry().toBase64().toStdString());
}

void MainWindow::closeEvent(QCloseEvent* event) {
    saveUiState();
    QMainWindow::closeEvent(event);
}

void MainWindow::persistSession() {
    if (database_ == nullptr || !database_->isOpen()) {
        return;
    }
    database_->saveSession(session_);
}

void MainWindow::setLanguage(sigmos::Language language) {
    language_ = language;
    applyLanguage(*this, language_);
    saveLanguage(language_);
    if (sessionPage_ != nullptr) {
        sessionPage_->retranslateEmptyState();
    }
    if (studyHubPage_ != nullptr) {
        studyHubPage_->refresh();
        studyHubPage_->retranslatePractice();
    }
    if (notesPage_ != nullptr) {
        notesPage_->retranslateDynamicContent();
    }
    refreshSidebar();

    // The action always names the language it switches to, so it is set after the walk.
    const sigmos::Language other = language_ == sigmos::Language::Arabic
                                       ? sigmos::Language::English
                                       : sigmos::Language::Arabic;
    ui_->actionLanguage->setText(
        QString::fromStdString(sigmos::languageName(other)));
    showStatus(engineCaption_, QStringLiteral("ready"));
}

void MainWindow::toggleLanguage() {
    setLanguage(language_ == sigmos::Language::Arabic ? sigmos::Language::English
                                                      : sigmos::Language::Arabic);
}

MainWindow::~MainWindow() {
    delete ui_;
}

void MainWindow::buildPages() {
    studyHubPage_ = new StudyHubPage(this);
    hypothesisPage_ = new HypothesisPage(this);
    analysisPage_ = new AnalysisPage(this);
    probabilityPage_ = new ProbabilityLabPage(this);
    notesPage_ = new NotesPage(this);
    sessionPage_ = new SessionPage(this);

    studyHubPage_->attachSession(&session_);
    if (database_ != nullptr) {
        // The database is the runtime source of truth; the compiled catalogue only seeded it.
        studyHubPage_->setCatalogue(database_->formulas(), database_->chapters());
    }
    hypothesisPage_->attachSession(&session_);
    analysisPage_->attachSession(&session_);
    probabilityPage_->attachSession(&session_);
    notesPage_->attachSession(&session_);
    sessionPage_->attachSession(&session_);
    notesPage_->refreshFromSession();

    ui_->pages->addWidget(studyHubPage_);
    ui_->pages->addWidget(hypothesisPage_);
    ui_->pages->addWidget(analysisPage_);
    ui_->pages->addWidget(probabilityPage_);
    ui_->pages->addWidget(notesPage_);
    ui_->pages->addWidget(sessionPage_);

    navGroup_ = new QButtonGroup(this);
    navGroup_->setExclusive(true);
    navGroup_->addButton(ui_->btnNavStudyHub, 0);
    navGroup_->addButton(ui_->btnNavHypothesis, 1);
    navGroup_->addButton(ui_->btnNavAnalysis, 2);
    navGroup_->addButton(ui_->btnNavProbability, 3);
    navGroup_->addButton(ui_->btnNavNotes, 4);
    navGroup_->addButton(ui_->btnNavSession, 5);
    for (QPushButton* button : {ui_->btnNavStudyHub, ui_->btnNavHypothesis,
                               ui_->btnNavAnalysis, ui_->btnNavProbability,
                               ui_->btnNavNotes, ui_->btnNavSession}) {
        button->setCheckable(true);
        button->setProperty("active", QStringLiteral("false"));
    }

    // One glyph per entry, from the Lucide set in assets/icons/nav (ISC, recoloured to the
    // style guide's primary text), so the sidebar reads as a list of destinations and not as
    // six equal words.
    const QSize navIcon(16, 16);
    const struct { QPushButton* button; const char* icon; } navIcons[] = {
        {ui_->btnNavStudyHub, ":/icons/nav/study-hub.svg"},
        {ui_->btnNavHypothesis, ":/icons/nav/hypothesis.svg"},
        {ui_->btnNavAnalysis, ":/icons/nav/analysis.svg"},
        {ui_->btnNavProbability, ":/icons/nav/probability.svg"},
        {ui_->btnNavNotes, ":/icons/nav/notes.svg"},
        {ui_->btnNavSession, ":/icons/nav/session.svg"},
    };
    for (const auto& entry : navIcons) {
        entry.button->setIcon(navGlyph(QString::fromLatin1(entry.icon)));
        entry.button->setIconSize(navIcon);
    }
}

void MainWindow::connectSignals() {
    connect(navGroup_, &QButtonGroup::idClicked, this, [this](int id) { showPage(id); });

    connect(ui_->btnMinimize, &QPushButton::clicked, this, &QWidget::showMinimized);
    connect(ui_->btnMaximize, &QPushButton::clicked, this, [this] {
        isMaximized() ? showNormal() : showMaximized();
    });
    connect(ui_->btnClose, &QPushButton::clicked, this, &QWidget::close);

    const auto connectLocalizedStatus = [this](auto* page, auto signal) {
        connect(page, signal, this, [this, page](const QString& text, const QString& state) {
            // Page-owned readouts are often created after the initial language walk. Re-run the
            // reversible translation pass after each completed interaction so dynamic results do
            // not remain English in an Arabic session.
            applyLanguage(*page, language_);
            showStatus(localized(text, language_), state);
        });
    };
    const auto connectLocalizedNotice = [this](auto* page, auto signal) {
        connect(page, signal, this, [this, page](const QString& text) {
            applyLanguage(*page, language_);
            showNotice(localized(text, language_));
        });
    };
    const auto relocalizeAfterInteraction = [this](QWidget* page) {
        const auto refresh = [this, page] { applyLanguage(*page, language_); };
        for (QComboBox* combo : page->findChildren<QComboBox*>()) {
            connect(combo, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
                    [refresh](int) { refresh(); });
        }
        for (QAbstractButton* button : page->findChildren<QAbstractButton*>()) {
            connect(button, &QAbstractButton::clicked, this, [refresh](bool) { refresh(); });
        }
    };

    connect(studyHubPage_, &StudyHubPage::navigateRequested, this,
            [this](int index) { showPage(index); });
    connectLocalizedStatus(studyHubPage_, &StudyHubPage::statusChanged);
    // A logged run that carries its inputs reopens the page that produced it and runs again.
    connect(studyHubPage_, &StudyHubPage::runRecallRequested, this,
            [this](const QString& area, const QString& payload) { replayRun(area, payload); });
    connectLocalizedStatus(hypothesisPage_, &HypothesisPage::statusChanged);
    connect(hypothesisPage_, &HypothesisPage::datasetChanged, this, [this](const QString& label) {
        ui_->statusDataset->setText(localized(label, language_));
    });
    connectLocalizedNotice(hypothesisPage_, &HypothesisPage::noticeRequested);
    connectLocalizedStatus(analysisPage_, &AnalysisPage::statusChanged);
    connectLocalizedNotice(analysisPage_, &AnalysisPage::noticeRequested);
    connect(analysisPage_, &AnalysisPage::runRecorded, this, &MainWindow::refreshWorkspace);
    connectLocalizedStatus(probabilityPage_, &ProbabilityLabPage::statusChanged);
    connectLocalizedNotice(probabilityPage_, &ProbabilityLabPage::noticeRequested);
    connectLocalizedStatus(notesPage_, &NotesPage::statusChanged);
    connectLocalizedNotice(notesPage_, &NotesPage::noticeRequested);
    connectLocalizedStatus(sessionPage_, &SessionPage::statusChanged);
    connectLocalizedNotice(sessionPage_, &SessionPage::noticeRequested);

    relocalizeAfterInteraction(studyHubPage_);
    relocalizeAfterInteraction(hypothesisPage_);
    relocalizeAfterInteraction(analysisPage_);
    relocalizeAfterInteraction(probabilityPage_);
    relocalizeAfterInteraction(notesPage_);
    relocalizeAfterInteraction(sessionPage_);

    // Any page that writes to the session refreshes the sidebar counters and the Session page.
    connect(studyHubPage_, &StudyHubPage::runRecorded, this, &MainWindow::refreshWorkspace);
    connect(studyHubPage_, &StudyHubPage::sessionChanged, this, &MainWindow::refreshWorkspace);
    connect(hypothesisPage_, &HypothesisPage::runRecorded, this, &MainWindow::refreshWorkspace);
    connect(probabilityPage_, &ProbabilityLabPage::runRecorded, this,
            &MainWindow::refreshWorkspace);
    connect(notesPage_, &NotesPage::sessionChanged, this, &MainWindow::refreshWorkspace);
    connect(sessionPage_, &SessionPage::sessionChanged, this, &MainWindow::refreshWorkspace);
    connect(sessionPage_, &SessionPage::sessionLoaded, this, [this] {
        notesPage_->refreshFromSession();
        studyHubPage_->refresh();
        refreshWorkspace();
        ui_->appDocument->setText(
            QStringLiteral("\u2014 %1").arg(QString::fromStdString(session_.title())));
    });
}

void MainWindow::connectActions() {
    connect(ui_->actionImportCsv, &QAction::triggered, this, [this] {
        showPage(1);
        hypothesisPage_->importCsv();
    });
    connect(ui_->actionLoadSample, &QAction::triggered, this, [this] {
        showPage(1);
        hypothesisPage_->loadSampleDataset();
    });
    connect(ui_->actionSaveSession, &QAction::triggered, this, [this] {
        notesPage_->flushToSession();
        showPage(4);
        sessionPage_->saveSessionFile();
    });
    connect(ui_->actionOpenSession, &QAction::triggered, this, [this] {
        showPage(4);
        sessionPage_->refreshFileList();
        sessionPage_->openSelectedSession();
    });
    connect(ui_->actionExportMarkdown, &QAction::triggered, this, &MainWindow::exportActivePage);
    connect(ui_->actionPrintReport, &QAction::triggered, this, [this] {
        notesPage_->flushToSession();
        sessionPage_->refreshReport();
        showPage(4);
        sessionPage_->printReport();
    });
    connect(ui_->actionQuit, &QAction::triggered, this, &QWidget::close);
    connect(ui_->actionRecalculate, &QAction::triggered, this, [this] {
        if (ui_->pages->currentIndex() == 1) {
            hypothesisPage_->runCalculation();
        } else if (ui_->pages->currentIndex() == 2) {
            analysisPage_->run();
        } else if (ui_->pages->currentIndex() == 3) {
            probabilityPage_->calculate();
        } else {
            showPage(0);
            studyHubPage_->solve();
        }
    });
    connect(ui_->actionResetInputs, &QAction::triggered, this, &MainWindow::resetActivePage);
    // Keyboard: Ctrl+F reaches the hub search from any page, Ctrl+Shift+E exports the active page.
    auto* find = new QShortcut(QKeySequence::Find, this);
    connect(find, &QShortcut::activated, this, [this] {
        showPage(0);
        studyHubPage_->focusSearch();
    });
    auto* exportShortcut = new QShortcut(QKeySequence(QStringLiteral("Ctrl+Shift+E")), this);
    connect(exportShortcut, &QShortcut::activated, this, &MainWindow::exportActivePage);
    connect(ui_->actionShowStudyHub, &QAction::triggered, this, [this] { showPage(0); });
    connect(ui_->actionShowHypothesis, &QAction::triggered, this, [this] { showPage(1); });
    connect(ui_->actionShowAnalysis, &QAction::triggered, this, [this] { showPage(2); });
    connect(ui_->actionShowProbability, &QAction::triggered, this, [this] { showPage(3); });
    connect(ui_->actionShowNotes, &QAction::triggered, this, [this] { showPage(4); });
    connect(ui_->actionShowSession, &QAction::triggered, this, [this] { showPage(5); });
    connect(ui_->actionAbout, &QAction::triggered, this, &MainWindow::showAbout);
    connect(ui_->actionFormulaSheet, &QAction::triggered, this, &MainWindow::showFormulaSheet);
    connect(ui_->actionDesignPreview, &QAction::triggered, this, &MainWindow::showDesignPreview);
    connect(ui_->actionLanguage, &QAction::triggered, this, &MainWindow::toggleLanguage);
}

void MainWindow::showPage(int index) {
    ui_->pages->setCurrentIndex(index);
    if (QAbstractButton* button = navGroup_->button(index)) {
        button->setChecked(true);
    }
    const int count = static_cast<int>(navGroup_->buttons().size());
    for (int position = 0; position < count; ++position) {
        QPushButton* button = qobject_cast<QPushButton*>(navGroup_->button(position));
        if (button == nullptr) {
            continue;
        }
        setState(button, "active", position == index ? QStringLiteral("true")
                                                     : QStringLiteral("false"));
    }
    if (index == 5) {
        notesPage_->flushToSession();
        sessionPage_->refreshRuns();
        sessionPage_->refreshReport();
    }
}

void MainWindow::showStatus(const QString& text, const QString& state) {
    ui_->statusLeft->setText(localized(text, language_));
    ui_->statusLeft->setProperty("state", state);
    repolish(ui_->statusLeft);
}

void MainWindow::showNotice(const QString& text) {
    ui_->statusRight->setText(localized(text, language_));
    QTimer::singleShot(6000, this, [this] {
        ui_->statusRight->setText(QStringLiteral("%1 %2")
                                      .arg(QString::fromLatin1(kAppName),
                                           QString::fromLatin1(kVersion)));
    });
}

bool MainWindow::exercisePages() {
    // A handler that opens a modal dialog would wait forever here: nothing in a headless run can
    // dismiss it, and a hung test tells nobody which button did it. The watchdog turns that hang into
    // one line and exit code 2.
    QTimer::singleShot(20000, [] {
        std::cerr << "sigmos exercise: a page waited for input (20 s), so one of its handlers opened "
                     "a dialog it should not need with the values the form starts with\n";
        std::_Exit(2);
    });

    int pressed = 0;
    int sessionFiles = 0;

    // Exercise the shared form serializer independently of any one page: capture named controls,
    // restore them, and reject an out-of-range combo payload without partially editing the form.
    QWidget supportForm;
    auto* supportMode = new QComboBox(&supportForm);
    supportMode->setObjectName(QStringLiteral("mode"));
    supportMode->addItems({QStringLiteral("first"), QStringLiteral("second")});
    auto* supportValue = new QLineEdit(&supportForm);
    supportValue->setObjectName(QStringLiteral("value"));
    auto* unnamedSupportValue = new QLineEdit(&supportForm);
    unnamedSupportValue->setText(QStringLiteral("runtime row"));
    supportMode->setCurrentIndex(1);
    supportValue->setText(QStringLiteral("saved"));
    const auto captured = captureForm(&supportForm);
    std::map<std::string, std::string> supportFields(captured.begin(), captured.end());
    supportMode->setCurrentIndex(0);
    supportValue->setText(QStringLiteral("changed"));
    if (captured.size() != 2 || !restoreForm(&supportForm, supportFields) ||
        supportMode->currentIndex() != 1 || supportValue->text() != QStringLiteral("saved") ||
        !captureForm(nullptr).empty() || restoreForm(nullptr, supportFields)) {
        std::cerr << "sigmos exercise: shared form capture/restore did not round-trip\n";
        return false;
    }
    auto withMetadata = supportFields;
    withMetadata["session.title"] = "not a form field";
    if (!restoreForm(&supportForm, withMetadata)) {
        std::cerr << "sigmos exercise: non-form payload metadata blocked form restoration\n";
        return false;
    }
    bool replaying = false;
    {
        const ReplayGuard guard(replaying);
        if (!replaying) {
            std::cerr << "sigmos exercise: the replay guard did not raise its flag\n";
            return false;
        }
    }
    if (replaying || qstr(sstr(QStringLiteral("round trip"))) != QStringLiteral("round trip")) {
        std::cerr << "sigmos exercise: shared state or string conversion did not round-trip\n";
        return false;
    }
    QImage screenBaseline(3, 2, QImage::Format_ARGB32);
    screenBaseline.fill(Qt::black);
    QImage screenFresh = screenBaseline;
    const ScreenDifference unchanged = compareScreen(screenFresh, screenBaseline,
                                                       kScreenshotChannelTolerance);
    if (unchanged.moved != 0 || unchanged.right != -1 || unchanged.bottom != -1 ||
        unchanged.share(0, 2) != 100.0 || unchanged.share(3, 2) != 0.0) {
        std::cerr << "sigmos exercise: screenshot comparison mishandled an unchanged/empty image\n";
        return false;
    }
    screenFresh.setPixelColor(2, 1, QColor(20, 0, 0));
    const ScreenDifference moved = compareScreen(screenFresh, screenBaseline,
                                                   kScreenshotChannelTolerance);
    if (moved.moved != 1 || moved.left != 2 || moved.right != 2 || moved.top != 1 ||
        moved.bottom != 1 || moved.share(3, 2) <= 0.0) {
        std::cerr << "sigmos exercise: screenshot comparison lost the moved-pixel bounds\n";
        return false;
    }
    const std::map<std::string, std::string> invalidCombo = {
        {"f.mode", "99"}, {"f.value", "partial mutation"}};
    supportMode->setCurrentIndex(0);
    supportValue->setText(QStringLiteral("keep"));
    if (restoreForm(&supportForm, invalidCombo) || supportMode->currentIndex() != 0 ||
        supportValue->text() != QStringLiteral("keep")) {
        std::cerr << "sigmos exercise: an invalid combo payload partially restored the form\n";
        return false;
    }
    const std::map<std::string, std::string> movedField = {
        {"f.mode", "1"}, {"f.removedControl", "old value"}};
    if (restoreForm(&supportForm, movedField) || supportMode->currentIndex() != 0 ||
        supportValue->text() != QStringLiteral("keep")) {
        std::cerr << "sigmos exercise: a removed form field partially restored the form\n";
        return false;
    }
    QLabel helperBadge;
    setBadge(&helperBadge, QStringLiteral("READY"), QStringLiteral("ready"));
    setDecision(&helperBadge, QStringLiteral("KEEP"), QStringLiteral("keep"));
    setBadge(nullptr, QStringLiteral("ignored"), QStringLiteral("ready"));
    setDecision(nullptr, QStringLiteral("ignored"), QStringLiteral("keep"));
    repolish(nullptr);
#ifndef Q_OS_WIN
    // Windows uses a native print dialog that the offscreen timer harness cannot dismiss reliably.
    QWidget printParent;
    bool printDialogCancelled = false;
    QTimer::singleShot(0, &printParent, [&printParent, &printDialogCancelled] {
        const auto dialogs = printParent.findChildren<QPrintDialog*>();
        if (!dialogs.isEmpty()) {
            printDialogCancelled = true;
            dialogs.front()->reject();
        }
    });
    if (printPlainText(&printParent, QStringLiteral("Exercise print"),
                       QStringLiteral("first line\nsecond line")) || !printDialogCancelled) {
        std::cerr << "sigmos exercise: cancelling the print dialog did not return cleanly\n";
        return false;
    }
#endif

    // The hypothesis page: ask the actual controls for both distributions, all three tails, an
    // invalid field, and the bundled CSV path. These same slots are connected to the visible form.
    hypothesisPage_->runCalculation();
    ++pressed;
    auto* testKind = hypothesisPage_->findChild<QComboBox*>(QStringLiteral("kindCombo"));
    auto* leftTail = hypothesisPage_->findChild<QPushButton*>(QStringLiteral("btnLeft"));
    auto* rightTail = hypothesisPage_->findChild<QPushButton*>(QStringLiteral("btnRight"));
    auto* twoTail = hypothesisPage_->findChild<QPushButton*>(QStringLiteral("btnTwo"));
    auto* sampleSize = hypothesisPage_->findChild<QLineEdit*>(QStringLiteral("nEdit"));
    auto* sampleMean = hypothesisPage_->findChild<QLineEdit*>(QStringLiteral("meanEdit"));
    auto* sampleSpread = hypothesisPage_->findChild<QLineEdit*>(QStringLiteral("spreadEdit"));
    auto* nullMean = hypothesisPage_->findChild<QLineEdit*>(QStringLiteral("nullEdit"));
    auto* confidence = hypothesisPage_->findChild<QLineEdit*>(QStringLiteral("confidenceEdit"));
    auto* alpha = hypothesisPage_->findChild<QLineEdit*>(QStringLiteral("alphaEdit"));
    auto* hypothesisError = hypothesisPage_->findChild<QLabel*>(QStringLiteral("errorLabel"));
    if (testKind == nullptr || leftTail == nullptr || rightTail == nullptr || twoTail == nullptr ||
        sampleSize == nullptr || sampleMean == nullptr || sampleSpread == nullptr || nullMean == nullptr ||
        confidence == nullptr || alpha == nullptr || hypothesisError == nullptr) {
        std::cerr << "sigmos exercise: the hypothesis form lost a control the test needs\n";
        return false;
    }
    testKind->setCurrentIndex(1);  // Z-test; the combo's handler updates its caption and hint.
    hypothesisPage_->runCalculation();
    ++pressed;
    leftTail->click();
    hypothesisPage_->runCalculation();
    ++pressed;
    rightTail->click();
    hypothesisPage_->runCalculation();
    ++pressed;
    twoTail->click();
    testKind->setCurrentIndex(0);  // Student t, two-tailed.
    hypothesisPage_->runCalculation();
    ++pressed;

    sampleSize->setText(QStringLiteral("not a number"));
    hypothesisPage_->runCalculation();
    ++pressed;
    if (!hypothesisPage_->exportDocument().isEmpty()) {
        std::cerr << "sigmos exercise: an invalid hypothesis input still produced an export\n";
        return false;
    }
    sampleMean->setText(QStringLiteral("not a number"));
    sampleSpread->setText(QStringLiteral("not a number"));
    nullMean->setText(QStringLiteral("not a number"));
    confidence->setText(QStringLiteral("not a number"));
    alpha->setText(QStringLiteral("not a number"));
    hypothesisPage_->runCalculation();
    if (hypothesisError->isHidden() || !hypothesisError->text().contains(QStringLiteral("x\u0304")) ||
        !hypothesisError->text().contains(QStringLiteral("standard deviation")) ||
        !hypothesisError->text().contains(QStringLiteral("\u03bc0")) ||
        !hypothesisError->text().contains(QStringLiteral("confidence")) ||
        !hypothesisError->text().contains(QStringLiteral("\u03b1")) ||
        !hypothesisPage_->exportDocument().isEmpty()) {
        std::cerr << "sigmos exercise: multiple invalid hypothesis fields were not reported together\n";
        return false;
    }
    hypothesisPage_->resetInputs();
    ++pressed;
    sampleSize->setText(QStringLiteral("1"));
    hypothesisPage_->runCalculation();
    if (!hypothesisPage_->exportDocument().isEmpty()) {
        std::cerr << "sigmos exercise: a one-observation t-test was accepted\n";
        return false;
    }
    sampleSize->setText(QStringLiteral("36"));
    sampleSpread->setText(QStringLiteral("0"));
    hypothesisPage_->runCalculation();
    if (!hypothesisPage_->exportDocument().isEmpty()) {
        std::cerr << "sigmos exercise: a zero-spread hypothesis test was accepted\n";
        return false;
    }
    hypothesisPage_->resetInputs();
    ++pressed;
    hypothesisPage_->loadSampleDataset();
    ++pressed;
    hypothesisPage_->runCalculation();
    ++pressed;
    if (hypothesisPage_->exportDocument().isEmpty()) {
        std::cerr << "sigmos exercise: the bundled score CSV produced no hypothesis report\n";
        return false;
    }
    const auto* nullModelLabel =
        hypothesisPage_->findChild<QLabel*>(QStringLiteral("chartSubtitle"));
    const auto* interpretation =
        hypothesisPage_->findChild<QLabel*>(QStringLiteral("interpretationText"));
    const bool interpretationIsLocalized =
        interpretation != nullptr &&
        (interpretation->text().contains(QStringLiteral("supports the alternative")) ||
         interpretation->text().contains(QStringLiteral("تدعم النتيجة")) ||
         interpretation->text().contains(QStringLiteral("تدعم الفرضية")));
    if (nullModelLabel == nullptr || interpretation == nullptr || !interpretationIsLocalized ||
        !nullModelLabel->text().startsWith(QStringLiteral("H₀: μ = 78.00")) ||
        interpretation->text().contains(QStringLiteral("undefined")) ||
        interpretation->text().contains(QStringLiteral("acceptance region"))) {
        std::cerr << "sigmos exercise: the hypothesis chart or interpretation is malformed\n";
        return false;
    }
    hypothesisPage_->loadPenguinsDataset();
    auto* sampleColumn = hypothesisPage_->findChild<QComboBox*>(QStringLiteral("columnCombo"));
    auto* sampleCount = hypothesisPage_->findChild<QLabel*>(QStringLiteral("csvN"));
    auto* csvMeanValue = hypothesisPage_->findChild<QLabel*>(QStringLiteral("csvMean"));
    if (sampleColumn == nullptr || sampleCount == nullptr || csvMeanValue == nullptr ||
        !sampleColumn->currentText().startsWith(QStringLiteral("body_mass_g")) ||
        sampleCount->text() != QStringLiteral("342") ||
        csvMeanValue->text() != QStringLiteral("4201.7544")) {
        std::cerr << "sigmos exercise: Palmer Penguins did not select and summarize body mass\n";
        return false;
    }
    hypothesisPage_->runCalculation();
    if (hypothesisPage_->exportDocument().isEmpty()) {
        std::cerr << "sigmos exercise: the Palmer Penguins sample produced no hypothesis report\n";
        return false;
    }
    QTemporaryDir hypothesisFiles;
    if (!hypothesisFiles.isValid()) {
        std::cerr << "sigmos exercise: could not create CSV fixtures\n";
        return false;
    }
    HypothesisPage csvProbe;
    auto* csvError = csvProbe.findChild<QLabel*>(QStringLiteral("errorLabel"));
    auto* csvColumn = csvProbe.findChild<QComboBox*>(QStringLiteral("columnCombo"));
    auto* csvMean = csvProbe.findChild<QLabel*>(QStringLiteral("csvMean"));
    const QString missingCsv = hypothesisFiles.filePath(QStringLiteral("missing.csv"));
    if (csvError == nullptr || csvColumn == nullptr || csvMean == nullptr ||
        csvProbe.loadCsvFile(missingCsv) || csvError->isHidden()) {
        std::cerr << "sigmos exercise: a missing CSV file did not show the read error\n";
        return false;
    }
    const QString malformedCsv = hypothesisFiles.filePath(QStringLiteral("malformed.csv"));
    QFile malformedCsvFile(malformedCsv);
    if (!malformedCsvFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        std::cerr << "sigmos exercise: could not create a malformed CSV fixture\n";
        return false;
    }
    malformedCsvFile.write("name,city\nAli,Tanta\nMona,Cairo\n");
    malformedCsvFile.close();
    if (csvProbe.loadCsvFile(malformedCsv) || csvError->text().isEmpty()) {
        std::cerr << "sigmos exercise: a text-only CSV was accepted as score data\n";
        return false;
    }
    const QString numericCsv = hypothesisFiles.filePath(QStringLiteral("scores.csv"));
    QFile numericCsvFile(numericCsv);
    if (!numericCsvFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        std::cerr << "sigmos exercise: could not create a numeric CSV fixture\n";
        return false;
    }
    numericCsvFile.write("score,other\n10,100\n20,200\n30,300\n");
    numericCsvFile.close();
    if (!csvProbe.loadCsvFile(numericCsv) || csvColumn->count() != 2) {
        std::cerr << "sigmos exercise: a two-column numeric CSV was not loaded\n";
        return false;
    }
    csvColumn->setCurrentIndex(1);
    if (csvMean->text() != QStringLiteral("200.0000")) {
        std::cerr << "sigmos exercise: selecting another score column did not refresh the summary\n";
        return false;
    }
    csvProbe.focusCsvSource();
    csvProbe.runCalculation();
    if (csvProbe.exportDocument().isEmpty()) {
        std::cerr << "sigmos exercise: the alternate numeric score column did not run\n";
        return false;
    }
    hypothesisPage_->focusManualSource();
    ++pressed;
    hypothesisPage_->resetInputs();
    ++pressed;
    // The probability lab: all nine distributions, the empty/error chart, and the CLT simulation.
    // Rendering explicitly calls the chart's paintEvent even though this window is not shown.
    auto* distribution = probabilityPage_->findChild<QComboBox*>(QStringLiteral("distCombo"));
    auto* query = probabilityPage_->findChild<QLineEdit*>(QStringLiteral("queryEdit"));
    auto* probabilityChart = probabilityPage_->findChild<ProbabilityChart*>(QStringLiteral("chart"));
    if (distribution == nullptr || query == nullptr || probabilityChart == nullptr) {
        std::cerr << "sigmos exercise: the probability form lost a chart or an input control\n";
        return false;
    }
    probabilityPage_->resetInputs();
    // QWidget::render skips hidden children. The GUI test runs offscreen, so showing this page renders
    // it into the virtual display without opening a window on anyone's desktop.
    showPage(3);
    show();
    QCoreApplication::processEvents();
    probabilityChart->resize(660, 320);
    for (int index = 0; index < distribution->count(); ++index) {
        distribution->setCurrentIndex(index);
        probabilityPage_->calculate();
        QImage rendered(probabilityChart->size(), QImage::Format_ARGB32_Premultiplied);
        rendered.fill(Qt::transparent);
        probabilityChart->render(&rendered);
        if (rendered.isNull() || rendered.pixelColor(1, 1).alpha() == 0 ||
            probabilityChart->accessibleDescription().contains(
                QStringLiteral("No distribution drawn yet."))) {
            std::cerr << "sigmos exercise: distribution " << index
                      << " did not produce a chart (" << rendered.width() << 'x' << rendered.height()
                      << ", alpha " << rendered.pixelColor(1, 1).alpha() << ", "
                      << probabilityChart->accessibleDescription().toStdString() << ")\n";
            return false;
        }
        ++pressed;
    }
    query->setText(QStringLiteral("not a number"));
    probabilityPage_->calculate();
    QImage emptyChart(probabilityChart->size(), QImage::Format_ARGB32_Premultiplied);
    emptyChart.fill(Qt::transparent);
    probabilityChart->render(&emptyChart);
    if (emptyChart.isNull() || emptyChart.pixelColor(1, 1).alpha() == 0 ||
        !probabilityChart->accessibleDescription().contains(
            QStringLiteral("No distribution drawn yet."))) {
        std::cerr << "sigmos exercise: an invalid query did not clear the chart\n";
        return false;
    }
    distribution->setCurrentIndex(0);
    probabilityPage_->resetInputs();
    probabilityPage_->simulateClt();
    pressed += 2;
    // The analysis page: every model, chi-square family, estimation kind and interval side.
    for (int model = 0; model < 4; ++model) {
        analysisPage_->setModel(model);
        analysisPage_->run();
        ++pressed;
    }
    analysisPage_->setModel(1);
    auto* chiKind = analysisPage_->findChild<QComboBox*>(QStringLiteral("chiKindCombo"));
    auto* chiObserved = analysisPage_->findChild<QLineEdit*>(QStringLiteral("chiObservedEdit"));
    auto* chiExpected = analysisPage_->findChild<QLineEdit*>(QStringLiteral("chiExpectedEdit"));
    if (chiKind == nullptr || chiObserved == nullptr || chiExpected == nullptr) {
        std::cerr << "sigmos exercise: the chi-square family controls are missing\n";
        return false;
    }
    chiKind->setCurrentIndex(0);
    chiObserved->setText(QStringLiteral("4,6,17,16,8,9"));
    chiExpected->setText(QStringLiteral("10,10,10,10,10,10"));
    analysisPage_->run();
    if (analysisPage_->exportDocument().isEmpty()) {
        std::cerr << "sigmos exercise: goodness-of-fit counts produced no report\n";
        return false;
    }
    for (int kind : {1, 2}) {
        chiKind->setCurrentIndex(kind);
        chiObserved->setText(QStringLiteral("4,6,7;5,8,9"));
        analysisPage_->run();
        const QString expectedHeading = kind == 1 ? QStringLiteral("independence")
                                                    : QStringLiteral("One-way ANOVA");
        if (!analysisPage_->exportDocument().contains(expectedHeading)) {
            std::cerr << "sigmos exercise: chi-square family " << kind << " produced no expected report\n";
            return false;
        }
    }
    chiKind->setCurrentIndex(1);
    chiObserved->setText(QStringLiteral("4,not a number;5,6"));
    analysisPage_->run();
    if (!analysisPage_->exportDocument().isEmpty()) {
        std::cerr << "sigmos exercise: a nonnumeric contingency-table cell was accepted\n";
        return false;
    }
    chiObserved->setText(QStringLiteral("4,5"));
    analysisPage_->run();
    if (!analysisPage_->exportDocument().isEmpty()) {
        std::cerr << "sigmos exercise: a one-row contingency table was accepted\n";
        return false;
    }
    analysisPage_->setModel(2);
    auto* regressionX = analysisPage_->findChild<QLineEdit*>(QStringLiteral("xEdit"));
    auto* regressionY = analysisPage_->findChild<QLineEdit*>(QStringLiteral("yEdit"));
    if (regressionX == nullptr || regressionY == nullptr) {
        std::cerr << "sigmos exercise: regression controls are missing\n";
        return false;
    }
    regressionY->setText(QStringLiteral("1,not a number,3"));
    analysisPage_->run();
    if (!analysisPage_->exportDocument().isEmpty()) {
        std::cerr << "sigmos exercise: nonnumeric regression data was accepted\n";
        return false;
    }
    regressionY->setText(QStringLiteral("2.1,3.9"));
    analysisPage_->run();
    if (!analysisPage_->exportDocument().isEmpty()) {
        std::cerr << "sigmos exercise: regression lists with different lengths were accepted\n";
        return false;
    }
    regressionY->setText(QStringLiteral("2.1,3.9,6.2,8.1,9.8,12.3"));
    analysisPage_->run();
    if (analysisPage_->exportDocument().isEmpty()) {
        std::cerr << "sigmos exercise: restoring the regression vectors did not run\n";
        return false;
    }
    analysisPage_->setModel(3);
    auto* estimateKind = analysisPage_->findChild<QComboBox*>(QStringLiteral("estKindCombo"));
    auto* estimateSide = analysisPage_->findChild<QComboBox*>(QStringLiteral("estSideCombo"));
    auto* estimateConf = analysisPage_->findChild<QLineEdit*>(QStringLiteral("estConfEdit"));
    auto* estimateN = analysisPage_->findChild<QLineEdit*>(QStringLiteral("estNEdit"));
    auto* estimateMean = analysisPage_->findChild<QLineEdit*>(QStringLiteral("estMeanEdit"));
    auto* estimateMargin = analysisPage_->findChild<QLineEdit*>(QStringLiteral("estMarginEdit"));
    auto* estimateGuess = analysisPage_->findChild<QLineEdit*>(QStringLiteral("estGuessEdit"));
    auto* estimateSd = analysisPage_->findChild<QLineEdit*>(QStringLiteral("estSdEdit"));
    auto* estimateZ = analysisPage_->findChild<QCheckBox*>(QStringLiteral("estZBox"));
    if (estimateKind == nullptr || estimateSide == nullptr || estimateConf == nullptr ||
        estimateN == nullptr || estimateMean == nullptr || estimateMargin == nullptr ||
        estimateGuess == nullptr || estimateSd == nullptr || estimateZ == nullptr) {
        std::cerr << "sigmos exercise: estimation controls are missing\n";
        return false;
    }
    for (int kind = 0; kind < estimateKind->count(); ++kind) {
        estimateKind->setCurrentIndex(kind);
        if (kind == 1) {
            // The default worked example is for a mean; use valid trial/success counts for p.
            estimateN->setText(QStringLiteral("36"));
            estimateMean->setText(QStringLiteral("20"));
        }
        const int sides = kind < 2 ? estimateSide->count() : 1;
        for (int side = 0; side < sides; ++side) {
            estimateSide->setCurrentIndex(side);
            analysisPage_->run();
            if (analysisPage_->exportDocument().isEmpty()) {
                std::cerr << "sigmos exercise: estimation kind " << kind << " side " << side
                          << " did not produce a report\n";
                return false;
            }
            ++pressed;
        }
    }
    estimateKind->setCurrentIndex(0);
    estimateSide->setCurrentIndex(0);
    estimateZ->setChecked(true);
    analysisPage_->run();
    if (analysisPage_->exportDocument().isEmpty()) {
        std::cerr << "sigmos exercise: known-sigma mean interval failed\n";
        return false;
    }
    estimateZ->setChecked(false);
    estimateConf->setText(QStringLiteral("100"));
    analysisPage_->run();
    if (!analysisPage_->exportDocument().isEmpty()) {
        std::cerr << "sigmos exercise: invalid confidence still produced an estimate\n";
        return false;
    }
    estimateConf->setText(QStringLiteral("95"));
    estimateKind->setCurrentIndex(2);
    estimateMargin->setText(QStringLiteral("not a number"));
    analysisPage_->run();
    if (!analysisPage_->exportDocument().isEmpty()) {
        std::cerr << "sigmos exercise: invalid sizing margin still produced an estimate\n";
        return false;
    }
    estimateMargin->setText(QStringLiteral("4.9"));
    estimateKind->setCurrentIndex(3);
    estimateGuess->setText(QStringLiteral("not a number"));
    analysisPage_->run();
    if (!analysisPage_->exportDocument().isEmpty()) {
        std::cerr << "sigmos exercise: invalid planning guess still produced an estimate\n";
        return false;
    }
    estimateGuess->setText(QStringLiteral("0.3"));
    estimateKind->setCurrentIndex(2);
    estimateSd->setText(QStringLiteral("not a number"));
    analysisPage_->run();
    if (!analysisPage_->exportDocument().isEmpty()) {
        std::cerr << "sigmos exercise: invalid sizing spread still produced an estimate\n";
        return false;
    }
    analysisPage_->reset();
    if (!analysisPage_->exportDocument().isEmpty()) {
        std::cerr << "sigmos exercise: reset left a stale analysis report\n";
        return false;
    }
    analysisPage_->run();  // leave the shared export fixture in a valid state for the checks below
    if (analysisPage_->exportDocument().isEmpty()) {
        std::cerr << "sigmos exercise: reset did not restore a runnable analysis example\n";
        return false;
    }
    // The study hub and the session: refresh the lists a saved session fills.
    sessionPage_->refreshRuns();
    sessionPage_->refreshFileList();
    sessionPage_->refreshReport();
    pressed += 3;

    // The CSV and workbook buttons normally stop at a save dialog. Send them through the exact same
    // writers in a temporary directory, then check the file signatures without leaving artifacts.
    QTemporaryDir sessionExports;
    if (!sessionExports.isValid()) {
        std::cerr << "sigmos exercise: could not create a temporary folder for session exports\n";
        return false;
    }
    const std::string previousExport = session_.lastExport();
    const QString csvPath = sessionExports.filePath(QStringLiteral("runs.csv"));
    const QString workbookPath = sessionExports.filePath(QStringLiteral("session.xlsx"));
    const bool csvWritten = sessionPage_->exportRunsCsvTo(csvPath);
    const bool workbookWritten = csvWritten && sessionPage_->exportWorkbookTo(workbookPath);
    session_.setLastExport(previousExport);
    if (!csvWritten || !workbookWritten) {
        std::cerr << "sigmos exercise: the session CSV or workbook export failed\n";
        return false;
    }
    QFile csvFile(csvPath);
    QFile workbookFile(workbookPath);
    if (!csvFile.open(QIODevice::ReadOnly) || csvFile.readLine().isEmpty() ||
        !workbookFile.open(QIODevice::ReadOnly) || workbookFile.read(2) != QByteArray("PK")) {
        std::cerr << "sigmos exercise: the session exports were empty or had the wrong signature\n";
        return false;
    }
    const sigmos::Session savedSession = session_;

    // Probe the session page's null, empty-log and I/O-error branches without a modal dialog or
    // changing the live session used by the rest of this exercise.
    SessionPage isolatedSessionPage;
    int sessionNotices = 0;
    connect(&isolatedSessionPage, &SessionPage::noticeRequested, &isolatedSessionPage,
            [&sessionNotices](const QString&) { ++sessionNotices; });
    const QString blockedDirectory = sessionExports.filePath(QStringLiteral("not-a-directory"));
    QFile blocker(blockedDirectory);
    if (!blocker.open(QIODevice::WriteOnly) || blocker.write("file") != 4) {
        std::cerr << "sigmos exercise: could not create a blocked destination for session errors\n";
        return false;
    }
    blocker.close();
    isolatedSessionPage.refreshRuns();
    isolatedSessionPage.refreshReport();
    isolatedSessionPage.saveSessionFile();
    isolatedSessionPage.openSelectedSession();
    isolatedSessionPage.deleteSelectedSession();
    isolatedSessionPage.exportRunsCsv();
    isolatedSessionPage.exportWorkbook();
    isolatedSessionPage.exportCurrentSession();
    isolatedSessionPage.printReport();
    isolatedSessionPage.removeSelectedRun();
    isolatedSessionPage.clearRuns();
    if (!isolatedSessionPage.exportDocument().isEmpty() ||
        isolatedSessionPage.saveSessionTo(
            sessionExports.filePath(QStringLiteral("unattached.sigmos"))) ||
        isolatedSessionPage.openSessionFrom(
            sessionExports.filePath(QStringLiteral("unattached.sigmos"))) ||
        isolatedSessionPage.exportCurrentSessionTo(
            sessionExports.filePath(QStringLiteral("unattached.md"))) ||
        isolatedSessionPage.exportRunsCsvTo(csvPath) ||
        isolatedSessionPage.exportWorkbookTo(workbookPath)) {
        std::cerr << "sigmos exercise: an unattached session page accepted an operation\n";
        return false;
    }
    sigmos::Session emptySession;
    isolatedSessionPage.attachSession(&emptySession);
    isolatedSessionPage.exportRunsCsv();
    if (isolatedSessionPage.exportRunsCsvTo(csvPath)) {
        std::cerr << "sigmos exercise: an empty activity log was exported\n";
        return false;
    }
    sigmos::Session isolatedPopulatedSession = savedSession;
    isolatedSessionPage.attachSession(&isolatedPopulatedSession);
    isolatedSessionPage.removeSelectedRun();
    const QString badSavePath = blockedDirectory + QStringLiteral("/nested.sigmos");
    const QString badOutputPath = blockedDirectory + QStringLiteral("/report.md");
    const QString badWorkbookPath = blockedDirectory + QStringLiteral("/workbook.xlsx");
    const QString badCsvPath = blockedDirectory + QStringLiteral("/runs.csv");
    const QString malformedPath = sessionExports.filePath(QStringLiteral("malformed.sigmos"));
    QFile malformedFile(malformedPath);
    if (!malformedFile.open(QIODevice::WriteOnly) ||
        malformedFile.write("not a Sigmos session") < 0) {
        std::cerr << "sigmos exercise: could not create a malformed session fixture\n";
        return false;
    }
    malformedFile.close();
    if (isolatedSessionPage.saveSessionTo(badSavePath) ||
        isolatedSessionPage.openSessionFrom(sessionExports.filePath(QStringLiteral("missing.sigmos"))) ||
        isolatedSessionPage.openSessionFrom(malformedPath) ||
        isolatedSessionPage.exportCurrentSessionTo(badOutputPath) ||
        isolatedSessionPage.exportRunsCsvTo(badCsvPath) ||
        isolatedSessionPage.exportWorkbookTo(badWorkbookPath) || sessionNotices < 8) {
        std::cerr << "sigmos exercise: a session I/O failure was not rejected and reported\n";
        return false;
    }

    // The session delete action asks for confirmation. Isolate its list under a temporary XDG data
    // directory so the affirmative branch can remove its fixture without touching a user's files.
    {
        struct RestoreXdgDataHome {
            bool wasSet;
            QByteArray previous;
            ~RestoreXdgDataHome() {
                if (wasSet) {
                    qputenv("XDG_DATA_HOME", previous);
                } else {
                    qunsetenv("XDG_DATA_HOME");
                }
            }
        } restoreXdg{qEnvironmentVariableIsSet("XDG_DATA_HOME"), qgetenv("XDG_DATA_HOME")};
        const QString isolatedHome = sessionExports.filePath(QStringLiteral("isolated-xdg"));
        if (!qputenv("XDG_DATA_HOME", isolatedHome.toUtf8())) {
            std::cerr << "sigmos exercise: could not isolate session-delete storage\n";
            return false;
        }
        sigmos::Session deleteFixture;
        deleteFixture.setTitle("delete confirmation exercise");
        deleteFixture.addRun("Exercise", "delete this fixture", "ok", true, "fixture=1");
        SessionPage deletePage;
        deletePage.attachSession(&deleteFixture);
        const QString deletePath = QString::fromStdString(
            sigmos::data::sessionPath("delete-confirmation-exercise"));
        auto* deleteList = deletePage.findChild<QListWidget*>(QStringLiteral("sessionList"));
        const auto savedFileCount = [deleteList] {
            if (deleteList == nullptr) {
                return 0;
            }
            int count = 0;
            for (int row = 0; row < deleteList->count(); ++row) {
                if (!deleteList->item(row)->data(Qt::UserRole).toString().isEmpty()) {
                    ++count;
                }
            }
            return count;
        };
        if (deleteList == nullptr || !deletePage.saveSessionTo(deletePath) || savedFileCount() != 1) {
            std::cerr << "sigmos exercise: could not prepare an isolated session-delete fixture\n";
            return false;
        }
        deleteList->setCurrentRow(0);
        const auto answerDeletePrompt = [&deletePage](QMessageBox::StandardButton answer) {
            bool answered = false;
            QTimer::singleShot(0, &deletePage, [&deletePage, &answered, answer] {
                for (QMessageBox* box : deletePage.findChildren<QMessageBox*>()) {
                    if (box->windowTitle() != QStringLiteral("Delete session")) {
                        continue;
                    }
                    if (QAbstractButton* button = box->button(answer)) {
                        answered = true;
                        button->click();
                        return;
                    }
                }
            });
            deletePage.deleteSelectedSession();
            return answered;
        };
        if (!answerDeletePrompt(QMessageBox::No) || !QFileInfo::exists(deletePath) ||
            savedFileCount() != 1 || !answerDeletePrompt(QMessageBox::Yes) ||
            QFileInfo::exists(deletePath) || savedFileCount() != 0 || deleteList->count() != 1 ||
            deleteList->item(0)->flags() != Qt::NoItemFlags) {
            std::cerr << "sigmos exercise: cancelling or confirming session deletion failed\n";
            return false;
        }
    }

    const QString sessionPath = sessionExports.filePath(QStringLiteral("roundtrip.sigmos"));
    if (!sessionPage_->saveSessionTo(sessionPath)) {
        std::cerr << "sigmos exercise: the session file could not be saved\n";
        return false;
    }
    session_.setTitle("exercise mutation");
    session_.clearRuns();
    if (!sessionPage_->openSessionFrom(sessionPath) || session_.title() != savedSession.title() ||
        session_.runCount() != savedSession.runCount() || session_.notes() != savedSession.notes() ||
        session_.equations().size() != savedSession.equations().size()) {
        std::cerr << "sigmos exercise: the session file did not restore the saved work\n";
        return false;
    }
    session_ = savedSession;
    sessionPage_->refreshRuns();
    sessionPage_->refreshReport();
    const QString reportPath = sessionExports.filePath(QStringLiteral("session.md"));
    QFile markdownFile(reportPath);
    if (!sessionPage_->exportCurrentSessionTo(reportPath) ||
        !markdownFile.open(QIODevice::ReadOnly) ||
        !markdownFile.readLine().startsWith(QByteArray("#"))) {
        std::cerr << "sigmos exercise: the session Markdown report was not written\n";
        return false;
    }
    session_ = savedSession;
    auto* runsTable = sessionPage_->findChild<QTableWidget*>(QStringLiteral("runsTable"));
    if (runsTable == nullptr) {
        std::cerr << "sigmos exercise: the session page lost its activity table\n";
        return false;
    }
    runsTable->setCurrentCell(-1, -1);
    runsTable->clearSelection();
    sessionPage_->removeSelectedRun();  // no selection: report the state, do not change the session
    if (session_.runCount() != savedSession.runCount()) {
        std::cerr << "sigmos exercise: remove-without-selection changed the session\n";
        return false;
    }
    if (runsTable->rowCount() > 0) {
        runsTable->selectRow(0);
        sessionPage_->removeSelectedRun();
        if (session_.runCount() != savedSession.runCount() - 1) {
            std::cerr << "sigmos exercise: the selected activity row was not removed\n";
            return false;
        }
    }
    sessionPage_->clearRuns();
    sessionPage_->clearRuns();  // empty session: no-op
    if (session_.runCount() != 0) {
        std::cerr << "sigmos exercise: CLEAR ALL left saved runs behind\n";
        return false;
    }
    session_ = savedSession;
    sessionPage_->refreshRuns();
    sessionPage_->refreshReport();
    sessionFiles = 4;
    // The notes page: validate/add/send/remove an equation, then use the visible calculator keypad
    // for an answer, `ans`, and a division error. Restore the session content after this exercise.
    const std::string savedNotes = session_.notes();
    const std::vector<sigmos::EquationNote> savedEquations = session_.equations();
    auto* latexEdit = notesPage_->findChild<QLineEdit*>(QStringLiteral("latexEdit"));
    auto* addEquation = notesPage_->findChild<QPushButton*>(QStringLiteral("btnAddEquation"));
    auto* sendEquation = notesPage_->findChild<QPushButton*>(QStringLiteral("btnSendToNotes"));
    auto* removeEquation = notesPage_->findChild<QPushButton*>(QStringLiteral("btnRemoveEquation"));
    auto* equationList = notesPage_->findChild<QListWidget*>(QStringLiteral("equationList"));
    auto* notesEdit = notesPage_->findChild<QPlainTextEdit*>(QStringLiteral("notesEdit"));
    auto* calcInput = notesPage_->findChild<QLineEdit*>(QStringLiteral("calcInput"));
    auto* calcResult = notesPage_->findChild<QLabel*>(QStringLiteral("calcResult"));
    auto* keyTwo = notesPage_->findChild<QPushButton*>(QStringLiteral("btnKey2"));
    auto* keyThree = notesPage_->findChild<QPushButton*>(QStringLiteral("btnKey3"));
    auto* keyOne = notesPage_->findChild<QPushButton*>(QStringLiteral("btnKey1"));
    auto* keyPlus = notesPage_->findChild<QPushButton*>(QStringLiteral("btnKeyPlus"));
    auto* keyAns = notesPage_->findChild<QPushButton*>(QStringLiteral("btnKeyAns"));
    auto* keyEquals = notesPage_->findChild<QPushButton*>(QStringLiteral("btnKeyEquals"));
    auto* keyClear = notesPage_->findChild<QPushButton*>(QStringLiteral("btnKeyClear"));
    if (latexEdit == nullptr || addEquation == nullptr || sendEquation == nullptr ||
        removeEquation == nullptr || equationList == nullptr || notesEdit == nullptr ||
        calcInput == nullptr || calcResult == nullptr || keyTwo == nullptr || keyThree == nullptr ||
        keyOne == nullptr ||
        keyPlus == nullptr || keyAns == nullptr || keyEquals == nullptr || keyClear == nullptr) {
        std::cerr << "sigmos exercise: the notes page lost a control the exercise needs\n";
        return false;
    }
    const QString savedLatex = latexEdit->text();
    latexEdit->setText(QStringLiteral("\\frac{x}{n}"));
    addEquation->click();
    if (session_.equations().size() != savedEquations.size() + 1) {
        std::cerr << "sigmos exercise: a valid equation was not added to the session\n";
        return false;
    }
    sendEquation->click();
    if (!notesEdit->toPlainText().contains(QStringLiteral("\\frac{x}{n}"))) {
        std::cerr << "sigmos exercise: the equation did not reach the notes editor\n";
        return false;
    }
    equationList->setCurrentRow(equationList->count() - 1);
    removeEquation->click();
    latexEdit->setText(QStringLiteral("\\frac{x}{n"));  // an unmatched group must not be saved
    addEquation->click();
    if (session_.equations().size() != savedEquations.size()) {
        std::cerr << "sigmos exercise: invalid LaTeX changed the saved equations\n";
        return false;
    }
    session_.setNotes(savedNotes);
    session_.setEquations(savedEquations);
    notesPage_->refreshFromSession();
    latexEdit->setText(savedLatex);

    keyClear->click();
    keyTwo->click();
    keyPlus->click();
    keyThree->click();
    keyEquals->click();
    if (calcResult->text() != QStringLiteral("5")) {
        std::cerr << "sigmos exercise: the calculator keypad did not evaluate 2 + 3\n";
        return false;
    }
    keyClear->click();
    keyAns->click();
    keyPlus->click();
    keyOne->click();
    keyEquals->click();
    if (calcResult->text() != QStringLiteral("6")) {
        std::cerr << "sigmos exercise: the calculator keypad did not reuse ans\n";
        return false;
    }
    calcInput->setText(QStringLiteral("1/0"));
    keyEquals->click();
    if (calcResult->text() != QStringLiteral("ERROR")) {
        std::cerr << "sigmos exercise: division by zero did not reach the error readout\n";
        return false;
    }
    keyClear->click();

    // The LaTeX preview paints a small syntax tree; render structural atoms, the visual error state,
    // and the empty state on the visible Notes page. Error text also becomes what assistive tech reads.
    auto* latexPreview = notesPage_->findChild<LatexPreview*>(QStringLiteral("latexPreview"));
    if (latexPreview == nullptr) {
        std::cerr << "sigmos exercise: the notes page lost its LaTeX preview\n";
        return false;
    }
    showPage(4);
    QCoreApplication::processEvents();
    latexPreview->setLatex(QStringLiteral(
        "\\bar{x}_{i}^2 + \\frac{\\hat{\\mu}+\\vec{x}}{\\sqrt{n}} + \\text{SE} + \\mathrm{df}"));
    latexPreview->setPointSize(22.0);
    latexPreview->setAlignment(Qt::AlignLeft);
    QImage formulaImage(latexPreview->size(), QImage::Format_ARGB32_Premultiplied);
    formulaImage.fill(Qt::transparent);
    latexPreview->render(&formulaImage);
    if (formulaImage.isNull() || formulaImage.pixelColor(1, 1).alpha() == 0) {
        std::cerr << "sigmos exercise: the LaTeX preview did not paint its formula\n";
        return false;
    }
    latexPreview->setErrorText(QStringLiteral("Malformed fraction"));
    QImage errorImage(latexPreview->size(), QImage::Format_ARGB32_Premultiplied);
    errorImage.fill(Qt::transparent);
    latexPreview->render(&errorImage);
    if (latexPreview->accessibleDescription() != QStringLiteral("Malformed fraction") ||
        errorImage.isNull() || errorImage.pixelColor(1, 1).alpha() == 0) {
        std::cerr << "sigmos exercise: the LaTeX error was not visible and accessible\n";
        return false;
    }
    latexPreview->setErrorText(QString());
    latexPreview->setLatex(QString());
    QImage blankImage(latexPreview->size(), QImage::Format_ARGB32_Premultiplied);
    blankImage.fill(Qt::transparent);
    latexPreview->render(&blankImage);
    if (latexPreview->accessibleDescription() != QStringLiteral("No formula yet.") ||
        blankImage.isNull() || blankImage.pixelColor(1, 1).alpha() == 0) {
        std::cerr << "sigmos exercise: the empty LaTeX preview did not reset its accessible label\n";
        return false;
    }
    latexPreview->setLatex(savedLatex);
    latexPreview->setPointSize(18.0);
    latexPreview->setAlignment(Qt::AlignCenter);
    notesPage_->refreshFromSession();
    notesPage_->flushToSession();
    notesPage_->refreshFromSession();
    pressed += 10;

    // The four exports, built but not saved: the document half of each button, which used to be
    // reachable only through a file dialog and so was measured as untouched code.
    // The hub opens on its first chapter, so its export has a chapter to build.
    int documents = 0;
    const struct {
        const char* page;
        QString document;
    } built[] = {
        {"study hub", studyHubPage_->exportDocument()},
        {"hypothesis", hypothesisPage_->exportDocument()},
        {"analysis", analysisPage_->exportDocument()},
        {"probability", probabilityPage_->exportDocument()},
        {"session", sessionPage_->exportDocument()},
    };
    for (const auto& entry : built) {
        if (entry.document.isEmpty()) {
            std::cerr << "sigmos exercise: the " << entry.page << " export built nothing after its "
                      << "own calculate\n";
            return false;
        }
        if (!entry.document.startsWith(QLatin1Char('#')) &&
            !entry.document.startsWith(QStringLiteral("SIGMOS"))) {
            std::cerr << "sigmos exercise: the " << entry.page << " export does not open with a "
                      << "heading: " << entry.document.left(40).toStdString() << '\n';
            return false;
        }
        ++documents;
    }

    // Every run the pages just logged, replayed: the activity list's double click, without the
    // click. A run whose inputs cannot be restored fails here rather than in a student's session.
    int replayed = 0;
    for (const sigmos::RunRecord& run : session_.recent(20)) {
        if (run.payload.empty()) {
            continue;
        }
        if (!replayRun(QString::fromStdString(run.area), QString::fromStdString(run.payload))) {
            std::cerr << "sigmos exercise: could not reopen a logged run in " << run.area << " ("
                      << run.description << ")\n";
            return false;
        }
        ++replayed;
    }
    if (replayed == 0) {
        std::cerr << "sigmos exercise: the handlers logged no run, so nothing could be replayed\n";
        return false;
    }

    // Walk the hub's course list, search empty/non-empty states, invoke a chapter's SOLVE shortcut,
    // and test the three table levels plus validation paths through their real controls.
    auto* chapterSearch = studyHubPage_->findChild<QLineEdit*>(QStringLiteral("searchEdit"));
    auto* chapterList = studyHubPage_->findChild<QListWidget*>(QStringLiteral("chapterList"));
    auto* formulaTabs = studyHubPage_->findChild<QTabWidget*>(QStringLiteral("hubTabs"));
    auto* formulaCombo = studyHubPage_->findChild<QComboBox*>(QStringLiteral("formulaCombo"));
    auto* alphaCombo = studyHubPage_->findChild<QComboBox*>(QStringLiteral("tablesAlphaCombo"));
    auto* df2Edit = studyHubPage_->findChild<QLineEdit*>(QStringLiteral("tablesDf2Edit"));
    auto* tableRows = studyHubPage_->findChild<QLineEdit*>(QStringLiteral("tablesRowsEdit"));
    auto* tableText = studyHubPage_->findChild<QPlainTextEdit*>(QStringLiteral("tablesText"));
    auto* activityList = studyHubPage_->findChild<QListWidget*>(QStringLiteral("activityList"));
    if (chapterSearch == nullptr || chapterList == nullptr || formulaTabs == nullptr ||
        formulaCombo == nullptr || alphaCombo == nullptr || df2Edit == nullptr || tableRows == nullptr ||
        tableText == nullptr || activityList == nullptr) {
        std::cerr << "sigmos exercise: the Study Hub lost a control the exercise needs\n";
        return false;
    }
    chapterSearch->setText(QStringLiteral("no course chapter has this phrase"));
    if (chapterList->count() != 0 || !studyHubPage_->exportDocument().isEmpty()) {
        std::cerr << "sigmos exercise: a no-match chapter search left stale content visible\n";
        return false;
    }
    chapterSearch->clear();
    if (chapterList->count() == 0) {
        std::cerr << "sigmos exercise: clearing the chapter search did not restore the catalogue\n";
        return false;
    }
    for (int row = 0; row < chapterList->count(); ++row) {
        chapterList->setCurrentRow(row);
        if (studyHubPage_->exportDocument().isEmpty()) {
            std::cerr << "sigmos exercise: chapter " << row << " built no study sheet\n";
            return false;
        }
    }
    chapterList->setCurrentRow(0);
    auto* chapterSolve = studyHubPage_->findChild<QPushButton*>(QStringLiteral("btnChapterSolve"));
    if (chapterSolve == nullptr) {
        std::cerr << "sigmos exercise: the first chapter has no solver shortcut\n";
        return false;
    }
    chapterSolve->click();
    const int selectedFormula = formulaCombo->currentIndex();
    studyHubPage_->selectFormula("not-a-formula");
    if (formulaTabs->currentIndex() != 2 || selectedFormula < 0 ||
        formulaCombo->currentIndex() != selectedFormula) {
        std::cerr << "sigmos exercise: chapter SOLVE or unknown formula selection failed\n";
        return false;
    }
    studyHubPage_->selectFormula("standard-error");
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    auto* solverResult = studyHubPage_->findChild<QLabel*>(QStringLiteral("solverResult"));
    auto* solverInput = studyHubPage_->findChild<QLineEdit*>(QStringLiteral("fieldInput"));
    if (solverResult == nullptr || solverInput == nullptr) {
        std::cerr << "sigmos exercise: the standard-error formula built no solver inputs\n";
        return false;
    }
    solverInput->setText(QStringLiteral("not a number"));
    studyHubPage_->solve();
    if (solverResult->text() != QStringLiteral("INPUT ERROR") ||
        solverInput->property("fieldError").toString() != QStringLiteral("true")) {
        std::cerr << "sigmos exercise: a nonnumeric formula input was not highlighted\n";
        return false;
    }
    solverInput->clear();
    studyHubPage_->solve();
    if (solverResult->text() != QStringLiteral("INPUT ERROR")) {
        std::cerr << "sigmos exercise: a missing formula input was accepted\n";
        return false;
    }
    studyHubPage_->resetSolver();
    studyHubPage_->solve();
    if (solverResult->text() == QStringLiteral("INPUT ERROR") ||
        solverResult->text() == QStringLiteral("\u2014")) {
        std::cerr << "sigmos exercise: resetting the formula solver did not restore valid inputs\n";
        return false;
    }
    for (int level = 0; level < alphaCombo->count(); ++level) {
        alphaCombo->setCurrentIndex(level);
        if (!tableText->toPlainText().contains(
                QStringLiteral("alpha = %1").arg(alphaCombo->currentText()))) {
            std::cerr << "sigmos exercise: the sampling table ignored alpha level " << level << '\n';
            return false;
        }
    }
    df2Edit->setText(QStringLiteral("not a number"));
    studyHubPage_->refreshTables();
    if (!tableText->toPlainText().contains(QStringLiteral("F df2 must be a positive number"))) {
        std::cerr << "sigmos exercise: invalid F denominator df was not reported\n";
        return false;
    }
    df2Edit->setText(QStringLiteral("6"));
    tableRows->setText(QStringLiteral("0"));
    studyHubPage_->refreshTables();
    if (!tableText->toPlainText().contains(QStringLiteral("ROWS must be between 1 and 60"))) {
        std::cerr << "sigmos exercise: invalid sampling-table row count was not reported\n";
        return false;
    }
    tableRows->setText(QStringLiteral("15"));
    studyHubPage_->refreshTables();

    // The activity double-click and CLEAR ALL slots are wired to the same routes as the visible hub.
    studyHubPage_->refresh();
    const std::size_t beforeOpen = session_.runCount();
    if (activityList->count() == 0 || !activityList->item(0)->data(Qt::UserRole).isValid()) {
        std::cerr << "sigmos exercise: the Study Hub did not list the recorded activity\n";
        return false;
    }
    activityList->setCurrentRow(0);
    studyHubPage_->openSelectedActivity();
    if (session_.runCount() != beforeOpen) {
        std::cerr << "sigmos exercise: opening activity logged an extra run\n";
        return false;
    }
    const sigmos::Session savedHubSession = session_;
    studyHubPage_->clearActivity();
    if (session_.runCount() != 0) {
        std::cerr << "sigmos exercise: the Study Hub did not clear the activity list\n";
        return false;
    }
    studyHubPage_->clearActivity();  // the already-empty branch is also a no-op
    session_ = savedHubSession;
    refreshWorkspace();

    // Exercise the menu's RESET action on each page and EXPORT on the notes page, whose empty-export
    // notice is the only route that should not open a file dialog.
    auto* resetAction = findChild<QAction*>(QStringLiteral("actionResetInputs"));
    auto* exportAction = findChild<QAction*>(QStringLiteral("actionExportMarkdown"));
    auto* pages = findChild<QStackedWidget*>(QStringLiteral("pages"));
    auto* statusNotice = findChild<QLabel*>(QStringLiteral("statusRight"));
    if (resetAction == nullptr || exportAction == nullptr || pages == nullptr || statusNotice == nullptr) {
        std::cerr << "sigmos exercise: a page action or its status control is missing\n";
        return false;
    }
    for (int page = 0; page < pages->count(); ++page) {
        showPage(page);
        resetAction->trigger();
        if (pages->currentIndex() != page) {
            std::cerr << "sigmos exercise: RESET navigated away from page " << page << '\n';
            return false;
        }
    }
    showPage(4);
    exportAction->trigger();
    if (!statusNotice->text().contains(QStringLiteral("no export"))) {
        std::cerr << "sigmos exercise: the notes export action did not explain its empty report\n";
        return false;
    }
    showPage(0);
    auto* languageAction = findChild<QAction*>(QStringLiteral("actionLanguage"));
    if (languageAction == nullptr) {
        std::cerr << "sigmos exercise: the language action is missing\n";
        return false;
    }
    const sigmos::Language originalLanguage = language_;
    languageAction->trigger();
    const Qt::LayoutDirection toggledDirection =
        language_ == sigmos::Language::Arabic ? Qt::RightToLeft : Qt::LeftToRight;
    if (language_ == originalLanguage || layoutDirection() != toggledDirection ||
        languageAction->text() !=
            QString::fromStdString(sigmos::languageName(originalLanguage))) {
        std::cerr << "sigmos exercise: the language menu did not switch the interface direction\n";
        return false;
    }
    languageAction->trigger();
    const Qt::LayoutDirection restoredDirection =
        originalLanguage == sigmos::Language::Arabic ? Qt::RightToLeft : Qt::LeftToRight;
    if (language_ != originalLanguage || layoutDirection() != restoredDirection) {
        std::cerr << "sigmos exercise: the language menu did not restore the original language\n";
        return false;
    }
    auto* summaryCi = hypothesisPage_->findChild<QLabel*>(QStringLiteral("summaryCi"));
    if (summaryCi == nullptr || summaryCi->text().isEmpty()) {
        std::cerr << "sigmos exercise: the hypothesis confidence interval is missing\n";
        return false;
    }
    setLanguage(sigmos::Language::Arabic);
    hypothesisPage_->runCalculation();
    const bool summaryStaysLeftToRight =
        summaryCi->layoutDirection() == Qt::LeftToRight &&
        summaryCi->text().startsWith(QLatin1Char('[')) &&
        summaryCi->text().contains(QLatin1Char(',')) &&
        summaryCi->text().contains(QLatin1Char(']'));
    setLanguage(originalLanguage);
    if (!summaryStaysLeftToRight) {
        std::cerr << "sigmos exercise: the Arabic summary confidence interval lost its LTR order\n";
        return false;
    }

    // The about box and the design preview are built, not shown: a modal dialog would wait for a
    // person who is not there. Building them is where a missing reference or a broken form shows up.
    if (!checkAboutDialog()) {
        std::cerr << "sigmos exercise: the About dialog lost its title, plain-text mode or references\n";
        return false;
    }
    bool aboutDismissed = false;
    QTimer::singleShot(0, this, [this, &aboutDismissed] {
        for (QMessageBox* box : findChildren<QMessageBox*>()) {
            if (box->windowTitle() == QStringLiteral("About Sigmos") &&
                box->text() == aboutText()) {
                aboutDismissed = true;
                box->accept();
                return;
            }
        }
    });
    showAbout();
    if (!aboutDismissed) {
        std::cerr << "sigmos exercise: the About action did not show its configured dialog\n";
        return false;
    }
    bool formulaSheetDismissed = false;
    QTimer::singleShot(0, this, [this, &formulaSheetDismissed] {
        auto* view = findChild<QPlainTextEdit*>(QStringLiteral("formulaSheetText"));
        auto* dialog = view == nullptr ? nullptr : qobject_cast<QDialog*>(view->window());
        if (dialog != nullptr && dialog->windowTitle() == QStringLiteral("Formula sheet")) {
            formulaSheetDismissed = true;
            dialog->reject();
        }
    });
    showFormulaSheet();
    if (!formulaSheetDismissed) {
        std::cerr << "sigmos exercise: the formula-sheet action did not show its configured dialog\n";
        return false;
    }
    DesignPreview preview(sigmos::Language::Arabic, this);
    auto* designSelector = preview.findChild<QComboBox*>(QStringLiteral("designScreenSelector"));
    auto* designSize = preview.findChild<QLabel*>(QStringLiteral("designScreenSize"));
    auto* designCanvas = preview.findChild<QScrollArea*>(QStringLiteral("designScreenCanvas"));
    if (preview.windowTitle().isEmpty() || designSelector == nullptr || designSize == nullptr ||
        designCanvas == nullptr || designSelector->count() != 7) {
        std::cerr << "sigmos exercise: the design preview lost its title, selector or canvas\n";
        return false;
    }
    const char* designRoots[] = {"MainShell", "StyleGuide", "OneSampleTTest", "TwoSampleTTest",
                                 "OneSampleReady", "OneSampleEdited", "OneSampleInputError"};
    for (int index = 0; index < designSelector->count(); ++index) {
        designSelector->setCurrentIndex(index);
        QCoreApplication::processEvents();
        const int expectedHeight = index == 1 ? 1213 : 800;
        const QString expectedSize = QStringLiteral("1280 \u00b7 %1").arg(expectedHeight);
        if (designCanvas->widget() == nullptr ||
            designCanvas->widget()->objectName() != QLatin1String(designRoots[index]) ||
            designSize->text() != expectedSize) {
            std::cerr << "sigmos exercise: design selector " << index
                      << " did not build the expected screen and size\n";
            return false;
        }
    }
    const QString lastDesignSize = designSize->text();
    designSelector->setCurrentIndex(-1);  // invalid selector values leave the last screen intact
    if (designSize->text() != lastDesignSize || designCanvas->widget() == nullptr ||
        designCanvas->widget()->objectName() != QLatin1String("OneSampleInputError")) {
        std::cerr << "sigmos exercise: an invalid design selection damaged the preview\n";
        return false;
    }

    QTemporaryDir designImages;
    if (!designImages.isValid()) {
        std::cerr << "sigmos exercise: could not create design screenshot fixtures\n";
        return false;
    }
    const QString capturedDesigns = designImages.filePath(QStringLiteral("captured"));
    if (!DesignPreview::captureForms(capturedDesigns) ||
        !DesignPreview::compareForms(capturedDesigns) ||
        DesignPreview::captureForms(blockedDirectory) ||
        DesignPreview::compareForms(designImages.filePath(QStringLiteral("missing-baselines")))) {
        std::cerr << "sigmos exercise: design screenshot capture or missing-baseline handling failed\n";
        return false;
    }
    const QString badSizeDirectory = designImages.filePath(QStringLiteral("bad-size"));
    if (!QDir().mkpath(badSizeDirectory)) {
        std::cerr << "sigmos exercise: could not create a size-mismatch baseline folder\n";
        return false;
    }
    QImage tinyDesign(1, 1, QImage::Format_RGB32);
    tinyDesign.fill(Qt::red);
    const QString mainShellImage = QStringLiteral("design_MainShell.png");
    if (!tinyDesign.save(QDir(badSizeDirectory).filePath(mainShellImage)) ||
        DesignPreview::compareForms(badSizeDirectory)) {
        std::cerr << "sigmos exercise: an incorrect design screenshot size was accepted\n";
        return false;
    }
    const QString mainShellCapturedPath = QDir(capturedDesigns).filePath(mainShellImage);
    QImage alteredDesign(mainShellCapturedPath);
    if (alteredDesign.isNull()) {
        std::cerr << "sigmos exercise: the captured main-shell screenshot could not be reopened\n";
        return false;
    }
    alteredDesign.fill(Qt::red);
    if (!alteredDesign.save(mainShellCapturedPath) ||
        DesignPreview::compareForms(capturedDesigns)) {
        std::cerr << "sigmos exercise: a visibly changed design screenshot was accepted\n";
        return false;
    }
    bool designPreviewDismissed = false;
    QTimer::singleShot(0, this, [this, &designPreviewDismissed] {
        for (DesignPreview* dialog : findChildren<DesignPreview*>()) {
            if (dialog->isModal()) {
                designPreviewDismissed = true;
                dialog->reject();
                return;
            }
        }
    });
    showDesignPreview();
    if (!designPreviewDismissed) {
        std::cerr << "sigmos exercise: the design-preview action did not open its modal dialog\n";
        return false;
    }
    if (replayRun(QStringLiteral("Untracked area"), QString()) ||
        !statusNotice->text().contains(QStringLiteral("keeps no inputs to replay"))) {
        std::cerr << "sigmos exercise: a run from an unsupported area was not explained\n";
        return false;
    }
    if (replayRun(QStringLiteral("Hypothesis test"), QStringLiteral("kind=unknown")) ||
        pages->currentIndex() != 1 ||
        !statusNotice->text().contains(QStringLiteral("could not be restored"))) {
        std::cerr << "sigmos exercise: an unreplayable known run was not reported\n";
        return false;
    }
    showPage(0);
    QTemporaryDir brokenScreens;
    if (!brokenScreens.isValid() || captureScreens(blockedDirectory) ||
        compareScreens(brokenScreens.path())) {
        std::cerr << "sigmos exercise: screenshot failure paths accepted an unusable destination\n";
        return false;
    }
    QFile badShapeManifest(brokenScreens.filePath(QStringLiteral("pages.txt")));
    if (!badShapeManifest.open(QIODevice::WriteOnly | QIODevice::Text) ||
        badShapeManifest.write("00_en 0 deadbeef\n") < 0) {
        std::cerr << "sigmos exercise: could not create a bad screenshot shape manifest\n";
        return false;
    }
    badShapeManifest.close();
    if (compareScreens(brokenScreens.path())) {
        std::cerr << "sigmos exercise: a missing screenshot set with a false shape was accepted\n";
        return false;
    }
    if (database_ != nullptr && database_->isOpen()) {
        struct RestoreUiSettings {
            sigmos::data::Database* database;
            bool hadPage;
            std::string page;
            bool hadGeometry;
            std::string geometry;
            ~RestoreUiSettings() {
                database->setSetting("ui.lastPage", hadPage ? page : std::string());
                database->setSetting("ui.geometry", hadGeometry ? geometry : std::string());
            }
        } restore{database_.get(), false, {}, false, {}};
        restore.hadPage = database_->setting("ui.lastPage", restore.page);
        restore.hadGeometry = database_->setting("ui.geometry", restore.geometry);
        if (!database_->setSetting("ui.lastPage", "5")) {
            std::cerr << "sigmos exercise: could not seed the saved-page setting\n";
            return false;
        }
        restoreUiState();
        if (pages->currentIndex() != 5 || !database_->setSetting("ui.lastPage", "not a page")) {
            std::cerr << "sigmos exercise: a valid saved page was not restored\n";
            return false;
        }
        restoreUiState();
        if (pages->currentIndex() != 0 || !database_->setSetting("ui.lastPage", "2") ||
            !database_->setSetting("ui.geometry", saveGeometry().toBase64().toStdString())) {
            std::cerr << "sigmos exercise: an invalid saved page did not fall back to the hub\n";
            return false;
        }
        resize(1000, 700);
        restoreUiState();
        if (pages->currentIndex() != 2) {
            std::cerr << "sigmos exercise: the saved analysis page was not restored\n";
            return false;
        }
        saveUiState();
        std::string savedPage;
        std::string savedGeometry;
        if (!database_->setting("ui.lastPage", savedPage) || savedPage != "2" ||
            !database_->setting("ui.geometry", savedGeometry) || savedGeometry.empty()) {
            std::cerr << "sigmos exercise: saving window geometry failed\n";
            return false;
        }
        QCloseEvent closeRequest;
        closeEvent(&closeRequest);
        if (!closeRequest.isAccepted() || !database_->setSetting("ui.geometry", "not base64")) {
            std::cerr << "sigmos exercise: closing did not persist UI state or invalid geometry setup failed\n";
            return false;
        }
        restoreUiState();
        if (pages->currentIndex() != 2) {
            std::cerr << "sigmos exercise: invalid saved geometry changed the restored page\n";
            return false;
        }
    }

    std::cout << "sigmos exercise: " << pressed << " handlers ran with the values the forms start "
              << "with, " << sessionFiles << " session files exported without a dialog, " << documents
              << " page exports built, and " << replayed << " logged runs reopened\n";
    return true;
}

void MainWindow::refreshSidebar() {
    ui_->sidebarMeta->setText(
        localized(QStringLiteral("%1 run(s) \u00b7 %2 equation(s)"), language_)
            .arg(session_.runCount())
            .arg(session_.equations().size()));
    ui_->sessionTitle->setText(QString::fromStdString(session_.title()));
    ui_->sidebarBuild->setText(QStringLiteral("build %1 \u00b7 Qt %2")
                                   .arg(QString::fromLatin1(kBuildCommit),
                                        QString::fromLatin1(qVersion())));
    ui_->statusDataset->setText(
        localized(QStringLiteral("%1 run(s) saved"), language_).arg(session_.runCount()));
}

void MainWindow::refreshWorkspace() {
    refreshSidebar();
    studyHubPage_->refresh();
    persistSession();
}

bool MainWindow::replayRun(const QString& area, const QString& payload) {
    // The area decides the page, and the page decides whether the payload is complete enough to fill
    // its form. Both answers are reported: a run that cannot be reopened is a bug in the page that
    // recorded it, not a reason to stay silent.
    const std::string text = sstr(payload);
    bool replayed = false;
    // Prefix, not equality: a page records the area with its own detail after it -
    // "Two-sample t-test (pooled, 2-TAIL)" - and an exact match stopped every one of those replays.
    const auto is = [&area](const char* name) { return area.startsWith(QLatin1String(name)); };
    if (is("Formula solver")) {
        showPage(0);
        replayed = studyHubPage_->loadPayload(text);
    } else if (is("Hypothesis test")) {
        showPage(1);
        replayed = hypothesisPage_->loadPayload(text);
    } else if (is("Two-sample t-test") || is("Chi-square test") || is("One-way ANOVA") ||
               is("Linear regression") || is("Estimation") || is("Interval for a") ||
               is("Sample size for a")) {
        // The estimation model records the interval it produced, not the model's name: "Interval for a
        // mean ([79.15, 85.65])". Its areas are listed by what they start with, the same way every
        // other area is matched.
        showPage(2);
        replayed = analysisPage_->loadPayload(text);
    } else if (is("Probability Lab") || is("Sampling / CLT")) {
        showPage(3);
        replayed = probabilityPage_->loadPayload(text);
    } else if (is("Calculator")) {
        showPage(4);
        replayed = notesPage_->loadPayload(text);
    } else {
        showNotice(QStringLiteral("%1 keeps no inputs to replay.").arg(area));
        return false;
    }
    if (!replayed) {
        showNotice(QStringLiteral("This run's inputs could not be restored."));
    }
    return replayed;
}

void MainWindow::exportActivePage() {
    // Each page exports its own report. The Session page exports the whole session, the hub the
    // chapter on screen; the notes page has nothing to export, and says so instead of quietly
    // exporting whichever page the default branch used to jump to.
    switch (ui_->pages->currentIndex()) {
    case 0:
        studyHubPage_->exportChapter();
        break;
    case 1:
        hypothesisPage_->exportMarkdown();
        break;
    case 2:
        analysisPage_->exportMarkdown();
        break;
    case 3:
        probabilityPage_->exportMarkdown();
        break;
    case 4:
        showNotice(QStringLiteral("The notes have no export; the report and the log are on Session."));
        break;
    case 5:
        sessionPage_->exportCurrentSession();
        break;
    default:
        break;
    }
}

void MainWindow::resetActivePage() {
    switch (ui_->pages->currentIndex()) {
    case 0:
        studyHubPage_->resetSolver();
        break;
    case 1:
        hypothesisPage_->resetInputs();
        break;
    case 2:
        analysisPage_->reset();
        break;
    case 3:
        probabilityPage_->resetInputs();
        break;
    case 4:
        notesPage_->clearCalculator();
        break;
    case 5:
        showNotice(QStringLiteral("The session page keeps no inputs to reset."));
        break;
    default:
        break;
    }
}

} // namespace sigmos::ui
