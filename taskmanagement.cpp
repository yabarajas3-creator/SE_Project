#include "taskmanagement.h"
#include <algorithm>



TaskManagement::TaskManagement() {}

bool TaskManagement::passTitle(const Task& task)
{
    QString title = QString::fromStdString(task.getTitle());
    if (title.trimmed().isEmpty())
    {
        return false;
    }
    else if (title.length() > 28)
    {
        return false;
    }
    return true;


}
bool TaskManagement::createTask(Task newTask)
{
    if(!passTitle(newTask))
    {
        return false;
    }
    tasks.push_back(newTask);
    return true;
}

bool TaskManagement::removeTask(int Index)
{
    if(Index < 0 || Index >= tasks.size())
    {
        return false;
    }
    tasks.erase(tasks.begin() + Index);
    return true;
}

bool TaskManagement::editTask(int index, Task newTask)
{
    if(!passTitle(newTask))
    {
        return false;
    }
    else if (index < 0 || index >= tasks.size())
    {
        return false;
    }
    tasks[index] = newTask;
    return true;

}

bool compareTitles(Task &a,Task &b) //Extracts two titles fromn two objects and compares them to plug into the sorting algorithm
{
    return a.getTitle() < b.getTitle();
}
bool compareDueDate(Task &a,Task &b)
{
    return a.getDueDate() < b.getDueDate();
}
int priorityTranslation(string priority)
{
    if (priority == "High")
    {
        return 3;
    }
    else if (priority == "Medium")
    {
        return 2;
    }
    else if (priority == "Low")
    {
        return 1;
    }
    return 0;

}
bool comparePriority(Task &a, Task &b)
{
    return priorityTranslation(a.getPriority()) > priorityTranslation(b.getPriority());

}

void TitleSort::sortTasks(vector<Task>& tasks) //using the sort function and passing in my own function for sort to use to compare two titles
{
    sort(tasks.begin(), tasks.end(), compareTitles);
}
void DateSort::sortTasks(vector<Task>& tasks)
{
    sort(tasks.begin(), tasks.end(), compareDueDate);
}
void PrioritySort::sortTasks(vector<Task>& tasks)
{
    sort(tasks.begin(), tasks.end(), comparePriority);
}

void TaskManagement::intoSortTasks(SortingOption& selection) //passes the task vector in the Task Management class into the sortTasks
{
    selection.sortTasks(tasks);
}

const vector<Task>& TaskManagement::getTasks() const
{
    return tasks;
}
void TaskManagement::setTasks(vector<Task> TSTasks)
{
    tasks = TSTasks;
}