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

bool MainWindow::saveTask()//Writes the task to the text File
{
    string fileName = "all_Tasks.json";
    bool saved = taskStorage.saveTasks(taskListControl.getTasks(), fileName);
    if (saved == false)
    {
        QMessageBox::warning(this, "Error", "Unable to save tasks.");
        return false;
    }
    return true;

}
void MainWindow::viewTasks() //Bring the tasks into the visible pane
{
    const vector<Task>& tasks = taskListControl.getTasks();
    ui->taskListPane->clear();
    for (size_t i = 0; i < tasks.size(); i++)//Go through each task in the vector
    {
        QString title = QString::fromStdString(tasks[i].getTitle());  //Get the fields off each object
        QString priority = QString::fromStdString(tasks[i].getPriority()); 
        QString category = QString::fromStdString(tasks[i].getCategory());
        QString date = tasks[i].getDueDate().toString("MM/dd/yyyy");
        QString status = QString::fromStdString(tasks[i].getStatus());
        QString display = title.leftJustified(30, ' ') + priority.leftJustified(15, ' ') + category.leftJustified(15, ' ') + status.leftJustified(15, ' ') + date; //Display the fields as one item inthe pane
        ui->taskListPane->addItem(display);
    }

}
void MainWindow::loadTasks() // Loads the tasks in the file to the vector
{
    string fileName = "all_Tasks.json";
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
    QDate dueDate = ui->taskDueDateInput->date();
    vector<Task> previousTaskList = taskListControl.getTasks(); // have in case of issues with saving

    Task newTask(title.toStdString(), description.toStdString(), category.toStdString(), priority.toStdString(), dueDate); //Take all the inputs and add it as an object to the vector
    bool pass;
    if(editIndex == -1) //Conditions to decide whether to use edit or create task feature
    {
        pass = taskListControl.createTask(newTask);
    }
    else
    {
        pass = taskListControl.editTask(editIndex, newTask);
    }
    if(!pass) //If the title didn't pass the conditions meaning the function returned false
    {
        QMessageBox::warning(this, "Invalid Task", "Task must be between 1 to 28 characters");
        return;
    }
    editIndex = -1;

    if(!saveTask()) //Write the new task to the file and return if file wasn't able to save and undo any changes
    {
        taskListControl.setTasks(previousTaskList);
        QMessageBox::warning(this, "Error",  "Issue saving task");
        return;
    }
    viewTasks(); //Update the tasks pane
    QMessageBox::information(this, "Success", "Task has been saved"); //Confirmation that the task has been created
    ui->StackedWidget->setCurrentWidget(ui->HomePage);
}

void MainWindow::on_CreateTaskButton_clicked() // Home page button to go to task input page
{
    editIndex = -1;
    clearInputs();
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
    ui->taskDueDateInput->setDate(tasks[editIndex].getDueDate());

    ui->StackedWidget->setCurrentWidget(ui->TaskInputPage);
}
void MainWindow::on_RemoveTaskButton_clicked() //Removes a task
{
    if (TestItemSelected() == false) //Ensures a task was selected
    {
        return;
    }
    taskListControl.removeTask(editIndex); //Removes the function from the vector
    saveTask();                             //Saves the updated vector to the list
    viewTasks();                            //Displays the task list pane with the updated file
    ui->StackedWidget->setCurrentWidget(ui->HomePage); //Back to homepage
}

void MainWindow::on_TaskDetailsButton_clicked() //Displays the selected task information in a read only way
{
    const vector<Task>& tasks = taskListControl.getTasks();
    if (TestItemSelected() == false)  //Ensures a task was selected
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
void MainWindow::on_BackButton_clicked() //back button on task input page
{
    editIndex = -1;
    ui->StackedWidget->setCurrentWidget(ui->HomePage);
}
void MainWindow::on_BackButton_2_clicked() //Back button on the task details page
{
    clearInputs();
    editIndex = -1;
    ui->StackedWidget->setCurrentWidget(ui->HomePage);
}

bool MainWindow::TestItemSelected() //Test to ensure an Item is selected
{
    if (ui->taskListPane->selectedItems().isEmpty())
    {
        editIndex = -1;
        QMessageBox::warning(this, "Warning", "Select a task first.");
        return false;
    }
    editIndex = ui->taskListPane->row(ui->taskListPane->selectedItems().first()); //retrieves the selected task's index
    return true;
}

void MainWindow::clearInputs() // Clears data in boxes
{
    ui->taskNameInput->clear();
    ui->taskDescriptionInput->clear();
    ui->taskCategoryInput->setCurrentIndex(0);
    ui->TaskPriorityInput->setCurrentIndex(0);
    ui->taskDueDateInput->setDate(QDate::currentDate());
}


void MainWindow::on_SortTasks_activated()
{
    Sorting();
}









