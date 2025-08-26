#pragma once


#include "Date.h"
#include <vector>
#include <string>

using namespace std;

class Month {
public :
	
	string name;
	vector<Date> dates;

	Month(const string& name);

	void addDate(const Date& d);
	Date* getDate(int n);
    //const Date* getDate(int n) const;
	void print() const;
    vector<Date>& getDates();


};


