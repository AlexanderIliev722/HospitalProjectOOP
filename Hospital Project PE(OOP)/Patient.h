// Patient.h
#ifndef PATIENT_H
#define PATIENT_H

#include "Person.h"
#include "DateTime.h"

class Patient : public Person {
private:
    string medicalRecord;
    DateTime admissionDate;

public:
    Patient(string id = "", string name = "", string phone = "", 
            string record = "", DateTime date = DateTime());

    // Getters
    string getMedicalRecord() const { return medicalRecord; }
    DateTime getAdmissionDate() const { return admissionDate; }

    // Setters
    void setMedicalRecord(string newRecord) { medicalRecord = newRecord; }
    void setAdmissionDate(DateTime newDate) { admissionDate = newDate; }

    // Virtual methods
    void display() const override;
    string getType() const override { return "Patient"; }
};

#endif