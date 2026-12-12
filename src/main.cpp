#include "MainWindow.h"
#include "Theme.h"
#include "version.h"

#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName(QString::fromLatin1(math105::kAppName));
    QApplication::setApplicationVersion(QString::fromLatin1(math105::kVersion));
    QApplication::setOrganizationName(QStringLiteral("MATH 105"));
    QApplication::setOrganizationDomain(QStringLiteral("math105.local"));

    math105::ui::applyTheme(app);

    math105::ui::MainWindow window;
    window.show();
    return QApplication::exec();
}
