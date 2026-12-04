#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "task.h"
#include "taskmanagement.h"
#include "taskstorage.h"
#include <vector>
#include <QMainWindow>
using namespace std;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_CreateTaskButton_clicked();

    void on_TaskButton_clicked();

    void on_BackButton_clicked();
    void on_BackButton_2_clicked();

    void on_EditButton_clicked();
    void on_RemoveTaskButton_clicked();
    void on_TaskDetailsButton_clicked();
    void on_SortTasks_activated();

private:
    Ui::MainWindow *ui;
    TaskManagement taskListControl;
    TaskStorage taskStorage;

    int editIndex = -1;
    void Create(Task);
    void Edit(Task);
    void Sorting();
    void RemoveFunction();

    void loadTasks();
    void viewTasks();
    void saveTask();
    bool TestItemSelected();
};
#endif // MAINWINDOW_H
