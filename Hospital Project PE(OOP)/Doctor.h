// Doctor.h
#ifndef DOCTOR_H
#define DOCTOR_H

#include "Person.h"

class Doctor : public Person {
private:
    string specialization;
    int yearsExperience;

public:
    Doctor(string id = "", string name = "", string phone = "",
           string spec = "", int years = 0);

    // Getters
    string getSpecialization() const { return specialization; }
    int getYearsExperience() const { return yearsExperience; }

    // Setters
    void setSpecialization(string newSpec) { specialization = newSpec; }
    void setYearsExperience(int newYears) { yearsExperience = newYears; }

    // Virtual methods
    void display() const override;
    string getType() const override { return "Doctor"; }
};

#endif