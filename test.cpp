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
    string title (28, 'T');
    Task task(title, "chore chore", "Personal", "Low", QDate(2026, 12, 8), "Upcoming");
    assert(manager.createTask(task) == true);
    assert(manager.getTasks().size() == 1);
}

void TestCaseCreateEmptyTitle()
{
    TaskManagement manager;
    Task task("", "chore chore", "Personal", "Low", QDate(2026, 12, 8), "Upcoming");
    assert(manager.createTask(task) == false);
    assert(manager.getTasks().empty());
}
void TestCaseCreateOverLimitTitle()
{
    TaskManagement manager;
    string title(29, 'T');
    Task task(title, "chore chore", "Personal", "Low", QDate(2026, 12, 8), "Upcoming");
    assert(manager.createTask(task) == false);
    assert(manager.getTasks().empty());
}

void TestCaseRemoveNormalTask()
{
    TaskManagement manager;
    Task task("Chore", "chore chore", "Personal", "Low", QDate(2026, 12, 8), "Upcoming");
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
    Task task1("Clean", " ", "Personal", "High", QDate(2026, 12,5), "Upcoming");
    Task task2("Broom", " ", "Personal", "Low", QDate(2026, 12,5), "Upcoming");
    Task task3("Aye", " ", "School", "Low", QDate(2026, 12,5), "Upcoming");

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
    Task task1("Clean", " ", "Personal", "Medium", QDate(2026, 12,5), "Upcoming");
    Task task2("Broom", " ", "Personal", "Low", QDate(2026, 12,5), "Upcoming");
    Task task3("Aye", " ", "School", "High", QDate(2026, 12,5), "Upcoming");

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
    Task task1("Clean", " ", "Personal", "High", QDate(2026, 12,5), "Upcoming");
    Task task2("Broom", " ", "Personal", "Low", QDate(2026, 12,4), "Upcoming");
    Task task3("Aye", " ", "School", "Low", QDate(2026, 12,6), "Upcoming");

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
void TestCaseEmptySort()
{
    TaskManagement manager;
    TitleSort select1;
    manager.intoSortTasks(select1);
    assert(manager.getTasks().empty());
    PrioritySort select2;
    manager.intoSortTasks(select2);
    assert(manager.getTasks().empty());
    DateSort select3;
    manager.intoSortTasks(select3);
    assert(manager.getTasks().empty());

}

void TestCaseSaveAndLoad()
{
    TaskManagement manager;
    TaskStorage storage;
    vector<Task> loadedTasks {};
    Task task1("Clean", " ", "Personal", "High", QDate(2026, 12,5), "Upcoming");
    manager.createTask(task1);
    assert(storage.saveTasks(manager.getTasks(), "testSave.txt") == true);
    manager.removeTask(0);
    assert(manager.getTasks().empty());

    loadedTasks = storage.loadTasks("testSave.txt");

    manager.setTasks(loadedTasks);
    QFile::remove("testSave.txt");
    assert(manager.getTasks().size() == 1);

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
