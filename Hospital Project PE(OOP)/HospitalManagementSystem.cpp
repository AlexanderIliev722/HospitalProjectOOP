#include "HospitalManagementSystem.h"
#include <iostream>
#include <fstream>

using namespace std;

// Helper methods
bool HospitalManagementSystem::isUniquePatientId(const string& id) const {
    return find_if(patients.begin(), patients.end(),
                  [&id](const shared_ptr<Patient>& p) { return p->getId() == id; })
           == patients.end();
}

bool HospitalManagementSystem::isUniqueDoctorId(const string& id) const {
    return find_if(doctors.begin(), doctors.end(),
                  [&id](const shared_ptr<Doctor>& d) { return d->getId() == id; })
           == doctors.end();
}

// ==================== PATIENTS ====================
bool HospitalManagementSystem::addPatient(string id, string name, string phone, 
                                          string record, DateTime date) {
    if (!isUniquePatientId(id)) {
        cout << "Грешка: Пациент с ID " << id << " вече съществува!" << endl;
        return false;
    }
    patients.push_back(make_shared<Patient>(id, name, phone, record, date));
    cout << "Пациента е успешно добавен!" << endl;
    return true;
}

bool HospitalManagementSystem::deletePatient(string id) {
    auto it = find_if(patients.begin(), patients.end(),
                     [&id](const shared_ptr<Patient>& p) { return p->getId() == id; });
    if (it != patients.end()) {
        patients.erase(it);
        cout << " Пациента е успешно изтрит!" << endl;
        return true;
    }
    cout << "Грешка: Пациент не е намерен!" << endl;
    return false;
}

shared_ptr<Patient> HospitalManagementSystem::findPatient(string id) const {
    auto it = find_if(patients.begin(), patients.end(),
                     [&id](const shared_ptr<Patient>& p) { return p->getId() == id; });
    return (it != patients.end()) ? *it : nullptr;
}

void HospitalManagementSystem::displayAllPatients() const {
    if (patients.empty()) {
        cout << "Няма добавени пациенти." << endl;
        return;
    }
    cout << "\n========== ВСИЧКИ ПАЦИЕНТИ ==========" << endl;
    for (const auto& p : patients) {
        p->display();
        cout << endl;
    }
}

// ==================== DOCTORS ====================
bool HospitalManagementSystem::addDoctor(string id, string name, string phone, 
                                         string spec, int years) {
    if (!isUniqueDoctorId(id)) {
        cout << "Грешка: Лекар с ID " << id << " вече съществува!" << endl;
        return false;
    }
    doctors.push_back(make_shared<Doctor>(id, name, phone, spec, years));
    cout << "Лекаря е успешно добавен!" << endl;
    return true;
}

bool HospitalManagementSystem::deleteDoctor(string id) {
    auto it = find_if(doctors.begin(), doctors.end(),
                     [&id](const shared_ptr<Doctor>& d) { return d->getId() == id; });
    if (it != doctors.end()) {
        doctors.erase(it);
        cout << "Лекаря е успешно изтрит!" << endl;
        return true;
    }
    cout << "Грешка: Лекар не е намерен!" << endl;
    return false;
}

shared_ptr<Doctor> HospitalManagementSystem::findDoctor(string id) const {
    auto it = find_if(doctors.begin(), doctors.end(),
                     [&id](const shared_ptr<Doctor>& d) { return d->getId() == id; });
    return (it != doctors.end()) ? *it : nullptr;
}

void HospitalManagementSystem::displayAllDoctors() const {
    if (doctors.empty()) {
        cout << "Няма добавени лекари." << endl;
        return;
    }
    cout << "\n========== ВСИЧКИ ЛЕКАРИ ==========" << endl;
    for (const auto& d : doctors) {
        d->display();
        cout << endl;
    }
}

// ==================== APPOINTMENTS ====================
bool HospitalManagementSystem::addAppointment(string appId, string patientId, string doctorId,
                                              DateTime date, string notes) {
    if (findPatient(patientId) == nullptr) {
        cout << "Грешка: Пациент не е намерен!" << endl;
        return false;
    }
    if (findDoctor(doctorId) == nullptr) {
        cout << "Грешка: Лекар не е намерен!" << endl;
        return false;
    }
    if (!date.isValid()) {
        cout << "Грешка: Невалидна дата!" << endl;
        return false;
    }

    appointments.push_back(Appointment(appId, patientId, doctorId, date, "Предстоящо", notes));
    cout << "Запазен час е успешно добавен!" << endl;
    return true;
}

bool HospitalManagementSystem::deleteAppointment(string appId) {
    auto it = find_if(appointments.begin(), appointments.end(),
                     [&appId](const Appointment& a) { return a.getAppointmentId() == appId; });
    if (it != appointments.end()) {
        appointments.erase(it);
        cout << "Запазен час е успешно изтрит!" << endl;
        return true;
    }
    cout << "Грешка: Запазен час не е намерено!" << endl;
    return false;
}

Appointment* HospitalManagementSystem::findAppointment(string appId) {
    auto it = find_if(appointments.begin(), appointments.end(),
                     [&appId](const Appointment& a) { return a.getAppointmentId() == appId; });
    return (it != appointments.end()) ? &(*it) : nullptr;
}

void HospitalManagementSystem::displayAllAppointments() const {
    if (appointments.empty()) {
        cout << "Няма добавени запазени часове за лекар." << endl;
        return;
    }
    cout << "\n========== ВСИЧКИ ЗАПАЗЕНИ ЧАСОВЕ ==========" << endl;
    for (const auto& a : appointments) {
        a.display();
    }
}

// ==================== SEARCH AND FILTER ====================
void HospitalManagementSystem::searchPatientByName(string name) const {
    cout << "\n--- Резултати за пациент: " << name << " ---" << endl;
    bool found = false;
    for (const auto& p : patients) {
        if (p->getName().find(name) != string::npos) {
            p->display();
            found = true;
        }
    }
    if (!found) cout << "Пациент не намерен." << endl;
}

void HospitalManagementSystem::searchDoctorBySpecialization(string spec) const {
    cout << "\n--- Лекари със специалност: " << spec << " ---" << endl;
    bool found = false;
    for (const auto& d : doctors) {
        if (d->getSpecialization().find(spec) != string::npos) {
            d->display();
            found = true;
        }
    }
    if (!found) cout << "Лекар не намерен." << endl;
}

void HospitalManagementSystem::getAppointmentsByPatient(string patientId) const {
    cout << "\n--- Запазени часове за пациент " << patientId << " ---" << endl;
    bool found = false;
    for (const auto& a : appointments) {
        if (a.getPatientId() == patientId) {
            a.display();
            found = true;
        }
    }
    if (!found) cout << "Никакви запазаени часове не са намерени." << endl;
}

// ==================== SAVE DATA =====================
void HospitalManagementSystem::saveToFile(const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Грешка при отваряне на файл!" << endl;
        return;
    }

    file << "PATIENTS:" << endl;
    for (const auto& p : patients) {
        file << p->getId() << "|" << p->getName() << "|" << p->getPhone() << "|"
             << p->getMedicalRecord() << endl;
    }

    file << "DOCTORS:" << endl;
    for (const auto& d : doctors) {
        file << d->getId() << "|" << d->getName() << "|" << d->getPhone() << "|"
             << d->getSpecialization() << "|" << d->getYearsExperience() << endl;
    }

    file << "APPOINTMENTS:" << endl;
    for (const auto& a : appointments) {
        file << a.getAppointmentId() << "|" << a.getPatientId() << "|"
             << a.getDoctorId() << "|" << a.getStatus() << "|" << a.getNotes() << endl;
    }

    file.close();
    cout << "✓ Данни успешно запазени!" << endl;
}

// ==================== CLEAR DATA ====================
void HospitalManagementSystem::clearFile(const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Грешка при отваряне на файл!" << endl;
        return;
    }
    file.close();
    cout << "Файл успешно изчистен!" << endl;
}


void HospitalManagementSystem::loadDemoData() {
    addPatient("P001", "Иван Петров", "0888123456", "Артрит", DateTime(5, 1, 2024, 10, 0));
    addPatient("P002", "Мария Георгиева", "0888234567", "Диабет тип 2", DateTime(10, 1, 2024, 14, 30));
    addPatient("P003", "Петър Новелов", "0888345678", "Мигрена", DateTime(15, 1, 2024, 9, 0));

    addDoctor("D001", "Др. Анна Борисова", "0898111111", "Ревматология", 10);
    addDoctor("D002", "Др. Николай Иванов", "0898222222", "Ендокринология", 15);
    addDoctor("D003", "Др. Елена Стефанова", "0898333333", "Неврология", 8);

    addAppointment("A001", "P001", "D001", DateTime(20, 1, 2024, 11, 0), "Контролен преглед");
    addAppointment("A002", "P002", "D002", DateTime(22, 1, 2024, 15, 0), "Консултация по инсулин");
    addAppointment("A003", "P003", "D003", DateTime(25, 1, 2024, 10, 30), "МРТ и анализ");
}

// ==================== STATISTICS ====================
void HospitalManagementSystem::getStatistics() const {
    cout << "\n========== СТАТИСТИКА ==========" << endl;
    cout << "Брой пациенти: " << patients.size() << endl;
    cout << "Брой лекари: " << doctors.size() << endl;
    cout << "Брой запазени часове при лекар: " << appointments.size() << endl;
}