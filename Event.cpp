#include "Event.h"
#include <QUuid>

Event::Event(string eventName, double startTime, double endTime, QColor eventColor)
    : eventName(eventName),
    startTime(startTime),
    endTime(endTime),
    eventColor(eventColor)
{
    eventId = QUuid::createUuid().toString();  // Automatically assign unique ID
}

const string Event::getEventName() const {
    return eventName;
}

const double Event::getStartTime() const {
    return startTime;
}

const double Event::getEndTime() const {
    return endTime;
}

QString Event::getEventId() const {
    return eventId;
}

QColor Event::getColor() const  {
    return eventColor;
}



