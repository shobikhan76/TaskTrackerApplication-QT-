
#include "mainwindow.h"

#include "taskmanager.h"
#include "addtaskdialog.h"
#include "task.h"

#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QFrame>
#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QHeaderView>
#include <QAbstractItemView>
#include <QMessageBox>

// =====================================
// CONSTRUCTOR
// =====================================

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    taskManager(nullptr)
{
    setWindowTitle("Task Tracker");

    resize(1150, 750);

    // Open database first
    bool databaseReady = databaseManager.openDatabase();

    if (databaseReady)
    {
        taskManager = new TaskManager(&databaseManager);
    }

    setupUI();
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

    // Sidebar
    setupSidebar();

    // Main content
    QWidget *content = new QWidget();

    QVBoxLayout *contentLayout = new QVBoxLayout(content);

    contentLayout->setContentsMargins(30, 25, 30, 25);
    contentLayout->setSpacing(20);

    // Heading
    setupDashboard();

    contentLayout->addWidget(dashboardTitle);
    contentLayout->addWidget(welcomeLabel);

    // Statistics
    setupStatistics();

    QHBoxLayout *cardsLayout = new QHBoxLayout();

    cardsLayout->setSpacing(15);

    QFrame *totalCard = new QFrame();
    QFrame *pendingCard = new QFrame();
    QFrame *completedCard = new QFrame();

    totalCard->setObjectName("statCard");
    pendingCard->setObjectName("statCard");
    completedCard->setObjectName("statCard");

    // Total
    QVBoxLayout *totalLayout = new QVBoxLayout(totalCard);

    totalLayout->addWidget(new QLabel("TOTAL TASKS"));

    totalCount = new QLabel("0");
    totalCount->setObjectName("totalCount");

    totalLayout->addWidget(totalCount);
    totalLayout->addWidget(new QLabel("All tasks"));

    // Pending
    QVBoxLayout *pendingLayout = new QVBoxLayout(pendingCard);

    pendingLayout->addWidget(new QLabel("PENDING TASKS"));

    pendingCount = new QLabel("0");
    pendingCount->setObjectName("pendingCount");

    pendingLayout->addWidget(pendingCount);
    pendingLayout->addWidget(new QLabel("Remaining tasks"));

    // Completed
    QVBoxLayout *completedLayout =
        new QVBoxLayout(completedCard);

    completedLayout->addWidget(
        new QLabel("COMPLETED TASKS")
        );

    completedCount = new QLabel("0");
    completedCount->setObjectName("completedCount");

    completedLayout->addWidget(completedCount);
    completedLayout->addWidget(new QLabel("Finished tasks"));

    cardsLayout->addWidget(totalCard);
    cardsLayout->addWidget(pendingCard);
    cardsLayout->addWidget(completedCard);

    contentLayout->addLayout(cardsLayout);

    // Search section
    QHBoxLayout *searchLayout = new QHBoxLayout();

    searchInput = new QLineEdit();

    searchInput->setPlaceholderText(
        "Search tasks by title..."
        );

    searchInput->setMinimumHeight(42);

    // Buttons
    addTaskBtn = new QPushButton("+ Add Task");
    editTaskBtn = new QPushButton("Edit Selected");
    deleteTaskBtn = new QPushButton("Delete Selected");

    addTaskBtn->setObjectName("addTaskBtn");
    editTaskBtn->setObjectName("editTaskBtn");
    deleteTaskBtn->setObjectName("deleteTaskBtn");

    searchLayout->addWidget(searchInput, 1);
    searchLayout->addWidget(addTaskBtn);
    searchLayout->addWidget(editTaskBtn);
    searchLayout->addWidget(deleteTaskBtn);

    contentLayout->addLayout(searchLayout);

    // Task table
    setupTaskTable();

    contentLayout->addWidget(taskTable, 1);

    // Add content to main layout
    mainLayout->addWidget(sidebar);
    mainLayout->addWidget(content, 1);

    // Connections

    connect(addTaskBtn, &QPushButton::clicked,
            this, &MainWindow::addTask);

    connect(editTaskBtn, &QPushButton::clicked,
            this, &MainWindow::editTask);

    connect(deleteTaskBtn, &QPushButton::clicked,
            this, &MainWindow::deleteTask);

    connect(searchInput, &QLineEdit::textChanged,
            this, &MainWindow::filterTasks);

    connect(taskTable, &QTableWidget::cellDoubleClicked,
            this, [this](int, int) {
                editTask();
            });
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
    myTasksBtn = new QPushButton("My Tasks");
    settingsBtn = new QPushButton("Settings");

    dashboardBtn->setObjectName("activeButton");
    myTasksBtn->setObjectName("sideButton");
    settingsBtn->setObjectName("sideButton");

    layout->addWidget(appTitle);

    layout->addSpacing(30);

    layout->addWidget(dashboardBtn);
    layout->addWidget(myTasksBtn);
    layout->addWidget(settingsBtn);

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
    // Counters are initialized in setupUI.
}

// =====================================
// TASK TABLE
// =====================================

void MainWindow::setupTaskTable()
{
    taskTable = new QTableWidget();

    taskTable->setColumnCount(5);

    taskTable->setHorizontalHeaderLabels({
        "ID",
        "Task Title",
        "Due Date",
        "Priority",
        "Status"
    });

    taskTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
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
            dialog.getStatus()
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
// EDIT TASK
// =====================================

void MainWindow::editTask()
{
    if (!taskManager)
        return;

    int row = taskTable->currentRow();

    if (row < 0)
    {
        QMessageBox::warning(
            this,
            "Select Task",
            "Please select a task to edit."
            );

        return;
    }

    int id = taskTable->item(row, 0)->text().toInt();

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
        return;

    AddTaskDialog dialog(selectedTask, this);

    if (dialog.exec() == QDialog::Accepted)
    {
        Task updatedTask(
            id,
            dialog.getTitle(),
            dialog.getDescription(),
            dialog.getDueDate(),
            dialog.getPriority(),
            dialog.getStatus()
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
// DELETE TASK
// =====================================

void MainWindow::deleteTask()
{
    if (!taskManager)
        return;

    int row = taskTable->currentRow();

    if (row < 0)
    {
        QMessageBox::warning(
            this,
            "Select Task",
            "Please select a task to delete."
            );

        return;
    }

    int id = taskTable->item(row, 0)->text().toInt();

    QMessageBox::StandardButton answer =
        QMessageBox::question(
            this,
            "Confirm Delete",
            "Are you sure you want to delete this task?",
            QMessageBox::Yes | QMessageBox::No
            );

    if (answer == QMessageBox::Yes)
    {
        if (taskManager->deleteTask(id))
        {
            refreshTable();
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
// REFRESH TABLE
// =====================================

void MainWindow::refreshTable()
{
    if (!taskManager)
        return;

    QString keyword = searchInput->text();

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

    for (const Task &task : tasks)
    {
        int row = taskTable->rowCount();

        taskTable->insertRow(row);

        taskTable->setItem(
            row, 0,
            new QTableWidgetItem(
                QString::number(task.getId())
                )
            );

        taskTable->setItem(
            row, 1,
            new QTableWidgetItem(task.getTitle())
            );

        taskTable->setItem(
            row, 2,
            new QTableWidgetItem(
                task.getDueDate().toString("dd MMM yyyy")
                )
            );

        taskTable->setItem(
            row, 3,
            new QTableWidgetItem(task.getPriority())
            );

        taskTable->setItem(
            row, 4,
            new QTableWidgetItem(task.getStatus())
            );

        // Description available as a tooltip
        taskTable->item(row, 1)->setToolTip(
            task.getDescription()
            );

        for (int col = 0; col < 5; col++)
        {
            taskTable->item(row, col)->setFlags(
                taskTable->item(row, col)->flags()
                & ~Qt::ItemIsEditable
                );
        }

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

        QPushButton#editTaskBtn {
            background-color: #E2E8F0;
            color: #334155;
            border: none;
            border-radius: 7px;
            padding: 10px 15px;
        }

        QPushButton#deleteTaskBtn {
            background-color: #FEE2E2;
            color: #B91C1C;
            border: none;
            border-radius: 7px;
            padding: 10px 15px;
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

    )");
}
