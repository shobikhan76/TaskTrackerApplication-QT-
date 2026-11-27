
#include "databasemanager.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDir>
#include <QFileInfo>
#include <QCoreApplication>

// =====================================
// CONSTRUCTOR
// =====================================

DatabaseManager::DatabaseManager(const QString &databasePath)
{
    connectionName = "TaskTrackerConnection";

    if (databasePath.isEmpty())
    {
        QString appPath =
            QCoreApplication::applicationDirPath();

        this->databasePath =
            appPath + "/database/tasks.db";
    }
    else
    {
        this->databasePath = databasePath;
    }
}

// =====================================
// DESTRUCTOR
// =====================================

DatabaseManager::~DatabaseManager()
{
    closeDatabase();
}

// =====================================
// OPEN DATABASE
// =====================================

bool DatabaseManager::openDatabase()
{
    if (db.isOpen())
        return true;

    // Create database directory
    QDir().mkpath(
        QFileInfo(databasePath).absolutePath()
        );

    // Create or retrieve connection
    if (QSqlDatabase::contains(connectionName))
    {
        db = QSqlDatabase::database(connectionName);
    }
    else
    {
        db = QSqlDatabase::addDatabase(
            "QSQLITE",
            connectionName
            );

        db.setDatabaseName(databasePath);
    }

    // Open connection
    if (!db.open())
    {
        lastError = db.lastError().text();
        return false;
    }

    return createTable();
}

// =====================================
// CLOSE DATABASE
// =====================================

void DatabaseManager::closeDatabase()
{
    if (!db.isValid())
        return;

    QString name = db.connectionName();

    db.close();

    // Release this connection handle before removing it
    db = QSqlDatabase();

    QSqlDatabase::removeDatabase(name);
}

// =====================================
// CHECK CONNECTION
// =====================================

bool DatabaseManager::isOpen() const
{
    return db.isValid() && db.isOpen();
}

// =====================================
// CREATE TASKS TABLE
// =====================================

bool DatabaseManager::createTable()
{
    QSqlQuery query(db);

    QString sql = R"(
        CREATE TABLE IF NOT EXISTS tasks (

            id INTEGER PRIMARY KEY AUTOINCREMENT,

            title TEXT NOT NULL,

            description TEXT,

            due_date TEXT,

            priority TEXT,

            status TEXT
        )
    )";

    if (!query.exec(sql))
    {
        lastError = query.lastError().text();
        return false;
    }

    return true;
}

// =====================================
// ADD TASK
// =====================================

bool DatabaseManager::addTask(Task &task)
{
    if (!isOpen())
        return false;

    QSqlQuery query(db);

    query.prepare(R"(
        INSERT INTO tasks
        (title, description, due_date, priority, status)
        VALUES (?, ?, ?, ?, ?)
    )");

    query.addBindValue(task.getTitle());
    query.addBindValue(task.getDescription());

    query.addBindValue(
        task.getDueDate().toString(Qt::ISODate)
        );

    query.addBindValue(task.getPriority());
    query.addBindValue(task.getStatus());

    if (!query.exec())
    {
        lastError = query.lastError().text();
        return false;
    }

    task.setId(query.lastInsertId().toInt());

    return true;
}

// =====================================
// GET ALL TASKS
// =====================================

QList<Task> DatabaseManager::getAllTasks()
{
    QList<Task> tasks;

    if (!isOpen())
        return tasks;

    QSqlQuery query(db);

    if (!query.exec(
            "SELECT id, title, description, due_date, "
            "priority, status FROM tasks ORDER BY id DESC"))
    {
        lastError = query.lastError().text();
        return tasks;
    }

    while (query.next())
    {
        Task task(

            query.value("id").toInt(),

            query.value("title").toString(),

            query.value("description").toString(),

            QDate::fromString(
                query.value("due_date").toString(),
                Qt::ISODate
                ),

            query.value("priority").toString(),

            query.value("status").toString()
            );

        tasks.append(task);
    }

    return tasks;
}

// =====================================
// UPDATE TASK
// =====================================

bool DatabaseManager::updateTask(const Task &task)
{
    if (!isOpen())
        return false;

    QSqlQuery query(db);

    query.prepare(R"(
        UPDATE tasks

        SET title = ?,
            description = ?,
            due_date = ?,
            priority = ?,
            status = ?

        WHERE id = ?
    )");

    query.addBindValue(task.getTitle());
    query.addBindValue(task.getDescription());

    query.addBindValue(
        task.getDueDate().toString(Qt::ISODate)
        );

    query.addBindValue(task.getPriority());
    query.addBindValue(task.getStatus());
    query.addBindValue(task.getId());

    if (!query.exec())
    {
        lastError = query.lastError().text();
        return false;
    }

    if (query.numRowsAffected() == 0)
    {
        lastError = "Task not found.";
        return false;
    }

    return true;
}

// =====================================
// DELETE TASK
// =====================================

bool DatabaseManager::deleteTask(int id)
{
    if (!isOpen())
        return false;

    QSqlQuery query(db);

    query.prepare(
        "DELETE FROM tasks WHERE id = ?"
        );

    query.addBindValue(id);

    if (!query.exec())
    {
        lastError = query.lastError().text();
        return false;
    }

    if (query.numRowsAffected() == 0)
    {
        lastError = "Task not found.";
        return false;
    }

    return true;
}

// =====================================
// GET ERROR
// =====================================

QString DatabaseManager::getLastError() const
{
    return lastError;
}
