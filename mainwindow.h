#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include "databasemanager.h"

class QLabel;
class QPushButton;
class QLineEdit;
class QTableWidget;
class QFrame;
class TaskManager;
class QComboBox;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    DatabaseManager databaseManager;
    TaskManager *taskManager;

    QString currentCsvFilePath;

    // Sidebar
    QFrame *sidebar;
    QPushButton *dashboardBtn;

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
    QComboBox *filterCombo;

    // Table
    QTableWidget *taskTable;

    // UI setup
    void setupUI();
    void setupMenus();
    void setupSidebar();
    void setupDashboard();
    void setupStatistics();
    void setupTaskTable();
    void applyStyles();
    void showAbout();
    // Task operations
    void addTask();
    void editTaskById(int id);
    void deleteTaskById(int id);
    void deleteSelectedTask();
    void showTaskDetails(int row, int column);

    // File operations
    void openTasksFromCsv();
    void saveTasksToCsv();
    void exportTasksToCsv();

    // Refresh dashboard
    void refreshTable();
    void updateStatistics();

    // Search
    void filterTasks(const QString &keyword);
};

#endif