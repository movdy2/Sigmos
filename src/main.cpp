#include "MainWindow.h"
#include "Theme.h"
#include "version.h"

#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName(QString::fromLatin1(sigmos::kAppName));
    QApplication::setApplicationVersion(QString::fromLatin1(sigmos::kVersion));
    QApplication::setOrganizationName(QStringLiteral("Sigmos"));
    QApplication::setOrganizationDomain(QStringLiteral("sigmos.local"));

    sigmos::ui::applyTheme(app);

    sigmos::ui::MainWindow window;
    window.show();
    return QApplication::exec();
}
