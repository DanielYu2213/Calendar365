#include "CalendarData.h"

using namespace std;

CalendarData::CalendarData() {
    vector<string> dayTypes = {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"};

    int monthDays[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    string monthNames[] = {"January", "February", "March", "April", "May",
                            "June", "July", "August", "September", "October", "November", "December"};

    int weekdays = 3;

    for (int m = 0; m < 12; ++m) {
        Month currentMonth(monthNames[m]);
        for (int d = 1; d <= monthDays[m]; ++d) {
            string input = dayTypes[weekdays];
            currentMonth.addDate(Date(d, m + 1, 2026, input));
            weekdays = (weekdays + 1) % 7;

        }

        months.push_back(currentMonth);
    }


    months[0].getDate(1)->addDNote("Happy new Year !", 0xFFFF00);
    months[0].getDate(26)->addDNote("Australia Day", 0xFFFF00);
    months[3].getDate(3)->addDNote("Good Friday", 0xFFFF00);
    months[3].getDate(4)->addDNote("Easter Saturday", 0xFFFF00);
    months[3].getDate(5)->addDNote("Easter Sunday", 0xFFFF00);
    months[3].getDate(6)->addDNote("Easter Monday", 0xFFFF00);
    months[3].getDate(15)->addDNote("Suki's Birthday", 0xFFC0CB);
    months[3].getDate(25)->addDNote("Anzac Day", 0xFFFF00);
    months[4].getDate(10)->addDNote("Mother's Day", 0xFFFF00);
    months[4].getDate(14)->addDNote("Daniel's birthday", 0xFFC0CB);
    months[8].getDate(6)->addDNote("Father's Day", 0xFFFF00);
    months[11].getDate(25)->addDNote("Christmas Day", 0xFFFF00);
    months[11].getDate(26)->addDNote("Boxing Day", 0xFFFF00);
    months[11].getDate(27)->addDNote("Boxing Day (substitute day)", 0xFFFF00);


}

vector<Month>& CalendarData::getMonths(){
    return months;
}

