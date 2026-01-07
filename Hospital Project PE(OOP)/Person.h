// Person.h
#ifndef PERSON_H
#define PERSON_H

#include <string>
#include <iostream>

using namespace std;

class Person {
protected:
    string id;
    string name;
    string phone;

public:
    Person(string id = "", string name = "", string phone = "");
    virtual ~Person();

    // Getters
    string getId() const { return id; }
    string getName() const { return name; }
    string getPhone() const { return phone; }

    // Setters
    void setPhone(string newPhone) { phone = newPhone; }
    void setId(string newId) { id = newId; }
    void setName(string newName) { name = newName; }

    // Virtual methods
    virtual void display() const;
    virtual string getType() const = 0; //pure virtual function
};

#endif