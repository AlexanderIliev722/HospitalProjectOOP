#include "Patient.h"
#include <iostream>

using namespace std;

Patient::Patient(string id, string name, string phone, 
                string record, DateTime date)
    : Person(id, name, phone), medicalRecord(record), admissionDate(date) {}

void Patient::display() const {
    cout << "=== ПАЦИЕНТ ===" << endl;
    Person::display();
    cout << "История на пациент: " << medicalRecord << endl;
    cout << "Дата на поемане: " << admissionDate.toString() << endl;
}