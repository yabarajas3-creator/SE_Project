#include "taskstorage.h"
#include <fstream>

TaskStorage::TaskStorage() {}
bool TaskStorage::saveTasks(const vector<Task>& tasks, string fileName)
{
    fstream myFile;
    myFile.open(fileName, ios::out);  // Writing each field of the object into the file
    if (myFile.is_open())
    {
        for (size_t i = 0; i < tasks.size(); i++)
        {
            myFile << "Title: " << tasks[i].getTitle() << "\n";
            myFile << "Description: " << tasks[i].getDescription() << "\n";
            myFile << "Category: " << tasks[i].getCategory() << "\n";
            myFile << "Priority: " << tasks[i].getPriority() << "\n";
            myFile << "Due Date: " << tasks[i].getDueDate().toString("yyyy-MM-dd").toStdString() << "\n";
            myFile << "Status: " << tasks[i].getStatus() << "\n";
            myFile << "------------------------\n";
        }
        myFile.close();
        return true;
    }
    return false;
}
vector<Task> TaskStorage::loadTasks(string fileName)
{
    vector<Task> TSTasks;
    fstream myFile;
    myFile.open(fileName, ios::in);
    if (myFile.is_open())
    {
        string title, description, category, priority, status, date, separator;
        while (getline(myFile, title)) //While going through the entire file if it doesn't find any of the fields when it should, break it off.  It also reads in the data as it does this
        {
            if (!getline(myFile, description) ||
                !getline(myFile, category) ||
                !getline(myFile, priority) ||
                !getline(myFile, date) ||
                !getline(myFile, status) ||
                !getline(myFile, separator))
            {
                break;
            }
            title = title.substr(7); //Clean up the fields we just took in
            description = description.substr(13);
            category = category.substr(10);
            priority = priority.substr(10);
            date = date.substr(10);
            status = status.substr(8);

            QDate DD = QDate::fromString(QString::fromStdString(date), "yyyy-MM-dd"); //Translates our date string into a QDate
            Task loadedTask(title, description, category, priority, DD, status); //Combines the fields into a singular object
            TSTasks.push_back(loadedTask); //Adds the object into the vector

        }
    }
    return TSTasks;
}