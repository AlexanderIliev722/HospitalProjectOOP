// HospitalManagementSystem.h
#ifndef HOSPITAL_MANAGEMENT_SYSTEM_H
#define HOSPITAL_MANAGEMENT_SYSTEM_H

#include <vector>
#include <memory>
#include <string>
#include <algorithm>
#include "Patient.h"
#include "Doctor.h"
#include "Appointment.h"

using namespace std;

class HospitalManagementSystem {
private:
    vector<shared_ptr<Patient>> patients;
    vector<shared_ptr<Doctor>> doctors;
    vector<Appointment> appointments;

    // Helper methods
    bool isUniquePatientId(const string& id) const;
    bool isUniqueDoctorId(const string& id) const;

public:
    // Patients
    bool addPatient(string id, string name, string phone, string record, DateTime date);
    bool deletePatient(string id);
    shared_ptr<Patient> findPatient(string id) const;
    void displayAllPatients() const;

    // Doctors
    bool addDoctor(string id, string name, string phone, string spec, int years);
    bool deleteDoctor(string id);
    shared_ptr<Doctor> findDoctor(string id) const;
    void displayAllDoctors() const;

    // Appointments
    bool addAppointment(string appId, string patientId, string doctorId,
                        DateTime date, string notes = "");
    bool deleteAppointment(string appId);
    Appointment* findAppointment(string appId);
    void displayAllAppointments() const;

    // Search and filter
    void searchPatientByName(string name) const;
    void searchDoctorBySpecialization(string spec) const;
    void getAppointmentsByPatient(string patientId) const;

    // Data persistence
    void saveToFile(const string& filename);

    void clearFile(const string &filename);

    void loadDemoData();

    // Statistics
    void getStatistics() const;
};

#endif