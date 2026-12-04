#include "mainwindow.h"

#include "taskmanager.h"
#include "addtaskdialog.h"
#include "task.h"

#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QComboBox>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QFrame>
#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QHeaderView>
#include <QAbstractItemView>
#include <QMessageBox>
#include <QDate>
#include <QColor>
#include <QFont>
#include <QDialog>
#include <QTextEdit>
#include <QMenu>
#include <QMenuBar>
#include <QAction>
#include <QKeySequence>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QDir>
// =====================================
// CONSTRUCTOR
// =====================================
namespace
{
QString escapeCsvField(const QString &field)
{
    QString escaped = field;
    escaped.replace("\"", "\"\"");

    if (escaped.contains(',') ||
        escaped.contains('"') ||
        escaped.contains('\n') ||
        escaped.contains('\r'))
    {
        escaped = "\"" + escaped + "\"";
    }

    return escaped;
}

QList<QStringList> parseCsv(const QString &content)
{
    QList<QStringList> rows;
    QStringList row;
    QString field;

    bool insideQuotes = false;

    for (int i = 0; i < content.length(); ++i)
    {
        QChar ch = content[i];

        if (ch == '"')
        {
            if (insideQuotes &&
                i + 1 < content.length() &&
                content[i + 1] == '"')
            {
                field += '"';
                ++i;
            }
            else
            {
                insideQuotes = !insideQuotes;
            }
        }
        else if (ch == ',' && !insideQuotes)
        {
            row.append(field);
            field.clear();
        }
        else if ((ch == '\n' || ch == '\r') && !insideQuotes)
        {
            if (ch == '\r' &&
                i + 1 < content.length() &&
                content[i + 1] == '\n')
            {
                ++i;
            }

            row.append(field);
            field.clear();

            if (!row.isEmpty())
                rows.append(row);

            row.clear();
        }
        else
        {
            field += ch;
        }
    }

    if (!field.isEmpty() || !row.isEmpty())
    {
        row.append(field);
        rows.append(row);
    }

    return rows;
}
}
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    taskManager(nullptr)
{
    setWindowTitle("Task Tracker");
    resize(1150, 750);

    bool databaseReady = databaseManager.openDatabase();

    if (databaseReady)
    {
        taskManager = new TaskManager(&databaseManager);
    }

    setupUI();
    setupMenus();
    applyStyles();
    refreshTable();

    if (!databaseReady)
    {
        QMessageBox::critical(
            this,
            "Database Error",
            "Could not open database:\n" +
                databaseManager.getLastError()
            );
    }
}
void MainWindow::setupMenus()
{
    // FILE MENU
    QMenu *fileMenu = menuBar()->addMenu("File");
    // HELP MENU
    QMenu *helpMenu = menuBar()->addMenu("Help");

    QAction *aboutAction = helpMenu->addAction("About Task Tracker");

    connect(aboutAction, &QAction::triggered,
            this, &MainWindow::showAbout);

    QAction *newTaskAction = fileMenu->addAction("New Task");
    newTaskAction->setShortcut(QKeySequence::New);
    connect(newTaskAction, &QAction::triggered,
            this, &MainWindow::addTask);

    QAction *openAction = fileMenu->addAction("Open File");
    openAction->setShortcut(QKeySequence::Open);
    connect(openAction, &QAction::triggered,
            this, &MainWindow::openTasksFromCsv);

    QAction *saveAction = fileMenu->addAction("Save");
    saveAction->setShortcut(QKeySequence::Save);
    connect(saveAction, &QAction::triggered,
            this, &MainWindow::saveTasksToCsv);

    QAction *exportAction = fileMenu->addAction("Export");
    exportAction->setShortcut(QKeySequence("Ctrl+E"));
    connect(exportAction, &QAction::triggered,
            this, &MainWindow::exportTasksToCsv);

    fileMenu->addSeparator();
    QAction *exitAction = fileMenu->addAction("Exit");

    exitAction->setShortcut(QKeySequence("Ctrl+Q"));
    exitAction->setShortcutContext(Qt::ApplicationShortcut);

    connect(exitAction, &QAction::triggered,
            this, &MainWindow::close);

    // TASK MENU
    QMenu *taskMenu = menuBar()->addMenu("Tasks");

    QAction *deleteAction = taskMenu->addAction("Delete Selected Task");
    deleteAction->setShortcut(QKeySequence::Delete);
    connect(deleteAction, &QAction::triggered,
            this, &MainWindow::deleteSelectedTask);


    // EDIT MENU
    QMenu *editMenu = menuBar()->addMenu("Edit");

    QAction *searchAction = editMenu->addAction("Search Tasks");
    searchAction->setShortcut(QKeySequence::Find);

    connect(searchAction, &QAction::triggered, this, [this]()
            {
                searchInput->setFocus();
                searchInput->selectAll();
            });


    // VIEW MENU
    QMenu *viewMenu = menuBar()->addMenu("View");

    QAction *refreshAction = viewMenu->addAction("Refresh");
    refreshAction->setShortcut(QKeySequence(Qt::Key_F5));

    connect(refreshAction, &QAction::triggered,
            this, &MainWindow::refreshTable);
}

// =====================================
// DESTRUCTOR
// =====================================

MainWindow::~MainWindow()
{
    delete taskManager;
    taskManager = nullptr;
}

// =====================================
// MAIN UI
// =====================================

void MainWindow::setupUI()
{
    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    QHBoxLayout *mainLayout = new QHBoxLayout(central);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    setupSidebar();

    QWidget *content = new QWidget();

    QVBoxLayout *contentLayout = new QVBoxLayout(content);
    contentLayout->setContentsMargins(30, 25, 30, 25);
    contentLayout->setSpacing(20);

    setupDashboard();

    contentLayout->addWidget(dashboardTitle);
    contentLayout->addWidget(welcomeLabel);

    setupStatistics();

    QHBoxLayout *cardsLayout = new QHBoxLayout();
    cardsLayout->setSpacing(15);

    QFrame *totalCard = new QFrame();
    QFrame *pendingCard = new QFrame();
    QFrame *completedCard = new QFrame();

    totalCard->setObjectName("statCard");
    pendingCard->setObjectName("statCard");
    completedCard->setObjectName("statCard");

    QVBoxLayout *totalLayout = new QVBoxLayout(totalCard);

    totalLayout->addWidget(new QLabel("TOTAL TASKS"));

    totalCount = new QLabel("0");
    totalCount->setObjectName("totalCount");

    totalLayout->addWidget(totalCount);
    totalLayout->addWidget(new QLabel("All tasks"));

    QVBoxLayout *pendingLayout = new QVBoxLayout(pendingCard);

    pendingLayout->addWidget(new QLabel("PENDING TASKS"));

    pendingCount = new QLabel("0");
    pendingCount->setObjectName("pendingCount");

    pendingLayout->addWidget(pendingCount);
    pendingLayout->addWidget(new QLabel("Remaining tasks"));

    QVBoxLayout *completedLayout = new QVBoxLayout(completedCard);

    completedLayout->addWidget(new QLabel("COMPLETED TASKS"));

    completedCount = new QLabel("0");
    completedCount->setObjectName("completedCount");

    completedLayout->addWidget(completedCount);
    completedLayout->addWidget(new QLabel("Finished tasks"));

    cardsLayout->addWidget(totalCard);
    cardsLayout->addWidget(pendingCard);
    cardsLayout->addWidget(completedCard);

    contentLayout->addLayout(cardsLayout);

    // SEARCH AND FILTER

    QHBoxLayout *searchLayout = new QHBoxLayout();

    searchInput = new QLineEdit();
    searchInput->setPlaceholderText("Search tasks by title...");
    searchInput->setMinimumHeight(42);

    filterCombo = new QComboBox();

    filterCombo->addItems({
        "All",
        "Today",
        "Upcoming",
        "Pending",
        "Completed",
        "Overdue"
    });

    filterCombo->setMinimumHeight(42);
    filterCombo->setMinimumWidth(140);

    addTaskBtn = new QPushButton("+ Add Task");
    addTaskBtn->setObjectName("addTaskBtn");

    searchLayout->addWidget(searchInput, 1);
    searchLayout->addWidget(filterCombo);
    searchLayout->addWidget(addTaskBtn);

    contentLayout->addLayout(searchLayout);

    setupTaskTable();

    contentLayout->addWidget(taskTable, 1);

    mainLayout->addWidget(sidebar);
    mainLayout->addWidget(content, 1);

    // CONNECTIONS

    connect(
        addTaskBtn,
        &QPushButton::clicked,
        this,
        &MainWindow::addTask
        );

    connect(
        searchInput,
        &QLineEdit::textChanged,
        this,
        &MainWindow::filterTasks
        );

    connect(
        filterCombo,
        &QComboBox::currentTextChanged,
        this,
        [this](const QString &)
        {
            refreshTable();
        }
        );

    // Click a task row to show its details
    connect(
        taskTable,
        &QTableWidget::cellClicked,
        this,
        &MainWindow::showTaskDetails
        );
}

// =====================================
// SIDEBAR
// =====================================

void MainWindow::setupSidebar()
{
    sidebar = new QFrame();

    sidebar->setObjectName("sidebar");
    sidebar->setFixedWidth(220);

    QVBoxLayout *layout = new QVBoxLayout(sidebar);

    layout->setContentsMargins(20, 30, 20, 25);
    layout->setSpacing(15);

    QLabel *appTitle = new QLabel("TASK TRACKER");
    appTitle->setObjectName("appTitle");

    dashboardBtn = new QPushButton("Dashboard");
    dashboardBtn->setObjectName("activeButton");

    layout->addWidget(appTitle);
    layout->addSpacing(30);
    layout->addWidget(dashboardBtn);

    layout->addStretch();

    QLabel *footer = new QLabel("Task Tracker v1.0");
    footer->setObjectName("sidebarFooter");

    layout->addWidget(footer);
}

// =====================================
// DASHBOARD HEADING
// =====================================

void MainWindow::setupDashboard()
{
    dashboardTitle = new QLabel("Dashboard");
    dashboardTitle->setObjectName("dashboardTitle");

    welcomeLabel = new QLabel(
        "Manage your daily tasks efficiently."
        );
}

// =====================================
// STATISTICS INITIALIZATION
// =====================================

void MainWindow::setupStatistics()
{
    // Statistics labels are initialized in setupUI().
}

// =====================================
// TASK TABLE
// =====================================

void MainWindow::setupTaskTable()
{
    taskTable = new QTableWidget();

    taskTable->setColumnCount(6);

    taskTable->setHorizontalHeaderLabels({
        "ID",
        "Task Title",
        "Due Date",
        "Priority",
        "Status",
        "Actions"
    });

    taskTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
        );

    taskTable->horizontalHeader()->setSectionResizeMode(
        5,
        QHeaderView::ResizeToContents
        );

    taskTable->verticalHeader()->setVisible(false);

    taskTable->setSelectionBehavior(
        QAbstractItemView::SelectRows
        );

    taskTable->setSelectionMode(
        QAbstractItemView::SingleSelection
        );

    taskTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers
        );

    taskTable->setAlternatingRowColors(true);
    taskTable->setShowGrid(false);
    taskTable->setMinimumHeight(300);
}
// =====================================
// ABOUT TASK TRACKER
// =====================================

void MainWindow::showAbout()
{
    QMessageBox aboutBox(this);

    aboutBox.setWindowTitle("About Task Tracker");
    aboutBox.setIcon(QMessageBox::Information);

    aboutBox.setText(
        "<h2 style='color:#2563EB;'>Task Tracker</h2>"
        "<p><b>Version:</b> 1.0</p>"
        "<p>A simple and user-friendly desktop application "
        "designed to help you organize and manage your daily tasks.</p>"
        );

    aboutBox.setInformativeText(
        "<b>Features</b><br>"
        "• Create, edit and delete tasks<br>"
        "• Set task descriptions and additional notes<br>"
        "• Set due dates and priorities<br>"
        "• Track pending, completed and overdue tasks<br>"
        "• Search and filter tasks<br>"
        "• View task details<br>"
        "• Import, save and export tasks using CSV files<br>"
        "<br>"

        "<b>Developed With</b><br>"
        "C++ and Qt 6.11.2<br>"
        "Qt Widgets<br>"
        "CMake<br>"
        "<br>"

        "<b>Developer</b><br>"
        "Muhammad Shoban<br>"
        "Software Engineering Student<br>"
        "Tomas Bata University in Zlín<br>"
        "<br>"

        "© 2026 Task Tracker. All rights reserved."
        );

    aboutBox.setStandardButtons(QMessageBox::Ok);
    aboutBox.exec();
}
// =====================================
// ADD TASK
// =====================================

void MainWindow::addTask()
{
    if (!taskManager)
        return;

    AddTaskDialog dialog(this);

    if (dialog.exec() == QDialog::Accepted)
    {
        Task task(
            0,
            dialog.getTitle(),
            dialog.getDescription(),
            dialog.getDueDate(),
            dialog.getPriority(),
            dialog.getStatus(),
            dialog.getNotes()
            );

        if (taskManager->addTask(task))
        {
            refreshTable();

            QMessageBox::information(
                this,
                "Success",
                "Task added successfully."
                );
        }
        else
        {
            QMessageBox::critical(
                this,
                "Error",
                "Could not save task:\n" +
                    databaseManager.getLastError()
                );
        }
    }
}

// =====================================
// EDIT TASK BY ID
// =====================================

void MainWindow::editTaskById(int id)
{
    if (!taskManager)
        return;

    Task selectedTask;
    bool found = false;

    for (const Task &task : taskManager->getAllTasks())
    {
        if (task.getId() == id)
        {
            selectedTask = task;
            found = true;
            break;
        }
    }

    if (!found)
    {
        QMessageBox::warning(
            this,
            "Task Not Found",
            "The selected task could not be found."
            );

        return;
    }

    AddTaskDialog dialog(selectedTask, this);

    if (dialog.exec() == QDialog::Accepted)
    {
        Task updatedTask(
            id,
            dialog.getTitle(),
            dialog.getDescription(),
            dialog.getDueDate(),
            dialog.getPriority(),
            dialog.getStatus(),
            dialog.getNotes()
            );

        if (taskManager->updateTask(updatedTask))
        {
            refreshTable();

            QMessageBox::information(
                this,
                "Success",
                "Task updated successfully."
                );
        }
        else
        {
            QMessageBox::critical(
                this,
                "Error",
                "Could not update task:\n" +
                    databaseManager.getLastError()
                );
        }
    }
}

// =====================================
// DELETE TASK BY ID
// =====================================

void MainWindow::deleteTaskById(int id)
{
    if (!taskManager)
        return;

    QMessageBox::StandardButton answer =
        QMessageBox::question(
            this,
            "Delete Task",
            "Are you sure you want to delete this task?",
            QMessageBox::Yes | QMessageBox::No
            );

    if (answer == QMessageBox::Yes)
    {
        if (taskManager->deleteTask(id))
        {
            refreshTable();

            QMessageBox::information(
                this,
                "Success",
                "Task deleted successfully."
                );
        }
        else
        {
            QMessageBox::critical(
                this,
                "Error",
                "Could not delete task:\n" +
                    databaseManager.getLastError()
                );
        }
    }
}

// =====================================
// SHOW TASK DETAILS WHEN ROW IS CLICKED
// =====================================

void MainWindow::showTaskDetails(int row, int column)
{
    // Do not open details when clicking Actions
    if (column == 5 || !taskManager)
        return;

    QTableWidgetItem *idItem = taskTable->item(row, 0);

    if (!idItem)
        return;

    const int taskId = idItem->text().toInt();

    const QList<Task> tasks = taskManager->getAllTasks();

    for (const Task &task : tasks)
    {
        if (task.getId() == taskId)
        {
            QDialog dialog(this);

            dialog.setWindowTitle("Task Details");
            dialog.setMinimumWidth(480);
            dialog.setMinimumHeight(420);

            QVBoxLayout *layout = new QVBoxLayout(&dialog);

            layout->setContentsMargins(24, 24, 24, 24);
            layout->setSpacing(12);

            // Task title
            QLabel *titleLabel = new QLabel(
                task.getTitle(),
                &dialog
                );

            titleLabel->setStyleSheet(
                "font-size: 22px;"
                "font-weight: bold;"
                "color: #202B3C;"
                );

            titleLabel->setWordWrap(true);

            layout->addWidget(titleLabel);

            // Task information
            QLabel *dateLabel = new QLabel(
                "Due date: " +
                    task.getDueDate().toString("dd MMM yyyy"),
                &dialog
                );

            QLabel *priorityLabel = new QLabel(
                "Priority: " + task.getPriority(),
                &dialog
                );

            QLabel *statusLabel = new QLabel(
                "Status: " + task.getStatus(),
                &dialog
                );

            layout->addWidget(dateLabel);
            layout->addWidget(priorityLabel);
            layout->addWidget(statusLabel);

            // Description heading
            QLabel *descriptionHeading = new QLabel(
                "Description",
                &dialog
                );

            descriptionHeading->setStyleSheet(
                "font-weight: bold;"
                "font-size: 14px;"
                "color: #202B3C;"
                );

            layout->addWidget(descriptionHeading);

            // Description content
            QTextEdit *descriptionText = new QTextEdit(&dialog);

            descriptionText->setReadOnly(true);

            descriptionText->setPlainText(
                task.getDescription().isEmpty()
                    ? "No description provided."
                    : task.getDescription()
                );

            descriptionText->setMinimumHeight(90);

            layout->addWidget(descriptionText);

            // Notes heading
            QLabel *notesHeading = new QLabel(
                "Additional Notes",
                &dialog
                );

            notesHeading->setStyleSheet(
                "font-weight: bold;"
                "font-size: 14px;"
                "color: #202B3C;"
                );

            layout->addWidget(notesHeading);

            // Notes content
            QTextEdit *notesText = new QTextEdit(&dialog);

            notesText->setReadOnly(true);

            notesText->setPlainText(
                task.getNotes().isEmpty()
                    ? "No additional notes."
                    : task.getNotes()
                );

            notesText->setMinimumHeight(110);

            layout->addWidget(notesText);

            // Close button
            QPushButton *closeButton = new QPushButton(
                "Close",
                &dialog
                );

            closeButton->setFixedHeight(36);

            closeButton->setStyleSheet(
                "QPushButton {"
                "background-color: #2563EB;"
                "color: white;"
                "border: none;"
                "border-radius: 6px;"
                "padding: 8px 18px;"
                "font-weight: bold;"
                "}"
                "QPushButton:hover {"
                "background-color: #1D4ED8;"
                "}"
                );

            connect(
                closeButton,
                &QPushButton::clicked,
                &dialog,
                &QDialog::accept
                );

            layout->addWidget(closeButton);

            dialog.exec();

            return;
        }
    }
}

// =====================================
// REFRESH TABLE AND APPLY FILTERS
// =====================================

void MainWindow::refreshTable()
{
    if (!taskManager)
        return;

    QString keyword = searchInput->text().trimmed();
    QString selectedFilter = filterCombo->currentText();

    QList<Task> tasks;

    if (keyword.isEmpty())
    {
        tasks = taskManager->getAllTasks();
    }
    else
    {
        tasks = taskManager->searchTasks(keyword);
    }

    taskTable->setRowCount(0);

    QDate today = QDate::currentDate();

    for (const Task &task : tasks)
    {
        QDate dueDate = task.getDueDate();

        QString originalStatus = task.getStatus();

        bool completed = (originalStatus == "Completed");

        bool overdue =
            !completed &&
            dueDate.isValid() &&
            dueDate < today;

        bool dueToday =
            !completed &&
            dueDate.isValid() &&
            dueDate == today;

        bool upcoming =
            !completed &&
            dueDate.isValid() &&
            dueDate > today;

        // APPLY FILTERS

        if (selectedFilter == "Today" && !dueToday)
            continue;

        if (selectedFilter == "Upcoming" && !upcoming)
            continue;

        if (selectedFilter == "Pending" &&
            (originalStatus != "Pending" || overdue))
            continue;

        if (selectedFilter == "Completed" && !completed)
            continue;

        if (selectedFilter == "Overdue" && !overdue)
            continue;

        // INSERT ROW

        int row = taskTable->rowCount();

        taskTable->insertRow(row);

        // ID
        taskTable->setItem(
            row,
            0,
            new QTableWidgetItem(
                QString::number(task.getId())
                )
            );

        // Title
        taskTable->setItem(
            row,
            1,
            new QTableWidgetItem(task.getTitle())
            );

        // Due date
        taskTable->setItem(
            row,
            2,
            new QTableWidgetItem(
                dueDate.toString("dd MMM yyyy")
                )
            );

        // PRIORITY COLORS

        QString priority = task.getPriority();

        QTableWidgetItem *priorityItem =
            new QTableWidgetItem(priority);

        if (priority.compare("High", Qt::CaseInsensitive) == 0)
        {
            priorityItem->setForeground(QColor("#DC2626"));
            priorityItem->setBackground(QColor("#FEE2E2"));
            priorityItem->setFont(
                QFont("Arial", 10, QFont::Bold)
                );
        }
        else if (priority.compare("Medium", Qt::CaseInsensitive) == 0)
        {
            priorityItem->setForeground(QColor("#C2410C"));
            priorityItem->setBackground(QColor("#FFEDD5"));
            priorityItem->setFont(
                QFont("Arial", 10, QFont::Bold)
                );
        }
        else if (priority.compare("Low", Qt::CaseInsensitive) == 0)
        {
            priorityItem->setForeground(QColor("#15803D"));
            priorityItem->setBackground(QColor("#DCFCE7"));
            priorityItem->setFont(
                QFont("Arial", 10, QFont::Bold)
                );
        }

        taskTable->setItem(row, 3, priorityItem);

        // AUTOMATIC OVERDUE DETECTION

        QString displayStatus = originalStatus;

        if (overdue)
        {
            displayStatus = "Overdue";
        }

        QTableWidgetItem *statusItem =
            new QTableWidgetItem(displayStatus);

        if (displayStatus == "Overdue")
        {
            statusItem->setForeground(QColor("#DC2626"));
            statusItem->setBackground(QColor("#FEE2E2"));
            statusItem->setFont(
                QFont("Arial", 10, QFont::Bold)
                );
        }
        else if (displayStatus == "Completed")
        {
            statusItem->setForeground(QColor("#16A34A"));
        }

        taskTable->setItem(row, 4, statusItem);

        // Description and notes tooltip
        taskTable->item(row, 1)->setToolTip(
            "Description:\n" + task.getDescription() +
            "\n\nAdditional Notes:\n" + task.getNotes()
            );

        // Disable direct cell editing
        for (int col = 0; col < 5; col++)
        {
            taskTable->item(row, col)->setFlags(
                taskTable->item(row, col)->flags()
                & ~Qt::ItemIsEditable
                );
        }

        // ACTION BUTTONS

        QWidget *actionWidget = new QWidget(taskTable);

        QHBoxLayout *actionLayout =
            new QHBoxLayout(actionWidget);

        actionLayout->setContentsMargins(5, 3, 5, 3);
        actionLayout->setSpacing(8);
        actionLayout->setAlignment(Qt::AlignCenter);

        // Edit button
        QPushButton *editButton =
            new QPushButton("Edit", actionWidget);

        editButton->setObjectName("rowEditButton");
        editButton->setCursor(Qt::PointingHandCursor);
        editButton->setFixedSize(65, 30);

        // Delete button
        QPushButton *deleteButton =
            new QPushButton("Delete", actionWidget);

        deleteButton->setObjectName("rowDeleteButton");
        deleteButton->setCursor(Qt::PointingHandCursor);
        deleteButton->setFixedSize(75, 30);

        actionLayout->addWidget(editButton);
        actionLayout->addWidget(deleteButton);

        taskTable->setCellWidget(
            row,
            5,
            actionWidget
            );

        const int taskId = task.getId();

        connect(
            editButton,
            &QPushButton::clicked,
            this,
            [this, taskId]()
            {
                editTaskById(taskId);
            }
            );

        connect(
            deleteButton,
            &QPushButton::clicked,
            this,
            [this, taskId]()
            {
                deleteTaskById(taskId);
            }
            );

        taskTable->setRowHeight(row, 48);
    }

    updateStatistics();
}

// =====================================
// UPDATE STATISTICS
// =====================================

void MainWindow::updateStatistics()
{
    if (!taskManager)
        return;

    totalCount->setText(
        QString::number(taskManager->getTotalTasks())
        );

    pendingCount->setText(
        QString::number(taskManager->getPendingTasks())
        );

    completedCount->setText(
        QString::number(taskManager->getCompletedTasks())
        );
}

// =====================================
// SEARCH TASKS
// =====================================

void MainWindow::filterTasks(const QString &keyword)
{
    Q_UNUSED(keyword);

    refreshTable();
}
// =====================================
// OPEN CSV FILE AND IMPORT TASKS
// =====================================

void MainWindow::openTasksFromCsv()
{
    if (!taskManager)
    {
        QMessageBox::warning(this, "Database Error",
                             "The task manager is not available.");
        return;
    }

    QString filePath = QFileDialog::getOpenFileName(
        this,
        "Open Task CSV File",
        QDir::homePath(),
        "CSV Files (*.csv)"
        );

    if (filePath.isEmpty())
        return;

    QFile file(filePath);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QMessageBox::critical(this, "File Error",
                              "Could not open the selected file.");
        return;
    }

    QString content = QString::fromUtf8(file.readAll());
    file.close();

    QList<QStringList> rows = parseCsv(content);

    if (rows.isEmpty())
    {
        QMessageBox::warning(this, "Empty File",
                             "The selected CSV file contains no tasks.");
        return;
    }

    int importedCount = 0;
    int skippedCount = 0;

    // Expected columns:
    // Title, Description, Due Date, Priority, Status, Notes

    for (int i = 0; i < rows.size(); ++i)
    {
        QStringList columns = rows[i];

        // Skip the CSV header
        if (i == 0 &&
            !columns.isEmpty() &&
            columns[0].trimmed().compare(
                "Title", Qt::CaseInsensitive) == 0)
        {
            continue;
        }

        if (columns.size() < 6)
        {
            skippedCount++;
            continue;
        }

        QString title = columns[0].trimmed();
        QString description = columns[1];
        QDate dueDate = QDate::fromString(
            columns[2].trimmed(), "yyyy-MM-dd");
        QString priority = columns[3].trimmed();
        QString status = columns[4].trimmed();
        QString notes = columns[5];

        if (title.isEmpty() ||
            !dueDate.isValid() ||
            priority.isEmpty() ||
            status.isEmpty())
        {
            skippedCount++;
            continue;
        }

        Task task(
            0,
            title,
            description,
            dueDate,
            priority,
            status,
            notes
            );

        if (taskManager->addTask(task))
            importedCount++;
        else
            skippedCount++;
    }

    refreshTable();

    QMessageBox::information(
        this,
        "Import Complete",
        QString("Imported tasks: %1\nSkipped rows: %2")
            .arg(importedCount)
            .arg(skippedCount)
        );
}


// =====================================
// SAVE TASKS TO CSV
// =====================================

void MainWindow::saveTasksToCsv()
{
    if (!taskManager)
    {
        QMessageBox::warning(this, "Database Error",
                             "The task manager is not available.");
        return;
    }

    // Ask for a file path the first time Save is used.
    if (currentCsvFilePath.isEmpty())
    {
        currentCsvFilePath = QFileDialog::getSaveFileName(
            this,
            "Save Tasks",
            QDir::homePath() + "/my_tasks.csv",
            "CSV Files (*.csv)"
            );
    }

    if (currentCsvFilePath.isEmpty())
        return;

    // Add .csv if the user did not type the extension.
    if (!currentCsvFilePath.endsWith(".csv", Qt::CaseInsensitive))
        currentCsvFilePath += ".csv";

    QFile file(currentCsvFilePath);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QMessageBox::critical(this, "Save Error",
                              "Could not save the CSV file.");
        return;
    }

    QTextStream stream(&file);

    stream << "Title,Description,Due Date,Priority,Status,Notes\n";

    const QList<Task> tasks = taskManager->getAllTasks();

    for (const Task &task : tasks)
    {
        stream << escapeCsvField(task.getTitle()) << ","
               << escapeCsvField(task.getDescription()) << ","
               << task.getDueDate().toString("yyyy-MM-dd") << ","
               << escapeCsvField(task.getPriority()) << ","
               << escapeCsvField(task.getStatus()) << ","
               << escapeCsvField(task.getNotes()) << "\n";
    }

    file.close();

    QMessageBox::information(
        this,
        "Saved",
        "Tasks saved successfully to:\n" + currentCsvFilePath
        );
}


// =====================================
// EXPORT TASKS TO A SEPARATE CSV FILE
// =====================================

void MainWindow::exportTasksToCsv()
{
    if (!taskManager)
    {
        QMessageBox::warning(this, "Database Error",
                             "The task manager is not available.");
        return;
    }

    QString filePath = QFileDialog::getSaveFileName(
        this,
        "Export Tasks",
        QDir::homePath() + "/exported_tasks.csv",
        "CSV Files (*.csv)"
        );

    if (filePath.isEmpty())
        return;

    if (!filePath.endsWith(".csv", Qt::CaseInsensitive))
        filePath += ".csv";

    QFile file(filePath);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QMessageBox::critical(this, "Export Error",
                              "Could not export the tasks.");
        return;
    }

    QTextStream stream(&file);

    stream << "Title,Description,Due Date,Priority,Status,Notes\n";

    const QList<Task> tasks = taskManager->getAllTasks();

    for (const Task &task : tasks)
    {
        stream << escapeCsvField(task.getTitle()) << ","
               << escapeCsvField(task.getDescription()) << ","
               << task.getDueDate().toString("yyyy-MM-dd") << ","
               << escapeCsvField(task.getPriority()) << ","
               << escapeCsvField(task.getStatus()) << ","
               << escapeCsvField(task.getNotes()) << "\n";
    }

    file.close();

    QMessageBox::information(
        this,
        "Export Complete",
        QString("Successfully exported %1 tasks to:\n%2")
            .arg(tasks.size())
            .arg(filePath)
        );
}


// =====================================
// DELETE SELECTED TASK USING DELETE KEY
// =====================================

void MainWindow::deleteSelectedTask()
{
    if (!taskManager)
        return;

    int row = taskTable->currentRow();

    if (row < 0)
    {
        QMessageBox::information(
            this,
            "No Task Selected",
            "Please select a task from the table first."
            );
        return;
    }

    QTableWidgetItem *idItem = taskTable->item(row, 0);

    if (!idItem)
        return;

    int taskId = idItem->text().toInt();

    deleteTaskById(taskId);
}
// =====================================
// STYLES
// =====================================

void MainWindow::applyStyles()
{
    setStyleSheet(R"(

        QMainWindow {
            background-color: #F4F6FA;
        }

        QFrame#sidebar {
            background-color: #202B3C;
            border: none;
        }

        QLabel#appTitle {
            color: white;
            font-size: 20px;
            font-weight: bold;
        }

        QLabel#sidebarFooter {
            color: #94A3B8;
            font-size: 11px;
        }

        QPushButton#sideButton,
        QPushButton#activeButton {
            color: white;
            text-align: left;
            padding: 12px;
            border: none;
            border-radius: 7px;
        }

        QPushButton#sideButton {
            background-color: transparent;
        }

        QPushButton#sideButton:hover,
        QPushButton#activeButton {
            background-color: #34445C;
        }

        QLabel#dashboardTitle {
            color: #202B3C;
            font-size: 28px;
            font-weight: bold;
        }

        QLabel {
            color: #475569;
            font-size: 13px;
        }

        QFrame#statCard {
            background-color: white;
            border: 1px solid #E2E8F0;
            border-radius: 10px;
        }

        QLabel#totalCount {
            color: #2563EB;
            font-size: 32px;
            font-weight: bold;
        }

        QLabel#pendingCount {
            color: #D97706;
            font-size: 32px;
            font-weight: bold;
        }

        QLabel#completedCount {
            color: #16A34A;
            font-size: 32px;
            font-weight: bold;
        }

        QLineEdit {
            background-color: white;
            border: 1px solid #CBD5E1;
            border-radius: 7px;
            padding: 10px;
            font-size: 14px;
        }

        QLineEdit:focus {
            border: 1px solid #2563EB;
        }

        QComboBox {
            background-color: white;
            color: #202B3C;
            border: 1px solid #CBD5E1;
            border-radius: 7px;
            padding: 8px;
            font-size: 13px;
        }

        QComboBox:hover {
            border: 1px solid #2563EB;
        }

        QComboBox::drop-down {
            border: none;
            width: 25px;
        }

        QComboBox QAbstractItemView {
            background-color: white;
            color: #202B3C;
            selection-background-color: #DBEAFE;
            selection-color: #1E293B;
            padding: 5px;
        }

        QPushButton#addTaskBtn {
            background-color: #2563EB;
            color: white;
            border: none;
            border-radius: 7px;
            padding: 10px 15px;
            font-weight: bold;
        }

        QPushButton#addTaskBtn:hover {
            background-color: #1D4ED8;
        }

        QPushButton#addTaskBtn:pressed {
            background-color: #1E40AF;
        }

        QPushButton#rowEditButton {
            background-color: #DBEAFE;
            color: #1D4ED8;
            border: none;
            border-radius: 6px;
            font-weight: bold;
        }

        QPushButton#rowEditButton:hover {
            background-color: #BFDBFE;
        }

        QPushButton#rowEditButton:pressed {
            background-color: #93C5FD;
        }

        QPushButton#rowDeleteButton {
            background-color: #FEE2E2;
            color: #DC2626;
            border: none;
            border-radius: 6px;
            font-weight: bold;
        }

        QPushButton#rowDeleteButton:hover {
            background-color: #FECACA;
        }

        QPushButton#rowDeleteButton:pressed {
            background-color: #FCA5A5;
        }

        QTableWidget {
            background-color: white;
            alternate-background-color: #F8FAFC;
            border: 1px solid #E2E8F0;
            border-radius: 9px;
            gridline-color: #E2E8F0;
            font-size: 13px;
        }

        QHeaderView::section {
            background-color: #EAF0F8;
            color: #202B3C;
            padding: 12px;
            border: none;
            font-weight: bold;
        }

        QTableWidget::item {
            padding: 8px;
        }

        QTableWidget::item:selected {
            background-color: #DBEAFE;
            color: #1E293B;
        }

    )");
}