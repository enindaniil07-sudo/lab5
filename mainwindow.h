#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <memory>
#include <vector>
#include "task.h"

QT_BEGIN_NAMESPACE
class QListWidget;
class QPushButton;
class QComboBox;
class QLabel;
class QTextEdit;
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onAddTask();
    void onEditTask();
    void onDeleteTask();
    void onSaveTasks();
    void onLoadTasks();
    void onTaskSelected();

private:
    void refreshTaskList();
    void showTaskDetails(int index);

    std::vector<std::unique_ptr<Task>> tasks;

    QListWidget* taskList;
    QComboBox* taskTypeCombo;
    QPushButton* addBtn;
    QPushButton* editBtn;
    QPushButton* deleteBtn;
    QPushButton* saveBtn;
    QPushButton* loadBtn;
    QTextEdit* detailsArea;
};

#endif // MAINWINDOW_H
