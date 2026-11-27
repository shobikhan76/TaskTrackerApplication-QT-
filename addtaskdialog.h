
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

    // Add new task
    explicit AddTaskDialog(QWidget *parent = nullptr);

    // Edit existing task
    explicit AddTaskDialog(
        const Task &task,
        QWidget *parent = nullptr
        );

    // Get task information
    QString getTitle() const;
    QString getDescription() const;
    QDate getDueDate() const;
    QString getPriority() const;
    QString getStatus() const;

private:

    // Input widgets
    QLineEdit *titleInput;
    QTextEdit *descriptionInput;
    QDateEdit *dueDateInput;
    QComboBox *priorityInput;
    QComboBox *statusInput;

    // Buttons
    QPushButton *saveButton;
    QPushButton *cancelButton;

    // Functions
    void setupUI();
    void applyStyles();
    void saveTask();
};

#endif
