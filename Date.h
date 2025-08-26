

#ifndef DATE_H
#define DATE_H

#include "Event.h"
#include <string>
#include <vector>

using namespace std;

class Date
{
public:

	int day, month, year;
	string dayType;
	string note;
    vector<string> notes;
    vector<string> dNotes;
    vector<QColor> noteColors;
    vector<QColor> dNoteColors;
    vector<Event> events;

    Date(int d, int m, int y, const string& dt = "");

    string printWithNote() const;

    string print() const;

    void addNote(const string& n, const QColor &c);

    void addDNote(const string& n, const QColor &c);

    void addEvent(const Event e);

    void removeNote(int n);

    void removeDNote(int n);

    void clearNotes();

    void removeColor(int n);

    void removeDColor(int n);

    const string& getDayOfWeek() const;

    const vector<string>& getNote() const;

    const vector<QColor>& getNoteColor() const;

    const int getNoteSize() const;

    const vector<string>& getDNote() const;

    const vector<QColor>& getDNoteColor() const;

    const int getDNoteSize() const;

    void removeEventById(const QString& id);

    const vector<Event>& getEvents() const;

    int getYear() const;

    int getMonth() const;

    int getDay() const;

    void clearUserNotes();

    void clearUserEvents();
};

#endif

