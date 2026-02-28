#ifndef TASK_H
#define TASK_H

#include <QString>
#include <QDateTime>
#include <QVector>
#include <QWidget>

// Базовый абстрактный класс для всех задач
class Task {
public:
    virtual ~Task() = default;

    // Чисто виртуальные методы
    virtual QString getDescription() const = 0;
    virtual QString getType() const = 0;
    virtual int getPriority() const = 0;
    virtual QString serialize() const = 0;
    virtual QWidget* createEditor(QWidget* parent = nullptr) = 0;

    // Общие методы
    void setTitle(const QString& t) { title = t; }
    QString getTitle() const { return title; }

protected:
    QString title;
};

// 1. Простая задача
class SimpleTask : public Task {
public:
    SimpleTask(const QString& t = "", const QString& d = "", int p = 1);

    QString getDescription() const override;
    QString getType() const override;
    int getPriority() const override;
    QString serialize() const override;
    QWidget* createEditor(QWidget* parent = nullptr) override;

    void setDescription(const QString& d) { description = d; }
    void setPriority(int p) { priority = p; }

private:
    QString description;
    int priority;
};

// 2. Задача с дедлайном
class DeadlineTask : public Task {
public:
    DeadlineTask(const QString& t = "", const QString& d = "",
                 int p = 1, const QDateTime& dl = QDateTime::currentDateTime());

    QString getDescription() const override;
    QString getType() const override;
    int getPriority() const override;
    QString serialize() const override;
    QWidget* createEditor(QWidget* parent = nullptr) override;

    void setDescription(const QString& d) { description = d; }
    void setPriority(int p) { priority = p; }
    void setDeadline(const QDateTime& dt) { deadline = dt; }
    QDateTime getDeadline() const { return deadline; }

private:
    QString description;
    int priority;
    QDateTime deadline;
};

// 3. Повторяющаяся задача
class RecurringTask : public Task {
public:
    RecurringTask(const QString& t = "", const QString& d = "",
                  int p = 1, int interval = 7);

    QString getDescription() const override;
    QString getType() const override;
    int getPriority() const override;
    QString serialize() const override;
    QWidget* createEditor(QWidget* parent = nullptr) override;

    void setDescription(const QString& d) { description = d; }
    void setPriority(int p) { priority = p; }
    void setInterval(int days) { intervalDays = days; }

private:
    QString description;
    int priority;
    int intervalDays;
    QDateTime lastCompleted;
};

// 4. Задача с подзадачами
class SubtaskTask : public Task {
public:
    struct Subtask {
        QString name;
        bool done;
    };

    SubtaskTask(const QString& t = "");

    QString getDescription() const override;
    QString getType() const override;
    int getPriority() const override;
    QString serialize() const override;
    QWidget* createEditor(QWidget* parent = nullptr) override;

    void addSubtask(const QString& name);
    void removeSubtask(int index);
    int getSubtaskCount() const { return subtasks.size(); }

private:
    QVector<Subtask> subtasks;
};

#endif // TASK_H
