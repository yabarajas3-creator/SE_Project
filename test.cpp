#include "taskmanagement.h"
#include "task.h"
#include "taskstorage.h"
#include <vector>
#include <cassert>
#include <iostream>
#include <QFile>
using namespace std;
void TestCaseCreateNormalTask()
{
    TaskManagement manager;
    string title (28, 't');
    string capitalizedTitle = "T" + string(27, 't');
    Task task(title, "chore chore", "Personal", "Low", QDate(2026, 12, 8));
    assert(manager.createTask(task) == true);
    assert(manager.getTasks().size() == 1);
    assert(manager.getTasks()[0].getTitle() == capitalizedTitle);
}

void TestCaseCreateEmptyTitle()
{
    TaskManagement manager;
    Task task("", "chore chore", "Personal", "Low", QDate(2026, 12, 8));
    assert(manager.createTask(task) == false);
    assert(manager.getTasks().empty());
}
void TestCaseCreateOverLimitTitle()
{
    TaskManagement manager;
    string title(29, 'T');
    Task task(title, "chore chore", "Personal", "Low", QDate(2026, 12, 8));
    assert(manager.createTask(task) == false);
    assert(manager.getTasks().empty());
}

void TestCaseRemoveNormalTask()
{
    TaskManagement manager;
    Task task("Chore", "chore chore", "Personal", "Low", QDate(2026, 12, 8));
    assert(manager.createTask(task) == true);
    assert(manager.getTasks().size() == 1);

    assert(manager.removeTask(0) == true);
    assert(manager.getTasks().empty());
}


void TestCaseRemoveFromEmptyTask()
{
    TaskManagement manager;
    assert(manager.removeTask(0) == false);
    assert(manager.getTasks().empty());
}

void TestCaseSortTitle()
{
    TaskManagement manager;
    Task task1("Clean", " ", "Personal", "High", QDate(2026, 12,5));
    Task task2("Broom", " ", "Personal", "Low", QDate(2026, 12,5));
    Task task3("Aye", " ", "School", "Low", QDate(2026, 12,5));

    manager.createTask(task1);
    manager.createTask(task2);
    manager.createTask(task3);

    TitleSort selected;
    manager.intoSortTasks(selected);

    assert(manager.getTasks().size() == 3);
    assert(manager.getTasks()[0].getTitle() == "Aye");
    assert(manager.getTasks()[1].getTitle() == "Broom");
    assert(manager.getTasks()[2].getTitle() == "Clean");
}
void TestCaseSortPrioritySort()
{
    TaskManagement manager;
    Task task1("Clean", " ", "Personal", "Medium", QDate(2026, 12,5));
    Task task2("Broom", " ", "Personal", "Low", QDate(2026, 12,5));
    Task task3("Aye", " ", "School", "High", QDate(2026, 12,5));

    manager.createTask(task1);
    manager.createTask(task2);
    manager.createTask(task3);

    PrioritySort selected;
    manager.intoSortTasks(selected);

    assert(manager.getTasks().size() == 3);
    assert(manager.getTasks()[0].getPriority() == "High");
    assert(manager.getTasks()[1].getPriority() == "Medium");
    assert(manager.getTasks()[2].getPriority() == "Low");
}
void TestCaseDateSort()
{
    TaskManagement manager;
    Task task1("Clean", " ", "Personal", "High", QDate(2026, 12,5));
    Task task2("Broom", " ", "Personal", "Low", QDate(2026, 12,4));
    Task task3("Aye", " ", "School", "Low", QDate(2026, 12,6));

    manager.createTask(task1);
    manager.createTask(task2);
    manager.createTask(task3);

    DateSort selected;
    manager.intoSortTasks(selected);

    assert(manager.getTasks().size() == 3);
    assert(manager.getTasks()[0].getDueDate() == QDate(2026, 12, 4));
    assert(manager.getTasks()[1].getDueDate() == QDate(2026, 12, 5));
    assert(manager.getTasks()[2].getDueDate() == QDate(2026, 12, 6));
}

void TestCaseSaveAndLoad()
{
    TaskStorage storage;
    vector<Task> loadedTasks {};
    vector<Task> tasks{};
    Task task1("Clean", "Clean\n Room\n Before\n ", "Personal", "High", QDate(2026, 12,5));
    tasks.push_back(task1);

    bool save = storage.saveTasks(tasks, "testSave.JSON"); //Save tasks to file and assert that it went through
    assert(save == true);

    loadedTasks = storage.loadTasks("testsave.JSON"); //load tasks into new vector
    QFile::remove("testSave.JSON"); //erase the file for future runs

    assert(loadedTasks[0].getTitle() == task1.getTitle());
    assert(loadedTasks[0].getDescription() == task1.getDescription()); //test whether variables in new vector match task1 without issues
    assert(loadedTasks[0].getCategory() == task1.getCategory());
    assert(loadedTasks[0].getPriority() == task1.getPriority());
    assert(loadedTasks[0].getDueDate() == task1.getDueDate());

}
void runTests()
{
    TestCaseCreateNormalTask();
    cout << "\nAttempt to create a task: Pass";
    TestCaseCreateEmptyTitle();
    cout << "\nAttempt to create empty title task: Pass";
    TestCaseCreateOverLimitTitle();
    cout << "\nAttempt to create title over title limit: Pass";
    TestCaseRemoveNormalTask();
    cout << "\nAttempt to remove a task: Pass";
    TestCaseRemoveFromEmptyTask();
    cout << "\nAttempt to remove from empty vector: Pass";
    TestCaseSortTitle();
    cout << "\nAttempt to sort tasks by title: Pass";
    TestCaseSortPrioritySort();
    cout << "\nAttempt to sort tasks by priority: Pass";
    TestCaseDateSort();
    cout << "\nAttempt to sort tasks by date: Pass";
    TestCaseEmptySort();
    cout << "\nAttempt to sort tasks from empty vector: Pass";
    TestCaseSaveAndLoad();
    cout << "\nAttempt to save/load tasks to/from a file: Pass";
    cout << "\nTests have Passed";
}
