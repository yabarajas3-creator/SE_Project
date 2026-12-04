#ifndef TASKSTORAGE_H
#define TASKSTORAGE_H
#include "task.h"
#include <vector>


class TaskStorage
{
public:
    TaskStorage();
    vector<Task> loadTasks(string fileName);
    bool saveTasks(const vector<Task>& tasks, string fileName);

};

#endif // TASKSTORAGE_H
