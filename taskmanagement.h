#ifndef TASKMANAGEMENT_H
#define TASKMANAGEMENT_H
#include "task.h"
#include <vector>

class SortingOption
{
public:
    virtual void sortTasks(vector<Task>& tasks) = 0;

};
class TitleSort : public SortingOption
{
public:
    void sortTasks(vector<Task>& tasks) override;
};
class DateSort : public SortingOption
{
public:
    void sortTasks(vector<Task>& tasks) override;
};
class PrioritySort : public SortingOption
{
public:
    void sortTasks(vector<Task>& tasks) override;
};

class TaskManagement
{
private:
    vector<Task> tasks;
public:
    TaskManagement();
    bool passTitle(const Task& task);
    bool createTask(Task newTask);
    bool removeTask(int index);
    bool editTask(int index, Task newTask);
    void intoSortTasks(SortingOption& selected);
    const vector<Task>& getTasks() const;
    void setTasks(vector<Task> TSTasks);


};

#endif // TASKMANAGEMENT_H
