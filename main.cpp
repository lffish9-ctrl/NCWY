#include "mainwindow.h"

#include <QApplication>
#include "CreateFilterWindow.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return QCoreApplication::exec();
}
