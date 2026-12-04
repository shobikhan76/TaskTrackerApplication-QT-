
#ifndef TASK_H
#define TASK_H

#include <QString>
#include <QDate>

class Task
{
private:
    int id;
    QString title;
    QString description;
    QString notes;
    QDate dueDate;
    QString priority;
    QString status;

public:

    Task(
        int id = 0,
        const QString &title = "",
        const QString &description = "",
        const QDate &dueDate = QDate::currentDate(),
        const QString &priority = "Medium",
        const QString &status = "Pending",
        const QString &notes = ""
        );

    // Getters
    int getId() const;
    QString getTitle() const;
    QString getDescription() const;
    QString getNotes() const;
    QDate getDueDate() const;
    QString getPriority() const;
    QString getStatus() const;


    // Setters
    void setId(int id);
    void setTitle(const QString &title);
    void setDescription(const QString &description);
    void setNotes(const QString &notes);
    void setDueDate(const QDate &dueDate);
    void setPriority(const QString &priority);
    void setStatus(const QString &status);
};

#endif
