#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "Month.h"
#include <QMainWindow>
#include <QTableWidget>
#include <QString>
#include <qboxlayout.h>
#include <qpushbutton.h>
#include "CalendarData.h"
#include "secondwindow.h"

#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QFile>
#include <QColor>
#include <QIcon>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    explicit MainWindow(CalendarData* sharedData, QWidget *parent = nullptr);
    void saveCalendar(const QString& filename);
    void loadCalendar(const QString& filename);
    ~MainWindow();

    QStringList months = {"January", "February", "March", "April", "May", "June",
                          "July", "August", "September", "October", "November", "December"};


private slots:
    void loadMonth();
    void openNoteWindow();
    void resetMonthCalendar();

private:

    int currentMonthIndex = 0;
    QPushButton* selectedNoteButton = nullptr;
    int selectedWeekRow = -1;
    int selectedCol = -1;
    int selectedNoteIndex = -1;

    Ui::MainWindow *ui;
    CalendarData* calendarData;
    QVBoxLayout* notesLayout;
    void populateCalendarTable(Month& month);
    void updateButtonState();
    void updateNotesDisplay(const Date& date);
    int getColumnForDay();

    void keyPressEvent(QKeyEvent* event);

    secondwindow *secondWindow = nullptr;

    void updateMonthLabel();

    void scrollMonthForward();

    void scrollMonthBack();

    void updateMonthView();


};
#endif // MAINWINDOW_H
