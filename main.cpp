#include "mainwindow.h"
#include "test.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    runTests();
    MainWindow w;
    w.show();
    return QApplication::exec();
}
