

#include "mainwindow.h"
#include "secondwindow.h"
#include <QApplication>
#include "CalendarData.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    a.setWindowIcon(QIcon(":/new/prefix1/resources/icons/iconnew.ico"));

    CalendarData* sharedCalendar = new CalendarData();

    MainWindow w(sharedCalendar);
    w.show();
    return a.exec();
}
