#include "DateTime.h"

DateTime::DateTime(int d, int m, int y, int h, int min)
    : day(d), month(m), year(y), hour(h), minute(min) {}

string DateTime::toString() const {
    stringstream ss;
    // setfill('0') -> "Ако числото е късо, запълни празното място с нули"
    // setw(2)      -> "Числото трябва да е поне 2 символа широко"
    ss << setfill('0') << setw(2) << day << "." 
       << setw(2) << month << "." << year << " "
       << setw(2) << hour << ":" << setw(2) << minute;
    return ss.str();
}//Например:Без форматиране: 9:5 (изглежда грозно и непрофесионално).
//С setw(2) и setfill('0'): 09:05 (професионален формат за часовник).



bool DateTime::isValid() const {
    return day >= 1 && day <= 31 && month >= 1 && month <= 12 
           && year >= 2000 && hour >= 0 && hour <= 23 
           && minute >= 0 && minute <= 59;
} //гарантира се, че никой не може да въведе "35-ти месец" или час "25:70".
//няма проверка за високосна година - може да се подобри