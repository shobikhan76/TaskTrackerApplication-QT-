
#ifndef ADDTASKDIALOG_H
#define ADDTASKDIALOG_H

#include <QDialog>
#include "task.h"

class QLineEdit;
class QTextEdit;
class QDateEdit;
class QComboBox;
class QPushButton;

class AddTaskDialog : public QDialog
{
    Q_OBJECT

public:

    explicit AddTaskDialog(QWidget *parent = nullptr);

    explicit AddTaskDialog(
        const Task &task,
        QWidget *parent = nullptr
        );

    QString getTitle() const;
    QString getDescription() const;
    QString getNotes() const;
    QDate getDueDate() const;
    QString getPriority() const;
    QString getStatus() const;

private:

    QLineEdit *titleInput;
    QTextEdit *descriptionInput;
    QTextEdit *notesInput;
    QDateEdit *dueDateInput;
    QComboBox *priorityInput;
    QComboBox *statusInput;

    QPushButton *saveButton;
    QPushButton *cancelButton;

    void setupUI();
    void applyStyles();
    void saveTask();
};

#endif
