#pragma once
#include <QMainWindow>

class QLabel;

namespace math105::ui {

class WorkbenchPage;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private:
    QWidget* buildTitleBar();
    QWidget* buildMenuRow();
    QWidget* buildSidebar();
    QWidget* buildFooter();
    void showStatusNotice(const QString& text);
    void showAbout();

    WorkbenchPage* workbench_ = nullptr;
    QLabel* statusLeft_ = nullptr;
    QLabel* statusDataset_ = nullptr;
    QLabel* statusRight_ = nullptr;
    QString engineCaption_;
};

} // namespace math105::ui
