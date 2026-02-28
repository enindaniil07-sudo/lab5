#ifndef FACTORY_H
#define FACTORY_H

#include "task.h"
#include <memory>
#include <QStringList>

class TaskFactory {
public:
    static std::unique_ptr<Task> createTask(const QString& type);
    static std::unique_ptr<Task> deserialize(const QString& data);
    static QStringList getAvailableTypes();
};

#endif // FACTORY_H
