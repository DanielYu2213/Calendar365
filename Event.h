#ifndef EVENT_H
#define EVENT_H


#include <qcolor.h>
#include <string>

using namespace std;

class Event
{
public:
    double startTime;
    double endTime;

    string eventName;

    string eventDesc;

    QColor eventColor;

    Event(string eventName, double startTime, double endTime, QColor eventColor);

    const string getEventName() const;

    const double getStartTime() const;

    const double getEndTime() const;

    QString eventId;

    QString getEventId() const;

    QColor getColor() const;
};

#endif // EVENT_H
