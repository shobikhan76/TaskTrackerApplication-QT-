
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "databasemanager.h"

class QLabel;
class QPushButton;
class QLineEdit;
class QTableWidget;
class QFrame;

class TaskManager;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:

    explicit MainWindow(QWidget *parent = nullptr);

    ~MainWindow();

private:

    // Database and business logic
    DatabaseManager databaseManager;
    TaskManager *taskManager;

    // Sidebar
    QFrame *sidebar;

    QPushButton *dashboardBtn;
    QPushButton *myTasksBtn;
    QPushButton *settingsBtn;

    // Dashboard
    QLabel *dashboardTitle;
    QLabel *welcomeLabel;

    // Statistics
    QLabel *totalCount;
    QLabel *pendingCount;
    QLabel *completedCount;

    // Search and buttons
    QLineEdit *searchInput;

    QPushButton *addTaskBtn;
    QPushButton *editTaskBtn;
    QPushButton *deleteTaskBtn;

    // Table
    QTableWidget *taskTable;

    // UI setup
    void setupUI();
    void setupSidebar();
    void setupDashboard();
    void setupStatistics();
    void setupTaskTable();
    void applyStyles();

    // Task operations
    void addTask();
    void editTask();
    void deleteTask();

    // Refresh dashboard
    void refreshTable();
    void updateStatistics();

    // Search
    void filterTasks(const QString &keyword);
};

#endif
