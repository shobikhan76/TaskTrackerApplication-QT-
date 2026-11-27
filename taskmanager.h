
#ifndef TASKMANAGER_H
#define TASKMANAGER_H

#include <QList>
#include <QString>

#include "task.h"

class DatabaseManager;

class TaskManager
{
public:

    explicit TaskManager(DatabaseManager *database);

    // Task operations
    bool addTask(Task task);

    QList<Task> getAllTasks() const;

    bool updateTask(const Task &task);

    bool deleteTask(int id);

    // Search
    QList<Task> searchTasks(
        const QString &keyword
        ) const;

    // Statistics
    int getTotalTasks() const;
    int getPendingTasks() const;
    int getCompletedTasks() const;

    // Refresh from database
    void refreshTasks();

private:

    DatabaseManager *databaseManager;

    QList<Task> tasks;
};

#endif
