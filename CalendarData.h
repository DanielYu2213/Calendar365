#ifndef CALENDARDATA_H
#define CALENDARDATA_H

#include "Month.h"
#include <vector>

class CalendarData {

public :
    CalendarData();
    std::vector<Month>& getMonths();

private :
    std::vector<Month> months;
    void clearMonthData();

};

#endif // CALENDARDATA_H
