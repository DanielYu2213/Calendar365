#ifndef SECONDWINDOW_H
#define SECONDWINDOW_H

#include "Month.h"
#include <QMainWindow>
#include <qlabel.h>
#include <qpushbutton.h>
#include "CalendarData.h"
#include "Event.h"

class MainWindow;

namespace Ui {
class secondwindow;
}

class secondwindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit secondwindow(QWidget *parent = nullptr);
    explicit secondwindow(CalendarData* shareData, QWidget *parent = nullptr);
    ~secondwindow();

    CalendarData* calendarData;
    void populateTimeTable(std::vector<Month>& month);
    void scrollWeekForward();
    void scrollWeekBack();
    void disableColumn(int colIndex);

    void updateWeekLabel();

    void updateButtonState();
    std::vector<Date*> flattenDates(std::vector<Month>& months);

    std::vector<Date*> allDates;

    void openNoteWindow();

    void keyPressEvent(QKeyEvent* event);

    void jumpToDate(const QDate& targetDate);

    void resetWeekCalendar();

    void saveCalendar(const QString& filename);
    void loadCalendar(const QString& filename);


private:

    QPushButton* selectedNoteButton = nullptr;

    QLabel* selectedLabel = nullptr;
    QString selectedEventId;
    int selectedDayIndex = -1;

    std::map<int, std::vector<std::vector<Event>>> dayColumnEventMap; // key = dayIndex (0 = Mon, etc.), value = vector of events
    std::map<int, int> dayColumnWidthMap; // how many subcolumns does day X have

    Ui::secondwindow *ui;

    int currentWeekStartColumn = 0;

    MainWindow* mainWindow = nullptr;
};

#endif // SECONDWINDOW_H
