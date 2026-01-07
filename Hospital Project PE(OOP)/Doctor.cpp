#include "Doctor.h"
#include <iostream>

using namespace std;

Doctor::Doctor(string id, string name, string phone,
               string spec, int years)
    : Person(id, name, phone), specialization(spec), yearsExperience(years) {}

void Doctor::display() const {
    cout << "=== ЛЕКАР ===" << endl;
    Person::display();
    cout << "Специалност: " << specialization << endl;
    cout << "Опит (години): " << yearsExperience << endl;
}