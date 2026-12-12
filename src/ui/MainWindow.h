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
    QWidget* buildHeader();
    QWidget* buildFooter();
    void setBadge(const QString& text, const QString& state);

    WorkbenchPage* workbench_ = nullptr;
    QLabel* statusBadge_ = nullptr;
    QLabel* datasetChip_ = nullptr;
    QLabel* statusLeft_ = nullptr;
    QLabel* statusDataset_ = nullptr;
    QLabel* statusRight_ = nullptr;
    QString engineCaption_;
};

} // namespace math105::ui
