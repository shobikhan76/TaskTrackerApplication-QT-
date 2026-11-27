
#include "addtaskdialog.h"

#include <QLineEdit>
#include <QTextEdit>
#include <QDateEdit>
#include <QCalendarWidget>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QMessageBox>
#include <QDate>

// =====================================
// ADD NEW TASK
// =====================================

AddTaskDialog::AddTaskDialog(QWidget *parent)
    : QDialog(parent)
{
    setupUI();
    applyStyles();

    setWindowTitle("Add New Task");

    // New tasks cannot have past due dates
    dueDateInput->setMinimumDate(QDate::currentDate());
    dueDateInput->setDate(QDate::currentDate());
}

// =====================================
// EDIT EXISTING TASK
// =====================================

AddTaskDialog::AddTaskDialog(
    const Task &task,
    QWidget *parent
    )
    : QDialog(parent)
{
    setupUI();
    applyStyles();

    setWindowTitle("Edit Task");

    // Allow editing existing past deadlines
    dueDateInput->setMinimumDate(QDate(1900, 1, 1));

    titleInput->setText(task.getTitle());

    descriptionInput->setPlainText(
        task.getDescription()
        );

    dueDateInput->setDate(task.getDueDate());

    priorityInput->setCurrentText(
        task.getPriority()
        );

    statusInput->setCurrentText(
        task.getStatus()
        );
}

// =====================================
// SETUP UI
// =====================================

void AddTaskDialog::setupUI()
{
    setMinimumWidth(460);
    setModal(true);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    mainLayout->setContentsMargins(25, 25, 25, 25);
    mainLayout->setSpacing(18);

    // =================================
    // HEADING
    // =================================

    QLabel *heading = new QLabel("Task Details");
    heading->setObjectName("dialogHeading");

    QLabel *subtitle = new QLabel(
        "Enter the information for your task."
        );

    subtitle->setObjectName("dialogSubtitle");

    mainLayout->addWidget(heading);
    mainLayout->addWidget(subtitle);

    // =================================
    // FORM
    // =================================

    QFormLayout *form = new QFormLayout();

    form->setSpacing(15);

    // Title
    titleInput = new QLineEdit(this);

    titleInput->setPlaceholderText(
        "Enter task title..."
        );

    titleInput->setMaxLength(100);

    form->addRow("Task Title:", titleInput);

    // Description
    descriptionInput = new QTextEdit(this);

    descriptionInput->setPlaceholderText(
        "Enter task description..."
        );

    descriptionInput->setFixedHeight(100);

    form->addRow("Description:", descriptionInput);

    // =================================
    // DUE DATE
    // =================================

    dueDateInput = new QDateEdit(this);

    // Enable calendar popup
    dueDateInput->setCalendarPopup(true);

    // Date format
    dueDateInput->setDisplayFormat("dd MMM yyyy");

    // Default date
    dueDateInput->setDate(QDate::currentDate());

    dueDateInput->setMinimumHeight(38);

    // Configure calendar
    QCalendarWidget *calendar =
        dueDateInput->calendarWidget();

    calendar->setGridVisible(true);

    calendar->setFirstDayOfWeek(Qt::Monday);

    calendar->setNavigationBarVisible(true);

    // Enable calendar interaction
    calendar->setEnabled(true);

    calendar->setFocusPolicy(Qt::StrongFocus);

    form->addRow("Due Date:", dueDateInput);

    // =================================
    // PRIORITY
    // =================================

    priorityInput = new QComboBox(this);

    priorityInput->addItems({
        "Low",
        "Medium",
        "High"
    });

    priorityInput->setCurrentText("Medium");

    form->addRow("Priority:", priorityInput);

    // =================================
    // STATUS
    // =================================

    statusInput = new QComboBox(this);

    statusInput->addItems({
        "Pending",
        "Completed"
    });

    form->addRow("Status:", statusInput);

    mainLayout->addLayout(form);

    // =================================
    // BUTTONS
    // =================================

    QHBoxLayout *buttonLayout = new QHBoxLayout();

    buttonLayout->addStretch();

    cancelButton = new QPushButton("Cancel", this);

    saveButton = new QPushButton("Save Task", this);

    cancelButton->setObjectName("cancelButton");

    saveButton->setObjectName("saveButton");

    cancelButton->setMinimumHeight(40);

    saveButton->setMinimumHeight(40);

    buttonLayout->addWidget(cancelButton);

    buttonLayout->addWidget(saveButton);

    mainLayout->addLayout(buttonLayout);

    // =================================
    // CONNECTIONS
    // =================================

    connect(
        cancelButton,
        &QPushButton::clicked,
        this,
        &QDialog::reject
        );

    connect(
        saveButton,
        &QPushButton::clicked,
        this,
        &AddTaskDialog::saveTask
        );
}

// =====================================
// GETTERS
// =====================================

QString AddTaskDialog::getTitle() const
{
    return titleInput->text().trimmed();
}

QString AddTaskDialog::getDescription() const
{
    return descriptionInput->toPlainText().trimmed();
}

QDate AddTaskDialog::getDueDate() const
{
    return dueDateInput->date();
}

QString AddTaskDialog::getPriority() const
{
    return priorityInput->currentText();
}

QString AddTaskDialog::getStatus() const
{
    return statusInput->currentText();
}

// =====================================
// SAVE AND VALIDATE
// =====================================

void AddTaskDialog::saveTask()
{
    if (titleInput->text().trimmed().isEmpty())
    {
        QMessageBox::warning(
            this,
            "Validation Error",
            "Please enter a task title."
            );

        titleInput->setFocus();

        return;
    }

    accept();
}

// =====================================
// STYLES
// =====================================

void AddTaskDialog::applyStyles()
{
    setStyleSheet(R"(

        QDialog {
            background-color: #F8FAFC;
        }

        QLabel#dialogHeading {
            color: #202B3C;
            font-size: 23px;
            font-weight: bold;
        }

        QLabel#dialogSubtitle {
            color: #64748B;
            font-size: 13px;
        }

        QFormLayout QLabel {
            color: #334155;
            font-weight: bold;
        }

        QLineEdit,
        QTextEdit,
        QDateEdit,
        QComboBox {
            background-color: white;
            color: #202B3C;
            border: 1px solid #CBD5E1;
            border-radius: 6px;
            padding: 9px;
        }

        QLineEdit:focus,
        QTextEdit:focus,
        QDateEdit:focus,
        QComboBox:focus {
            border: 1px solid #2563EB;
        }

        QPushButton#saveButton {
            background-color: #2563EB;
            color: white;
            border: none;
            border-radius: 6px;
            padding: 10px 18px;
            font-weight: bold;
        }

        QPushButton#saveButton:hover {
            background-color: #1D4ED8;
        }

        QPushButton#cancelButton {
            background-color: #E2E8F0;
            color: #334155;
            border: none;
            border-radius: 6px;
            padding: 10px 18px;
            font-weight: bold;
        }

        QPushButton#cancelButton:hover {
            background-color: #CBD5E1;
        }

    )");
}
