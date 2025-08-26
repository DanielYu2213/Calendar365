#include "Month.h"
#include <iostream>

using namespace std;

Month::Month(const string& n) : name(n) {}

void Month::addDate(const Date& d) {
	dates.push_back(d);
}

void Month::print() const {
    cout << "Month: " << name << endl;
	for (const Date& d : dates) {
		d.print();
	}
}

Date* Month::getDate(int day) {
	for (Date& d : dates) {
		if (d.day == day) {
			return &d;
		}
	}
	return nullptr;
}


vector<Date>& Month::getDates() {
    return dates;
}
