// Appointment.h
#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include <string>
#include <iostream>
#include "DateTime.h"

using namespace std;

class Appointment {
private:
    string appointmentId;
    string patientId;
    string doctorId;
    DateTime scheduledDate;
    string status;
    string notes;

public:
    Appointment(string appId = "", string pId = "", string dId = "",
                DateTime date = DateTime(), string stat = "Предстоящо", 
                string notes = "");

    // Getters
    string getAppointmentId() const { return appointmentId; }
    string getPatientId() const { return patientId; }
    string getDoctorId() const { return doctorId; }
    DateTime getScheduledDate() const { return scheduledDate; }
    string getStatus() const { return status; }
    string getNotes() const { return notes; }

    // Setters
    void setStatus(string newStatus) { status = newStatus; }
    void setNotes(string newNotes) { notes = newNotes; }
    void setScheduledDate(DateTime newDate) { scheduledDate = newDate; }

    // Display method
    void display() const;
};

#endif