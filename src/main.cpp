#include "MainWindow.h"
#include "design/DesignPreview.h"
#include "Theme.h"
#include "version.h"

#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QIcon>
#include <QString>

#include <cstring>
#include <iostream>

int main(int argc, char* argv[]) {
    // `--smoke` builds the whole window without a display, so ctest can catch a broken form;
    // `--screenshots <dir>` writes one PNG per page and `--check-screenshots <dir>` compares the
    // painted pages with the baselines committed under tests/screenshots/baseline.
    bool smoke = false;
    bool checkDesignForms = false;
    bool checkFormulaSheet = false;
    bool exercise = false;
    QString checkDesignScreenshots;
    QString screenshots;
    QString checkScreenshots;
    for (int index = 1; index < argc; ++index) {
        const char* argument = argv[index];
        if (std::strcmp(argument, "--smoke") == 0) {
            smoke = true;
        } else if (std::strcmp(argument, "--check-design-forms") == 0) {
            checkDesignForms = true;
        } else if (std::strcmp(argument, "--check-formula-sheet") == 0) {
            checkFormulaSheet = true;
        } else if (std::strcmp(argument, "--exercise") == 0) {
            exercise = true;
        } else if (std::strcmp(argument, "--check-design-screenshots") == 0 && index + 1 < argc) {
            checkDesignScreenshots = QString::fromLocal8Bit(argv[++index]);
        } else if (std::strcmp(argument, "--screenshots") == 0 && index + 1 < argc) {
            screenshots = QString::fromLocal8Bit(argv[++index]);
        } else if (std::strcmp(argument, "--check-screenshots") == 0 && index + 1 < argc) {
            checkScreenshots = QString::fromLocal8Bit(argv[++index]);
        }
    }
    const bool headless = smoke || checkDesignForms || checkFormulaSheet || exercise || !screenshots.isEmpty()
                          || !checkScreenshots.isEmpty() || !checkDesignScreenshots.isEmpty();
    if (headless) {
        // Every headless mode renders the same window twice and compares it: the report preview
        // prints the time, so the clock is pinned instead of being read.
        qputenv("SIGMOS_TIMESTAMP", "2026-06-13 12:00");
    }
    if (headless) {
        qputenv("QT_QPA_PLATFORM", "offscreen");
    }
    if (!screenshots.isEmpty() || !checkScreenshots.isEmpty()) {
        // A screen that shows the stored session is a screen that changes when the store does — the
        // last job's smoke test had already written a session file, and the comparison against the
        // baselines failed on that page alone. Each side renders from its own empty store.
        const QString store = QDir::tempPath() + QStringLiteral("/sigmos-screens-%1")
                                  .arg(QCoreApplication::applicationPid());
        QDir().mkpath(store);
        qputenv("XDG_DATA_HOME", store.toUtf8());
        qputenv("XDG_CONFIG_HOME", store.toUtf8());
        // The report prints the commit it was built from, and the render and the comparison are two
        // different commits: pin it as well, or page 5 could never match.
        qputenv("SIGMOS_BUILD_COMMIT", "screenshots");
    }

    QApplication app(argc, argv);
    QApplication::setApplicationName(QString::fromLatin1(sigmos::kAppName));
    QApplication::setApplicationVersion(QString::fromLatin1(sigmos::kVersion));
    QApplication::setOrganizationName(QStringLiteral("Sigmos"));
    QApplication::setOrganizationDomain(QStringLiteral("sigmos.local"));

    QApplication::setWindowIcon(QIcon(QStringLiteral(":/icons/sigmos.svg")));

    sigmos::ui::applyTheme(app);

    if (exercise) {
        // The pages opened, then pressed: the values the forms start with, no window, no question.
        sigmos::ui::MainWindow pressedWindow;
        return pressedWindow.exercisePages() ? 0 : 1;
    }

    if (checkFormulaSheet) {
        // The sheet and its reading pane, built without a window: the document comes from the engine
        // and the pane has to keep it in both languages.
        sigmos::ui::MainWindow sheetWindow;
        return sheetWindow.checkFormulaSheet() ? 0 : 1;
    }

    if (checkDesignForms) {
        // The forms converted from the Figma exports: build each one, check it against the size the
        // design states, and leave without a window.
        return sigmos::ui::DesignPreview::checkAllForms();
    }

    sigmos::ui::MainWindow window;
    window.show();

    if (smoke) {
        if (!window.smokeVisitPages()) {
            return 1;
        }
        std::cout << "sigmos smoke: every page built, both languages applied, canvases described\n";
        return 0;
    }
    if (!screenshots.isEmpty()) {
        // The pages of the workbench and the screens converted from the design, so one artifact shows
        // both what the application is and what it was drawn from.
        const bool pages = window.captureScreens(screenshots);
        const bool forms = sigmos::ui::DesignPreview::captureForms(screenshots);
        return pages && forms ? 0 : 1;
    }
    if (!checkScreenshots.isEmpty()) {
        return window.compareScreens(checkScreenshots) ? 0 : 1;
    }
    if (!checkDesignScreenshots.isEmpty()) {
        // The seven converted screens against their own baselines, with the pages' tolerance.
        return sigmos::ui::DesignPreview::compareForms(checkDesignScreenshots) ? 0 : 1;
    }
    return QApplication::exec();
}
