#include "mainwindow.h"
#include "factory.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QListWidget>
#include <QPushButton>
#include <QComboBox>
#include <QLabel>
#include <QTextEdit>
#include <QFileDialog>
#include <QMessageBox>
#include <QTextStream>
#include <QDialog>
#include <QDialogButtonBox>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    QWidget* central = new QWidget(this);
    setCentralWidget(central);

    // Создаем элементы
    taskTypeCombo = new QComboBox();
    taskTypeCombo->addItems(TaskFactory::getAvailableTypes());

    addBtn = new QPushButton("➕ Добавить");
    editBtn = new QPushButton("✏️ Редактировать");
    deleteBtn = new QPushButton("🗑️ Удалить");
    saveBtn = new QPushButton("💾 Сохранить");
    loadBtn = new QPushButton("📂 Загрузить");

    taskList = new QListWidget();
    detailsArea = new QTextEdit();
    detailsArea->setReadOnly(true);
    detailsArea->setMaximumHeight(150);

    // Раскладка
    QHBoxLayout* topLayout = new QHBoxLayout();
    topLayout->addWidget(new QLabel("Тип:"));
    topLayout->addWidget(taskTypeCombo);
    topLayout->addWidget(addBtn);
    topLayout->addStretch();

    QHBoxLayout* btnLayout = new QHBoxLayout();
    btnLayout->addWidget(editBtn);
    btnLayout->addWidget(deleteBtn);
    btnLayout->addStretch();
    btnLayout->addWidget(saveBtn);
    btnLayout->addWidget(loadBtn);

    QVBoxLayout* mainLayout = new QVBoxLayout(central);
    mainLayout->addLayout(topLayout);
    mainLayout->addWidget(new QLabel("Список задач:"));
    mainLayout->addWidget(taskList);
    mainLayout->addLayout(btnLayout);
    mainLayout->addWidget(new QLabel("Детали:"));
    mainLayout->addWidget(detailsArea);

    // Подключения
    connect(addBtn, &QPushButton::clicked, this, &MainWindow::onAddTask);
    connect(editBtn, &QPushButton::clicked, this, &MainWindow::onEditTask);
    connect(deleteBtn, &QPushButton::clicked, this, &MainWindow::onDeleteTask);
    connect(saveBtn, &QPushButton::clicked, this, &MainWindow::onSaveTasks);
    connect(loadBtn, &QPushButton::clicked, this, &MainWindow::onLoadTasks);
    connect(taskList, &QListWidget::itemClicked, this, &MainWindow::onTaskSelected);

    setWindowTitle("Менеджер задач");
    resize(650, 500);
}

MainWindow::~MainWindow() = default;

void MainWindow::onAddTask() {
    QString type = taskTypeCombo->currentText();
    auto task = TaskFactory::createTask(type);

    if (task) {
        QDialog dlg(this);
        dlg.setWindowTitle("Новая задача - " + type);
        dlg.setModal(true);

        QVBoxLayout* layout = new QVBoxLayout(&dlg);
        layout->addWidget(task->createEditor());

        QDialogButtonBox* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
        layout->addWidget(buttons);

        connect(buttons, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
        connect(buttons, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

        if (dlg.exec() == QDialog::Accepted) {
            tasks.push_back(std::move(task));
            refreshTaskList();
        }
    }
}

void MainWindow::onEditTask() {
    int row = taskList->currentRow();
    if (row < 0 || row >= static_cast<int>(tasks.size())) {
        QMessageBox::warning(this, "Ошибка", "Выберите задачу для редактирования");
        return;
    }

    QDialog dlg(this);
    dlg.setWindowTitle("Редактирование задачи");
    dlg.setModal(true);

    QVBoxLayout* layout = new QVBoxLayout(&dlg);
    layout->addWidget(tasks[row]->createEditor());

    QDialogButtonBox* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    layout->addWidget(buttons);

    connect(buttons, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

    if (dlg.exec() == QDialog::Accepted) {
        refreshTaskList();
        showTaskDetails(row);
    }
}

void MainWindow::onDeleteTask() {
    int row = taskList->currentRow();
    if (row < 0 || row >= static_cast<int>(tasks.size())) return;

    if (QMessageBox::question(this, "Подтверждение", "Удалить задачу?") == QMessageBox::Yes) {
        tasks.erase(tasks.begin() + row);
        refreshTaskList();
        detailsArea->clear();
    }
}

void MainWindow::onSaveTasks() {
    QString fileName = QFileDialog::getSaveFileName(this, "Сохранить задачи",
                                                    QDir::homePath() + "/tasks.txt", "Text files (*.txt)");

    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Ошибка", "Не удалось сохранить файл");
        return;
    }

    QTextStream out(&file);
    for (const auto& task : tasks) {
        out << task->serialize() << "\n";
    }
    file.close();
}

void MainWindow::onLoadTasks() {
    QString fileName = QFileDialog::getOpenFileName(this, "Загрузить задачи",
                                                    QDir::homePath(), "Text files (*.txt)");

    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Ошибка", "Не удалось загрузить файл");
        return;
    }

    tasks.clear();
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine();
        if (!line.isEmpty()) {
            auto task = TaskFactory::deserialize(line);
            if (task) tasks.push_back(std::move(task));
        }
    }
    file.close();

    refreshTaskList();
}

void MainWindow::onTaskSelected() {
    int row = taskList->currentRow();
    if (row >= 0 && row < static_cast<int>(tasks.size())) {
        showTaskDetails(row);
    }
}

void MainWindow::refreshTaskList() {
    taskList->clear();

    for (size_t i = 0; i < tasks.size(); ++i) {
        Task* task = tasks[i].get();

        QString text = QString("%1. [%2] %3 - %4")
                           .arg(i + 1)
                           .arg(task->getPriority())
                           .arg(task->getTitle())
                           .arg(task->getDescription().left(30));

        QListWidgetItem* item = new QListWidgetItem(text);

        // Цвета по приоритету
        if (task->getPriority() >= 4) {
            item->setBackground(QColor("#FFB6C1")); // розовый
        } else if (task->getPriority() >= 2) {
            item->setBackground(QColor("#FFFACD")); // жёлтый
        }

        taskList->addItem(item);
    }
}

void MainWindow::showTaskDetails(int index) {
    if (index < 0 || index >= static_cast<int>(tasks.size())) return;

    Task* task = tasks[index].get();

    QString details;
    details += "=== ДЕТАЛИ ЗАДАЧИ ===\n";
    details += "Название: " + task->getTitle() + "\n";
    details += "Тип: " + task->getType() + "\n";
    details += "Приоритет: " + QString::number(task->getPriority()) + "\n";
    details += "Описание:\n" + task->getDescription() + "\n";

    detailsArea->setText(details);
}
