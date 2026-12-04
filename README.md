# SE_Project
This is the task organizer application by Yahshua Barajas.  This software is meant to display, create, organize and manage tasks that a person has from work, school, or personal.  I used QT creator for assembling my code and creating a gui. 

Prerequisites
In order to run this application the following software is required:
Qt Creator
Qt 6.12.0 with Qt Widgets support
MinGW 64-bit C++ compiler
Git (for downloading the repository)

Install Qt Creator and the required Qt and MinGW components.
Clone the GitHub repository using the following command:
git clone https://github.com/yabarajas3-creator/SE_Project.git
Open Qt Creator.
Select File > Open File or Project.
Navigate to the downloaded repository and open SE_sprint1.pro.
Select the Desktop Qt 6.12.0 MinGW 64-bit kit and configure the project.

Running the Application
Open the project in Qt Creator.
Click the green Run button to build and launch the application.
The application will open on the Home Page and display any previously saved tasks.

Configuration
Tasks are saved locally on a text file named all_tasks.txt, located in the application's working directory. The file is created when a task is first saved if it does not already exist.

Run through guide
In this version of the project you start at a home page that shows a list of tasks currently saved.  This home page also displays a button you can press called create task.  
Upon pressing it you are taken to a page allowing you to create a task.  You are prompted to input a task title, description, category, priority level, status, and due date.  
There is also a back button in case you want to return from the page.  Once those fields have been filled at the bottom there is a create task button that saves your inputs as all a part of one task.  
Once pressed, you are brought back to the homepage with an updated list of your tasks. On the home page there is also a task details button.  In order to use it you must select a task in the task pane and then hit the button.
You will then be taken to a task details page. The task details page displays all the task's information information in read only text boxes along with a back, edit, and remove button.  
The back button allows you to return to the home page.
The edit button allows you to change and add to your current task.  You can save your edits with the create task button. Your tasklist will show your edited task and changes will be saved to your file.
The remove button allows you to remove that task and send you back to the home page.  Your tasklist will show your edited task and changes will be saved to your file.
There is also a sorting function on the homepage.  You can select which sorting function you like allowing you to sort by title from a to z, priority from high to low, and date from soonest to latest. Upon selection the task pane shows the sorted list of tasks.

Running Automated Tests
The automated test cases are written in C++ file test.cpp using assertions. No additional software or dependencies are required. Each successful test displays a passing message in the output. The tests can also be executed by pressing the Run button in Qt Creator and viewing the Application Output window. The automated tests cover task title validation, task removal, sorting by title, priority and due date, sorting an empty vector, and saving and loading task information.

Known Limitations
Task information is stored in a local file rather than a database.  