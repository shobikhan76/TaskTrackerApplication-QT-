
#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QString>
#include <QList>
#include <QSqlDatabase>

#include "task.h"

class DatabaseManager
{
public:

    explicit DatabaseManager(
        const QString &databasePath = QString()
        );

    ~DatabaseManager();

    // Database connection
    bool openDatabase();
    void closeDatabase();
    bool isOpen() const;

    // Create table
    bool createTable();

    // CRUD operations
    bool addTask(Task &task);
    QList<Task> getAllTasks();

    bool updateTask(const Task &task);
    bool deleteTask(int id);

    // Error information
    QString getLastError() const;

private:

    QSqlDatabase db;

    QString databasePath;
    QString lastError;

    QString connectionName;
};

#endif
