// main.cpp
#include <iostream>
#include "HospitalManagementSystem.h"

//--------RUN THE PROGRAM-----------
//g++ -std=c++11 DateTime.cpp Person.cpp Patient.cpp Doctor.cpp Appointment.cpp HospitalManagementSystem.cpp main.cpp -o Hospital
// ./Hospital

using namespace std;


void displayMenu() {
    cout << "\n========== СИСТЕМА ЗА УПРАВЛЕНИЕ НА БОЛНИЦА ==========" << endl;
    cout << "1. Добавяне на пациент" << endl;
    cout << "2. Преглед на всички пациенти" << endl;
    cout << "3. Търсене на пациент по име" << endl;
    cout << "4. Изтриване на пациент" << endl;
    cout << "5. Добавяне на лекар" << endl;
    cout << "6. Преглед на всички лекари" << endl;
    cout << "7. Търсене на лекар по специалност" << endl;
    cout << "8. Изтриване на лекар" << endl;
    cout << "9. Добавяне на запазен час при лекар" << endl;
    cout << "10. Преглед на всички запазени часове за лекар" << endl;
    cout << "11. Запазени часове за конкретен пациент" << endl;
    cout << "12. Изтриване на запазен час при лекар" << endl;
    cout << "13. Статистика" << endl;
    cout << "14. Запазване на данни" << endl;
    cout << "15. Заредете демо данни" << endl;
    cout << "16. Изтриване на данни" << endl;
    cout << "0. Изход" << endl;
    cout << "=================================================" << endl;
    cout << "Избор: ";
}


int main() {
    HospitalManagementSystem hospital;
    int choice;
    string id, name, phone, record, spec, appId, patientId, doctorId, notes, status;
    int day, month, year, hour, minute, years;

    cout << "Добре дошли в Системата за управление на болница!" << endl;

    while (true) {
        displayMenu();
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: {
                cout << "\n--- Добавяне на пациент ---" << endl;
                cout << "ID: "; getline(cin, id);
                cout << "Име: "; getline(cin, name);
                cout << "Телефон: "; getline(cin, phone);
                cout << "История на пациент: "; getline(cin, record);
                cout << "Дата поемане (ден месец година час минута): ";
                cin >> day >> month >> year >> hour >> minute;
                cin.ignore();
                hospital.addPatient(id, name, phone, record, DateTime(day, month, year, hour, minute));
                break;
            }
            case 2:
                hospital.displayAllPatients();
                break;
            case 3: {
                cout << "Име за търсене: "; getline(cin, name);
                hospital.searchPatientByName(name);
                break;
            }
            case 4: {
                cout << "ID на пациент за изтриване: "; getline(cin, id);
                hospital.deletePatient(id);
                break;
            }
            case 5: {
                cout << "\n--- Добавяне на лекар ---" << endl;
                cout << "ID: "; getline(cin, id);
                cout << "Име: "; getline(cin, name);
                cout << "Телефон: "; getline(cin, phone);
                cout << "Специалност: "; getline(cin, spec);
                cout << "Години опит: "; cin >> years;
                cin.ignore();
                hospital.addDoctor(id, name, phone, spec, years);
                break;
            }
            case 6:
                hospital.displayAllDoctors();
                break;
            case 7: {
                cout << "Специалност за търсене: "; getline(cin, spec);
                hospital.searchDoctorBySpecialization(spec);
                break;
            }
            case 8: {
                cout << "ID на лекар за изтриване: "; getline(cin, id);
                hospital.deleteDoctor(id);
                break;
            }
            case 9: {
                cout << "\n--- Добавяне на запазен час при лекар ---" << endl;
                cout << "ID запазен час: "; getline(cin, appId);
                cout << "ID пациент: "; getline(cin, patientId);
                cout << "ID лекар: "; getline(cin, doctorId);
                cout << "Бележки: "; getline(cin, notes);
                cout << "Дата (ден месец година час минута): ";
                cin >> day >> month >> year >> hour >> minute;
                cin.ignore();
                hospital.addAppointment(appId, patientId, doctorId, 
                                      DateTime(day, month, year, hour, minute), notes);
                break;
            }
            case 10:
                hospital.displayAllAppointments();
                break;
            case 11: {
                cout << "ID пациент: "; getline(cin, patientId);
                hospital.getAppointmentsByPatient(patientId);
                break;
            }
            case 12: {
                cout << "ID запазен час за изтриване: "; getline(cin, appId);
                hospital.deleteAppointment(appId);
                break;
            }
            case 13:
                hospital.getStatistics();
                break;
            case 14: {
                hospital.saveToFile("hospital_data.txt");
                break;
            }
            case 15: {
                hospital.loadDemoData();
                cout << "Демо данни успешно заредени!" << endl;
                break;
            }
            case 16: {
                hospital.clearFile("hospital_data.txt");
                cout << "Демо данни успешно изтрити!" << endl;
                break;
            }
            case 0:
                cout << "Чао!" << endl;
                return 0;
            default:
                cout << "Невалиден избор!" << endl;
        }
    }
    return 0;
}
//   g++ -std=c++11 DateTime.cpp Person.cpp Patient.cpp Doctor.cpp Appointment.cpp HospitalManagementSystem.cpp main.cpp -o Hospital
//  ./Hospital

