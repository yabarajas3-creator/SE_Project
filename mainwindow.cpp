#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "task.h"
#include <QDate>
#include <QMessageBox>
#include <QFont>
#include "taskmanagement.h"
#include <cassert>
using namespace std;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->taskListPane->setFont(QFont("Consolas", 10));
    ui->taskListPane->setSpacing(5);
    loadTasks();
    viewTasks();
    ui->StackedWidget->setCurrentWidget(ui->HomePage);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::saveTask()//Writes the task to the text File
{
    string fileName = "all_Tasks.txt";
    bool saved = taskStorage.saveTasks(taskListControl.getTasks(), fileName);
    if (saved == false)
    {
        QMessageBox::warning(this, "Error", "Unable to save tasks.");
    }

}
void MainWindow::viewTasks() //Bring the tasks into the visible pane
{
    const vector<Task>& tasks = taskListControl.getTasks();
    ui->taskListPane->clear();
    for (size_t i = 0; i < tasks.size(); i++)//Go through each task in the vector
    {
        QString title = QString::fromStdString(tasks[i].getTitle());  //Get the fields off each object
        QString priority = QString::fromStdString(tasks[i].getPriority());
        QString status = QString::fromStdString(tasks[i].getStatus());
        QString category = QString::fromStdString(tasks[i].getCategory());
        QString date = tasks[i].getDueDate().toString("MM/dd/yyyy");
        QString display = title.leftJustified(30, ' ') + priority.leftJustified(15, ' ') + category.leftJustified(15, ' ') + status.leftJustified(15, ' ') + date; //Display the fields as one item inthe pane
        ui->taskListPane->addItem(display);
    }

}
void MainWindow::loadTasks() // Loads the tasks in the file to the vector
{
    string fileName = "all_Tasks.txt";
    vector<Task> loadedTasks = taskStorage.loadTasks(fileName);
    taskListControl.setTasks(loadedTasks);

}


void MainWindow::Sorting() //Based on the combo box selection call the sorting method
{
    int selection = ui->SortTasks->currentIndex(); //Selected option from combo box
    if(selection == 1)
    {
        TitleSort selected;
        taskListControl.intoSortTasks(selected);
    }
    else if (selection == 2)
    {
        DateSort selected;
        taskListControl.intoSortTasks(selected);

    }
    else if (selection == 3)
    {
        PrioritySort selected;
        taskListControl.intoSortTasks(selected);

    }
    viewTasks();

}

void MainWindow::on_TaskButton_clicked()//Saves the inputs on the Create Task Page
{
    QString title = ui->taskNameInput->text(); //Takes the inputs on the graphical page and converts it to something we can use
    QString description = ui->taskDescriptionInput->toPlainText();
    QString category = ui->taskCategoryInput->currentText();
    QString priority = ui->TaskPriorityInput->currentText();
    QString status = ui->taskStatusInput->currentText();
    QDate dueDate = ui->taskDueDateInput->date();

    Task newTask(title.toStdString(), description.toStdString(), category.toStdString(), priority.toStdString(), dueDate, status.toStdString()); //Take all the inputs and add it as an object to the vector
    if(!taskListControl.createTask(newTask)) //Makes Sure the Title page is filled
    {
        QMessageBox::warning(this, "Invalid Task", "Task must be between 1 to 28 characters");
        return;
    }

    saveTask(); //Write the new task to the file
    viewTasks(); //Update the tasks pane
    QMessageBox::information(this, "Success", "Task has been saved"); //Confirmation that the task has been created
    ui->StackedWidget->setCurrentWidget(ui->HomePage);
}


void MainWindow::on_CreateTaskButton_clicked() // Home page button to go back
{
    ui->taskNameInput->clear();
    ui->taskDescriptionInput->clear();
    ui->taskCategoryInput->setCurrentIndex(0);
    ui->TaskPriorityInput->setCurrentIndex(0);
    ui->taskStatusInput->setCurrentIndex(0);
    ui->taskDueDateInput->setDate(QDate::currentDate());
    ui->StackedWidget->setCurrentWidget(ui->TaskInputPage);
}



void MainWindow::on_EditButton_clicked() //Home page edit button to go to task page
{
    if (TestItemSelected() == false)
    {
        return;
    }
    const vector<Task>& tasks = taskListControl.getTasks();

    ui->taskNameInput->setText(QString::fromStdString(tasks[editIndex].getTitle()));
    ui->taskDescriptionInput->setPlainText(QString::fromStdString(tasks[editIndex].getDescription()));
    ui->taskCategoryInput->setCurrentText(QString::fromStdString(tasks[editIndex].getCategory()));
    ui->TaskPriorityInput->setCurrentText(QString::fromStdString(tasks[editIndex].getPriority()));
    ui->taskStatusInput->setCurrentText(QString::fromStdString(tasks[editIndex].getStatus()));
    ui->taskDueDateInput->setDate(tasks[editIndex].getDueDate());
    RemoveFunction();

    ui->StackedWidget->setCurrentWidget(ui->TaskInputPage);
}
void MainWindow::on_RemoveTaskButton_clicked()
{
    RemoveFunction();
}
void MainWindow::RemoveFunction()
{
    if (TestItemSelected() == false)
    {
        return;
    }
    taskListControl.removeTask(editIndex);
    saveTask();
    viewTasks();
    ui->StackedWidget->setCurrentWidget(ui->HomePage);
}
void MainWindow::on_TaskDetailsButton_clicked()
{
    const vector<Task>& tasks = taskListControl.getTasks();
    if (TestItemSelected() == false)
    {
        return;
    }
    editIndex = ui->taskListPane->currentRow();
    ui->selectedTaskTitle->setText(QString::fromStdString(tasks[editIndex].getTitle()));
    ui->selectedTaskDescription->setPlainText(QString::fromStdString(tasks[editIndex].getDescription()));
    ui->selectedTaskCategory->setText(QString::fromStdString(tasks[editIndex].getCategory()));
    ui->selectedTaskPriority->setText(QString::fromStdString(tasks[editIndex].getPriority()));
    ui->selectedTaskStatus->setText(QString::fromStdString(tasks[editIndex].getStatus()));
    ui->selectedTaskDate->setText(tasks[editIndex].getDueDate().toString("MM/dd/yyyy"));
    ui->StackedWidget->setCurrentWidget(ui->TaskDetailsPage);
}
void MainWindow::on_BackButton_clicked()
{
    ui->StackedWidget->setCurrentWidget(ui->HomePage);

}
void MainWindow::on_BackButton_2_clicked()
{

    ui->taskNameInput->clear();
    ui->taskDescriptionInput->clear();
    ui->taskCategoryInput->setCurrentIndex(0);
    ui->TaskPriorityInput->setCurrentIndex(0);
    ui->taskStatusInput->setCurrentIndex(0);
    ui->taskDueDateInput->setDate(QDate::currentDate());

    ui->StackedWidget->setCurrentWidget(ui->TaskDetailsPage);
}

bool MainWindow::TestItemSelected()
{
    if (ui->taskListPane->selectedItems().isEmpty())
    {
        editIndex = -1;
        QMessageBox::warning(this, "Warning", "Select a task first.");
        return false;
    }
    editIndex = ui->taskListPane->row(ui->taskListPane->selectedItems().first());
    return true;
}




void MainWindow::on_SortTasks_activated()
{
    Sorting();
}









