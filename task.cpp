#include "task.h"
#include <QLineEdit>
#include <QTextEdit>
#include <QSpinBox>
#include <QDateTimeEdit>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QCheckBox>
#include <QGroupBox>
#include <QObject>

// ==================== SimpleTask ====================
SimpleTask::SimpleTask(const QString& t, const QString& d, int p)
    : description(d), priority(p)
{
    title = t;
}

QString SimpleTask::getDescription() const { return description; }
QString SimpleTask::getType() const { return "Simple"; }
int SimpleTask::getPriority() const { return priority; }

QString SimpleTask::serialize() const {
    return QString("Simple|%1|%2|%3").arg(title, description).arg(priority);
}

QWidget* SimpleTask::createEditor(QWidget* parent) {
    QWidget* w = new QWidget(parent);
    QVBoxLayout* layout = new QVBoxLayout(w);

    layout->addWidget(new QLabel("Название задачи:"));
    QLineEdit* titleEdit = new QLineEdit(title);
    layout->addWidget(titleEdit);

    layout->addWidget(new QLabel("Описание:"));
    QTextEdit* descEdit = new QTextEdit(description);
    layout->addWidget(descEdit);

    layout->addWidget(new QLabel("Приоритет (1-5):"));
    QSpinBox* priorityBox = new QSpinBox();
    priorityBox->setRange(1, 5);
    priorityBox->setValue(priority);
    layout->addWidget(priorityBox);

    QObject::connect(titleEdit, &QLineEdit::textChanged, [this](const QString& t) { title = t; });
    QObject::connect(descEdit, &QTextEdit::textChanged, [this, descEdit]() { description = descEdit->toPlainText(); });
    QObject::connect(priorityBox, QOverload<int>::of(&QSpinBox::valueChanged), [this](int p) { priority = p; });

    return w;
}

// ==================== DeadlineTask ====================
DeadlineTask::DeadlineTask(const QString& t, const QString& d, int p, const QDateTime& dl)
    : description(d), priority(p), deadline(dl)
{
    title = t;
}

QString DeadlineTask::getDescription() const { return description; }
QString DeadlineTask::getType() const { return "Deadline"; }
int DeadlineTask::getPriority() const { return priority; }

QString DeadlineTask::serialize() const {
    return QString("Deadline|%1|%2|%3|%4")
    .arg(title, description).arg(priority)
        .arg(deadline.toString(Qt::ISODate));
}

QWidget* DeadlineTask::createEditor(QWidget* parent) {
    QWidget* w = new QWidget(parent);
    QVBoxLayout* layout = new QVBoxLayout(w);

    layout->addWidget(new QLabel("Название задачи:"));
    QLineEdit* titleEdit = new QLineEdit(title);
    layout->addWidget(titleEdit);

    layout->addWidget(new QLabel("Описание:"));
    QTextEdit* descEdit = new QTextEdit(description);
    layout->addWidget(descEdit);

    layout->addWidget(new QLabel("Приоритет (1-5):"));
    QSpinBox* priorityBox = new QSpinBox();
    priorityBox->setRange(1, 5);
    priorityBox->setValue(priority);
    layout->addWidget(priorityBox);

    layout->addWidget(new QLabel("Дедлайн:"));
    QDateTimeEdit* dateEdit = new QDateTimeEdit(deadline);
    dateEdit->setCalendarPopup(true);
    dateEdit->setDisplayFormat("dd.MM.yyyy hh:mm");
    layout->addWidget(dateEdit);

    QObject::connect(titleEdit, &QLineEdit::textChanged, [this](const QString& t) { title = t; });
    QObject::connect(descEdit, &QTextEdit::textChanged, [this, descEdit]() { description = descEdit->toPlainText(); });
    QObject::connect(priorityBox, QOverload<int>::of(&QSpinBox::valueChanged), [this](int p) { priority = p; });
    QObject::connect(dateEdit, &QDateTimeEdit::dateTimeChanged, [this](const QDateTime& dt) { deadline = dt; });

    return w;
}

// ==================== RecurringTask ====================
RecurringTask::RecurringTask(const QString& t, const QString& d, int p, int interval)
    : description(d), priority(p), intervalDays(interval)
{
    title = t;
    lastCompleted = QDateTime::currentDateTime();
}

QString RecurringTask::getDescription() const {
    return QString("%1 (каждые %2 дн.)").arg(description).arg(intervalDays);
}

QString RecurringTask::getType() const { return "Recurring"; }
int RecurringTask::getPriority() const { return priority; }

QString RecurringTask::serialize() const {
    return QString("Recurring|%1|%2|%3|%4")
    .arg(title, description).arg(priority).arg(intervalDays);
}

QWidget* RecurringTask::createEditor(QWidget* parent) {
    QWidget* w = new QWidget(parent);
    QVBoxLayout* layout = new QVBoxLayout(w);

    layout->addWidget(new QLabel("Название задачи:"));
    QLineEdit* titleEdit = new QLineEdit(title);
    layout->addWidget(titleEdit);

    layout->addWidget(new QLabel("Описание:"));
    QTextEdit* descEdit = new QTextEdit(description);
    layout->addWidget(descEdit);

    layout->addWidget(new QLabel("Приоритет (1-5):"));
    QSpinBox* priorityBox = new QSpinBox();
    priorityBox->setRange(1, 5);
    priorityBox->setValue(priority);
    layout->addWidget(priorityBox);

    layout->addWidget(new QLabel("Интервал (дней):"));
    QSpinBox* intervalBox = new QSpinBox();
    intervalBox->setRange(1, 365);
    intervalBox->setValue(intervalDays);
    intervalBox->setSuffix(" дней");
    layout->addWidget(intervalBox);

    QObject::connect(titleEdit, &QLineEdit::textChanged, [this](const QString& t) { title = t; });
    QObject::connect(descEdit, &QTextEdit::textChanged, [this, descEdit]() { description = descEdit->toPlainText(); });
    QObject::connect(priorityBox, QOverload<int>::of(&QSpinBox::valueChanged), [this](int p) { priority = p; });
    QObject::connect(intervalBox, QOverload<int>::of(&QSpinBox::valueChanged), [this](int i) { intervalDays = i; });

    return w;
}

// ==================== SubtaskTask ====================
SubtaskTask::SubtaskTask(const QString& t) { title = t; }

QString SubtaskTask::getDescription() const {
    QString result;
    for (int i = 0; i < subtasks.size(); ++i) {
        result += (subtasks[i].done ? "✓ " : "☐ ") + subtasks[i].name + "\n";
    }
    return result.isEmpty() ? "Нет подзадач" : result;
}

QString SubtaskTask::getType() const { return "Subtask"; }
int SubtaskTask::getPriority() const { return 3; }

QString SubtaskTask::serialize() const {
    QString result = QString("Subtask|%1|").arg(title);
    for (const auto& sub : subtasks) {
        result += QString("%1:%2;").arg(sub.name).arg(sub.done ? "1" : "0");
    }
    return result;
}

QWidget* SubtaskTask::createEditor(QWidget* parent) {
    QWidget* w = new QWidget(parent);
    QVBoxLayout* layout = new QVBoxLayout(w);

    layout->addWidget(new QLabel("Название задачи:"));
    QLineEdit* titleEdit = new QLineEdit(title);
    layout->addWidget(titleEdit);

    QGroupBox* groupBox = new QGroupBox("Подзадачи:");
    QVBoxLayout* groupLayout = new QVBoxLayout(groupBox);

    for (int i = 0; i < subtasks.size(); ++i) {
        QHBoxLayout* hLayout = new QHBoxLayout();

        QCheckBox* checkBox = new QCheckBox();
        checkBox->setChecked(subtasks[i].done);

        QLineEdit* nameEdit = new QLineEdit(subtasks[i].name);
        nameEdit->setPlaceholderText("Название подзадачи");

        QPushButton* removeBtn = new QPushButton("✖");
        removeBtn->setMaximumWidth(30);

        hLayout->addWidget(checkBox);
        hLayout->addWidget(nameEdit);
        hLayout->addWidget(removeBtn);
        groupLayout->addLayout(hLayout);

        int index = i;

        QObject::connect(checkBox, &QCheckBox::toggled, [this, index](bool checked) {
            if (index < subtasks.size()) subtasks[index].done = checked;
        });

        QObject::connect(nameEdit, &QLineEdit::textChanged, [this, index](const QString& text) {
            if (index < subtasks.size()) subtasks[index].name = text;
        });

        QObject::connect(removeBtn, &QPushButton::clicked, [this, index, w]() {
            if (index < subtasks.size()) {
                subtasks.remove(index);
                w->deleteLater();
                createEditor()->show();
            }
        });
    }

    QPushButton* addBtn = new QPushButton("+ Добавить подзадачу");
    groupLayout->addWidget(addBtn);

    layout->addWidget(groupBox);

    QObject::connect(titleEdit, &QLineEdit::textChanged, [this](const QString& t) { title = t; });
    QObject::connect(addBtn, &QPushButton::clicked, [this, w]() {
        subtasks.append({"Новая подзадача", false});
        w->deleteLater();
        createEditor()->show();
    });

    return w;
}

void SubtaskTask::addSubtask(const QString& name) {
    subtasks.append({name, false});
}

void SubtaskTask::removeSubtask(int index) {
    if (index >= 0 && index < subtasks.size())
        subtasks.remove(index);
}
