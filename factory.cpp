#include "factory.h"

std::unique_ptr<Task> TaskFactory::createTask(const QString& type) {
    if (type == "Simple") {
        return std::make_unique<SimpleTask>("Новая задача", "", 3);
    }
    if (type == "Deadline") {
        return std::make_unique<DeadlineTask>("Новая задача", "", 3,
                                              QDateTime::currentDateTime().addDays(7));
    }
    if (type == "Recurring") {
        return std::make_unique<RecurringTask>("Новая задача", "", 3, 7);
    }
    if (type == "Subtask") {
        auto task = std::make_unique<SubtaskTask>("Новый проект");
        task->addSubtask("Подзадача 1");
        task->addSubtask("Подзадача 2");
        return task;
    }
    return nullptr;
}

std::unique_ptr<Task> TaskFactory::deserialize(const QString& data) {
    QStringList parts = data.split('|');
    if (parts.isEmpty()) return nullptr;

    QString type = parts[0];

    if (type == "Simple" && parts.size() >= 4) {
        return std::make_unique<SimpleTask>(parts[1], parts[2], parts[3].toInt());
    }
    if (type == "Deadline" && parts.size() >= 5) {
        return std::make_unique<DeadlineTask>(
            parts[1], parts[2], parts[3].toInt(),
            QDateTime::fromString(parts[4], Qt::ISODate));
    }
    if (type == "Recurring" && parts.size() >= 5) {
        return std::make_unique<RecurringTask>(
            parts[1], parts[2], parts[3].toInt(), parts[4].toInt());
    }
    if (type == "Subtask" && parts.size() >= 2) {
        return std::make_unique<SubtaskTask>(parts[1]);
    }
    return nullptr;
}

QStringList TaskFactory::getAvailableTypes() {
    return {"Simple", "Deadline", "Recurring", "Subtask"};
}
