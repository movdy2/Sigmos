#include "MainWindow.h"
#include "Theme.h"
#include "version.h"

#include <QApplication>
#include <QIcon>

#include <cstring>
#include <iostream>

int main(int argc, char* argv[]) {
    // `--smoke` builds the whole window without a display, so ctest can catch a broken form.
    bool smoke = false;
    for (int index = 1; index < argc; ++index) {
        if (std::strcmp(argv[index], "--smoke") == 0) {
            smoke = true;
        }
    }
    if (smoke) {
        qputenv("QT_QPA_PLATFORM", "offscreen");
    }

    QApplication app(argc, argv);
    QApplication::setApplicationName(QString::fromLatin1(sigmos::kAppName));
    QApplication::setApplicationVersion(QString::fromLatin1(sigmos::kVersion));
    QApplication::setOrganizationName(QStringLiteral("Sigmos"));
    QApplication::setOrganizationDomain(QStringLiteral("sigmos.local"));

    QApplication::setWindowIcon(QIcon(QStringLiteral(":/icons/sigmos.svg")));

    sigmos::ui::applyTheme(app);

    sigmos::ui::MainWindow window;
    window.show();

    if (smoke) {
        if (!window.smokeVisitPages()) {
            return 1;
        }
        std::cout << "sigmos smoke: every page built, both languages applied, canvases described\n";
        return 0;
    }
    return QApplication::exec();
}
