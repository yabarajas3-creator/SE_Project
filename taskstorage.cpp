#include "taskstorage.h"
#include <fstream>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QSaveFile>

TaskStorage::TaskStorage() {}
bool TaskStorage::saveTasks(const vector<Task>& tasks, string fileName)
{
    QJsonArray tasksSaved;
    ofstream myFile(fileName, ios::out);
    if(myFile.is_open())
    {
        for (size_t i = 0; i < tasks.size(); i++)
        {
            QJsonObject task
            {
                {"Title", QString::fromStdString(tasks[i].getTitle())},
                {"Description", QString::fromStdString(tasks[i].getDescription())},
                {"Category", QString::fromStdString(tasks[i].getCategory())},
                {"Priority", QString::fromStdString(tasks[i].getPriority())},
                {"Due Date", tasks[i].getDueDate().toString("yyyy-MM-dd")}
            };
            tasksSaved.append(task);
        }
        QJsonDocument document(tasksSaved);
        myFile << document.toJson().toStdString();
        myFile.close();
        return !myFile.fail();
    }
    return false;
}
vector<Task> TaskStorage::loadTasks(string fileName) //Loads the tasks from the JSON file
{
    vector<Task> TSTasks;
    fstream myFile;
    myFile.open(fileName, ios::in); //open the file
    if (myFile.is_open())
    {
        string line, fileContents;
        while (getline(myFile, line)) //Read in the entire file into a string
        {
            fileContents += line + "\n";
        }
        myFile.close();
        QByteArray data = QByteArray::fromStdString(fileContents); //Take that string and convert it to QByteArray
        QJsonDocument document = QJsonDocument::fromJson(data); //use the fromJson to put our data into a json document to extract the contents cleanly
        QJsonArray tasksSaved = document.array(); //create the array containing all of the tasks
        if (document.isNull() || !document.isArray())
        {
            return TSTasks;
        }
        for (int i = 0; i < tasksSaved.size(); i++) //Now can extract each object and pass it into our vector
        {
            QJsonObject task = tasksSaved[i].toObject();
            string title = task["Title"].toString().toStdString();
            string description = task["Description"].toString().toStdString();
            string category = task["Category"].toString().toStdString();
            string priority = task["Priority"].toString().toStdString();
            QDate dueDate = QDate::fromString(task["Due Date"].toString(), "yyyy-MM-dd");
            Task newTask(title, description, category, priority, dueDate);
            TSTasks.push_back(newTask);
        }
    }
    return TSTasks;
}