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
#include <QCloseEvent>
#include <QButtonGroup>
#include <QIcon>
#include <QColor>
#include <QPainter>
#include <QMessageBox>
#include <QPushButton>
#include <QCoreApplication>
#include <QCryptographicHash>
#include <QFile>
#include <QFileDialog>
#include <QPlainTextEdit>
#include <QVBoxLayout>
#include <QDialogButtonBox>
#include <QDialog>
#include <QHash>
#include <QDir>
#include <QImage>
#include <QPixmap>
#include <QKeySequence>
#include <QShortcut>
#include <QStringList>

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
                               ui_->btnNavProbability, ui_->btnNavNotes, ui_->btnNavSession}) {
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

    connect(studyHubPage_, &StudyHubPage::navigateRequested, this, [this](int index) { showPage(index); });
    connect(studyHubPage_, &StudyHubPage::statusChanged, this, &MainWindow::showStatus);
    // A logged run that carries its inputs reopens the page that produced it and runs again.
    connect(studyHubPage_, &StudyHubPage::runRecallRequested, this,
            [this](const QString& area, const QString& payload) {
                const std::string text = sstr(payload);
                bool replayed = false;
                if (area == QStringLiteral("Formula solver")) {
                    showPage(0);
                    replayed = studyHubPage_->loadPayload(text);
                } else if (area == QStringLiteral("Hypothesis test")) {
                    showPage(1);
                    replayed = hypothesisPage_->loadPayload(text);
                } else if (area == QStringLiteral("Two-sample t-test") ||
                           area == QStringLiteral("Chi-square test") ||
                           area == QStringLiteral("Linear regression") ||
                           area == QStringLiteral("Estimation")) {
                    showPage(2);
                    replayed = analysisPage_->loadPayload(text);
                } else if (area == QStringLiteral("Probability Lab") ||
                           area == QStringLiteral("Sampling / CLT")) {
                    showPage(3);
                    replayed = probabilityPage_->loadPayload(text);
                } else if (area == QStringLiteral("Calculator")) {
                    showPage(4);
                    replayed = notesPage_->loadPayload(text);
                } else {
                    showNotice(QStringLiteral("%1 keeps no inputs to replay.").arg(area));
                    return;
                }
                if (!replayed) {
                    showNotice(QStringLiteral("This run's inputs could not be restored."));
                }
            });
    connect(hypothesisPage_, &HypothesisPage::statusChanged, this, &MainWindow::showStatus);
    connect(hypothesisPage_, &HypothesisPage::datasetChanged, this, [this](const QString& label) {
        ui_->statusDataset->setText(label);
    });
    connect(hypothesisPage_, &HypothesisPage::noticeRequested, this, &MainWindow::showNotice);
    connect(analysisPage_, &AnalysisPage::statusChanged, this, &MainWindow::showStatus);
    connect(analysisPage_, &AnalysisPage::noticeRequested, this, &MainWindow::showNotice);
    connect(analysisPage_, &AnalysisPage::runRecorded, this, &MainWindow::refreshWorkspace);
    connect(probabilityPage_, &ProbabilityLabPage::statusChanged, this, &MainWindow::showStatus);
    connect(probabilityPage_, &ProbabilityLabPage::noticeRequested, this, &MainWindow::showNotice);
    connect(notesPage_, &NotesPage::statusChanged, this, &MainWindow::showStatus);
    connect(notesPage_, &NotesPage::noticeRequested, this, &MainWindow::showNotice);
    connect(sessionPage_, &SessionPage::statusChanged, this, &MainWindow::showStatus);
    connect(sessionPage_, &SessionPage::noticeRequested, this, &MainWindow::showNotice);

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
    ui_->statusLeft->setText(text);
    ui_->statusLeft->setProperty("state", state);
    repolish(ui_->statusLeft);
}

void MainWindow::showNotice(const QString& text) {
    ui_->statusRight->setText(text);
    QTimer::singleShot(6000, this, [this] {
        ui_->statusRight->setText(QStringLiteral("%1 %2")
                                      .arg(QString::fromLatin1(kAppName),
                                           QString::fromLatin1(kVersion)));
    });
}

void MainWindow::showDesignPreview() {
    DesignPreview dialog(language_, this);
    dialog.exec();
}

void MainWindow::showAbout() {
    // Plain text only: the GUI carries no HTML, so the dialog is a fixed-font statement and the
    // two course references are part of it.
    const QString text =
        QStringLiteral("%1 %2 \u2014 MATH 105 probability & statistics workbench\n\n"
                       "Study hub with the course by chapter and a formula solver, one-sample "
                       "Z / t tests, two-sample, chi-square and regression, normal \u00b7 binomial "
                       "\u00b7 Poisson probabilities, sampling and CLT simulation, LaTeX notes, "
                       "scientific calculator, session files and Markdown / CSV / print export.\n\n"
                       "References\n"
                       "Walpole, Myers, Myers & Ye, Probability & Statistics for Engineers & "
                       "Scientists, 9th ed., Pearson/Prentice Hall, 2012.\n"
                       "Montgomery & Runger, Applied Statistics and Probability for Engineers, "
                       "6th ed., Wiley, 2013 (ISBN-13 978-1118539712).\n\n"
                       "Build %3 (%4) \u00b7 Qt %5\n"
                       "Core engine tested with ctest, no GUI required.")
            .arg(QString::fromLatin1(kAppName), QString::fromLatin1(kVersion),
                 QString::fromLatin1(kBuildCommit), QString::fromLatin1(kBuildDate),
                 QString::fromLatin1(qVersion()));

    QMessageBox box(this);
    box.setWindowTitle(QStringLiteral("About Sigmos"));
    box.setIcon(QMessageBox::Information);
    box.setTextFormat(Qt::PlainText);
    box.setText(text);
    box.setStandardButtons(QMessageBox::Ok);
    box.exec();
}

void MainWindow::showFormulaSheet() {
    // The document is the catalogue, generated rather than transcribed: a formula the solver cannot
    // evaluate cannot appear here, which is the whole point of building the sheet in the engine.
    const QString markdown =
        QString::fromStdString(sigmos::formulaSheetMarkdown(sigmos::formulaSheet()));

    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Formula sheet"));
    auto* layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(0, 0, 0, 0);
    auto* view = new QPlainTextEdit(&dialog);
    view->setPlainText(markdown);
    view->setReadOnly(true);
    view->setLineWrapMode(QPlainTextEdit::NoWrap);
    // The document is Markdown written left to right - formulas, symbols, chapter order. An Arabic
    // interface flips the whole layout, so the pane states the direction instead of inheriting it.
    view->setLayoutDirection(Qt::LeftToRight);
    layout->addWidget(view);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Close, &dialog);
    QPushButton* save = buttons->addButton(QStringLiteral("SHEET .MD"), QDialogButtonBox::ActionRole);
    connect(save, &QPushButton::clicked, &dialog, [this, markdown] {
        const QString path = QFileDialog::getSaveFileName(this, QStringLiteral("Formula sheet"),
                                                          QStringLiteral("sigmos-formulas.md"),
                                                          QStringLiteral("Markdown (*.md)"));
        if (path.isEmpty()) {
            return;
        }
        QFile file(path);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QMessageBox::warning(this, QStringLiteral("Formula sheet"),
                                 QStringLiteral("Cannot write %1").arg(path));
            return;
        }
        file.write(markdown.toUtf8());
        file.close();
    });
    layout->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    applyLanguage(dialog, language_);
    dialog.resize(kScreenWidth / 2, kScreenHeight * 2 / 3);
    dialog.exec();
}

bool MainWindow::checkFormulaSheet() {
    const QString markdown = QString::fromStdString(sigmos::formulaSheetMarkdown(sigmos::formulaSheet()));
    if (markdown.isEmpty() || !markdown.startsWith(QStringLiteral("# Formula sheet"))) {
        std::cerr << "sigmos formula sheet: the document is empty or untitled\n";
        return false;
    }

    int checked = 0;
    for (const sigmos::Language language : {sigmos::Language::English, sigmos::Language::Arabic}) {
        QDialog dialog(this);
        dialog.setWindowTitle(QStringLiteral("Formula sheet"));
        auto* layout = new QVBoxLayout(&dialog);
        auto* view = new QPlainTextEdit(&dialog);
        view->setPlainText(markdown);
        view->setReadOnly(true);
        view->setLayoutDirection(Qt::LeftToRight);
        layout->addWidget(view);
        auto* buttons = new QDialogButtonBox(QDialogButtonBox::Close, &dialog);
        buttons->addButton(QStringLiteral("SHEET .MD"), QDialogButtonBox::ActionRole);
        layout->addWidget(buttons);

        applyLanguage(dialog, language);
        if (view->toPlainText() != markdown) {
            std::cerr << "sigmos formula sheet: the pane did not keep the document\n";
            return false;
        }
        ++checked;
    }

    std::cout << "sigmos formula sheet: " << markdown.size() << " characters, " << checked
              << " languages, pane readable\n";
    return true;
}

void MainWindow::refreshSidebar() {
    ui_->sidebarMeta->setText(QStringLiteral("%1 run(s) \u00b7 %2 equation(s)")
                                  .arg(session_.runCount())
                                  .arg(session_.equations().size()));
    ui_->sessionTitle->setText(QString::fromStdString(session_.title()));
    ui_->sidebarBuild->setText(QStringLiteral("build %1 \u00b7 Qt %2")
                                   .arg(QString::fromLatin1(kBuildCommit),
                                        QString::fromLatin1(qVersion())));
    ui_->statusDataset->setText(QStringLiteral("%1 run(s) saved").arg(session_.runCount()));
}

void MainWindow::refreshWorkspace() {
    refreshSidebar();
    studyHubPage_->refresh();
    persistSession();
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
