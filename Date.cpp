#include "Date.h"
#include <iostream>
#include <sstream>

using namespace std;


Date::Date(int d, int m, int y, const string& dt) {
	this->day = d;
	this->month = m;
	this->year = y;
	this->dayType = dt;
		
}

int Date::getYear() const {
    return year;
}

int Date::getMonth() const {
    return month;
}

int Date::getDay() const {
    return day;
}

string Date::printWithNote() const {
    ostringstream oss;
    oss << day << "/" << month << "/" << year;
    for (string n : notes) {
        if (!notes.empty()) {
            oss << "\n" << " - " << n << endl;
        } else {
            oss << "\n" << " - " << endl;
        }
    }
    return oss.str();
}

string Date::print() const {
    ostringstream oss;
    oss << day << "/" << month << "/" << year;
    return oss.str();
}

void Date::addNote(const string& n, const QColor& c) {
    notes.push_back(n);
    noteColors.push_back(c);
}

void Date::addDNote(const string& n, const QColor& c) {
    dNotes.push_back(n);
    dNoteColors.push_back(c);
}

void Date::removeNote(int n) {
    notes.erase(notes.begin() + n);
}

void Date::removeDNote(int n) {
    dNotes.erase(notes.begin() + n);
}

void Date::removeColor(int n) {
    noteColors.erase(noteColors.begin() + n);
}

void Date::removeDColor(int n) {
    dNoteColors.erase(dNoteColors.begin() + n);
}

void Date::addEvent(const Event e) {
    events.push_back(e);
}


const string& Date::getDayOfWeek() const {
    return dayType;
}

const vector<string>& Date::getNote() const {
    return notes;
}

const vector<QColor>& Date::getNoteColor() const {
    return noteColors;
}

const int Date::getNoteSize() const {
    return notes.size();
}

const vector<string>& Date::getDNote() const {
    return dNotes;
}

const vector<QColor>& Date::getDNoteColor() const {
    return dNoteColors;
}

const int Date::getDNoteSize() const {
    return dNotes.size();
}

void Date::removeEventById(const QString& id) {
    events.erase(std::remove_if(events.begin(), events.end(),
                                [&](const Event& e) { return e.getEventId() == id.toStdString(); }),
                 events.end());
}

const vector<Event>& Date::getEvents() const {
    return events;
}

void Date::clearUserNotes() {
    notes.clear();        // Clear user notes
    noteColors.clear();   // Clear user note colors
}

void Date::clearUserEvents() {
    events.clear();        // Clear user notes
}
