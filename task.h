#ifndef TASK_H
#define TASK_H
#include <QDate>
#include <string>
#include <cctype>
using namespace std;

class Task {
private:
    string title;
    string description;
    string category;
    string priority;
    QDate dueDate;
    string status;

public:
    Task(string t, string d, string c, string p, QDate dd)
        : title(t), description(d), category(c), priority(p), dueDate(dd) {
        if(!title.empty())
        {
            title[0] = toupper(static_cast<unsigned char>(title[0]));
        }
    }
    string getTitle() const {
        return title;
    }
    string getDescription() const {
        return description;
    }
    string getCategory() const {
        return category;
    }
    string getPriority() const {
        return priority;
    }
    QDate getDueDate() const {
        return dueDate;
    }
    string getStatus() const
    {
        if(dueDate > QDate::currentDate())
        {
            return "Upcoming";
        }
        if(dueDate < QDate::currentDate())
        {
            return "Overdue";
        }
        if(dueDate == QDate::currentDate())
        {
            return "Due today";
        }
    }
};

#endif // TASK_H
