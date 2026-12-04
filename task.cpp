
#include "task.h"

// =====================================
// CONSTRUCTOR
// =====================================

Task::Task(
    int id,
    const QString &title,
    const QString &description,
    const QDate &dueDate,
    const QString &priority,
    const QString &status,
    const QString &notes
    )
    : id(id),
    title(title),
    description(description),
    notes(notes),
    dueDate(dueDate),
    priority(priority),
    status(status)
{
}

// =====================================
// GETTERS
// =====================================

int Task::getId() const
{
    return id;
}

QString Task::getTitle() const
{
    return title;
}

QString Task::getDescription() const
{
    return description;
}

QString Task::getNotes() const
{
    return notes;
}

QDate Task::getDueDate() const
{
    return dueDate;
}

QString Task::getPriority() const
{
    return priority;
}

QString Task::getStatus() const
{
    return status;
}

// =====================================
// SETTERS
// =====================================

void Task::setId(int id)
{
    this->id = id;
}

void Task::setTitle(const QString &title)
{
    this->title = title;
}

void Task::setDescription(const QString &description)
{
    this->description = description;
}

void Task::setNotes(const QString &notes)
{
    this->notes = notes;
}

void Task::setDueDate(const QDate &dueDate)
{
    this->dueDate = dueDate;
}

void Task::setPriority(const QString &priority)
{
    this->priority = priority;
}

void Task::setStatus(const QString &status)
{
    this->status = status;
}
