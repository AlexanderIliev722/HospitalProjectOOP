#include "Appointment.h"

Appointment::Appointment(string appId, string pId, string dId,
                        DateTime date, string stat, string notes)
    : appointmentId(appId), patientId(pId), doctorId(dId),
      scheduledDate(date), status(stat), notes(notes) {}

void Appointment::display() const {
    cout << "\n--- Запазен час ---" << endl;
    cout << "ID час: " << appointmentId << endl;
    cout << "Пациент ID: " << patientId << endl;
    cout << "Лекар ID: " << doctorId << endl;
    cout << "Дата: " << scheduledDate.toString() << endl;
    cout << "Статус: " << status << endl;
    cout << "Бележки: " << notes << endl;
}