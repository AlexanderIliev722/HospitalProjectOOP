#include "Person.h"

Person::Person(string id, string name, string phone)
    : id(id), name(name), phone(phone) {}

Person::~Person() {}

void Person::display() const {
    cout << "ID: " << id << " | Име: " << name << " | Телефон: " << phone << endl;
}
