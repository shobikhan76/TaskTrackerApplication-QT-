
#include "taskmanager.h"
#include "databasemanager.h"

// =====================================
// CONSTRUCTOR
// =====================================

TaskManager::TaskManager(DatabaseManager *database)
    : databaseManager(database)
{
    refreshTasks();
}

// =====================================
// REFRESH TASKS
// =====================================

void TaskManager::refreshTasks()
{
    if (databaseManager && databaseManager->isOpen())
    {
        tasks = databaseManager->getAllTasks();
    }
}

// =====================================
// ADD TASK
// =====================================

bool TaskManager::addTask(Task task)
{
    if (!databaseManager || !databaseManager->isOpen())
        return false;

    if (task.getTitle().trimmed().isEmpty())
        return false;

    if (!databaseManager->addTask(task))
        return false;

    tasks.append(task);

    return true;
}

// =====================================
// GET ALL TASKS
// =====================================

QList<Task> TaskManager::getAllTasks() const
{
    return tasks;
}

// =====================================
// UPDATE TASK
// =====================================

bool TaskManager::updateTask(const Task &task)
{
    if (!databaseManager || !databaseManager->isOpen())
        return false;

    if (!databaseManager->updateTask(task))
        return false;

    for (int i = 0; i < tasks.size(); i++)
    {
        if (tasks[i].getId() == task.getId())
        {
            tasks[i] = task;
            return true;
        }
    }

    refreshTasks();

    return true;
}

// =====================================
// DELETE TASK
// =====================================

bool TaskManager::deleteTask(int id)
{
    if (!databaseManager || !databaseManager->isOpen())
        return false;

    if (!databaseManager->deleteTask(id))
        return false;

    for (int i = 0; i < tasks.size(); i++)
    {
        if (tasks[i].getId() == id)
        {
            tasks.removeAt(i);
            return true;
        }
    }

    return true;
}

// =====================================
// SEARCH TASKS
// =====================================

QList<Task> TaskManager::searchTasks(
    const QString &keyword
    ) const
{
    QList<Task> results;

    for (const Task &task : tasks)
    {
        if (task.getTitle().contains(
                keyword,
                Qt::CaseInsensitive))
        {
            results.append(task);
        }
    }

    return results;
}

// =====================================
// TOTAL TASKS
// =====================================

int TaskManager::getTotalTasks() const
{
    return tasks.size();
}

// =====================================
// PENDING TASKS
// =====================================

int TaskManager::getPendingTasks() const
{
    int count = 0;

    for (const Task &task : tasks)
    {
        if (task.getStatus() == "Pending")
        {
            count++;
        }
    }

    return count;
}

// =====================================
// COMPLETED TASKS
// =====================================

int TaskManager::getCompletedTasks() const
{
    int count = 0;

    for (const Task &task : tasks)
    {
        if (task.getStatus() == "Completed")
        {
            count++;
        }
    }

    return count;
}
