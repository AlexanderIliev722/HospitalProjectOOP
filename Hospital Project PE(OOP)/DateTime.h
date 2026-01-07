// DateTime.h
#ifndef DATETIME_H
#define DATETIME_H

#include <string>
#include <sstream>
#include <iomanip>

using namespace std;

class DateTime {
private:
    int day, month, year, hour, minute;

public:
    DateTime(int d = 1, int m = 1, int y = 2024, int h = 0, int min = 0);
    
    string toString() const;
    bool isValid() const;
    
    // Getters
    int getDay() const { return day; }
    int getMonth() const { return month; }
    int getYear() const { return year; }
    int getHour() const { return hour; }
    int getMinute() const { return minute; }
};

#endif