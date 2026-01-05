#include "doctor.h"
#include <fstream>
#include <iostream>
#include "hospital.h"
using namespace std;

// -------- COLORS --------
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"

// -------- FILE HANDLING --------

void saveDoctors() {
    ofstream file("doctors.txt", ios::trunc);
    for (auto &d : doctors) {
        file << d.id << "|" << d.name << "|" << d.specialization << "|";
        for (size_t i = 0; i < d.schedule.size(); i++) {
            file << d.schedule[i];
            if (i < d.schedule.size() - 1) file << ";";
        }
        file << "\n";
    }
    file.close();
}

void loadDoctors() {
    ifstream file("doctors.txt");
    doctors.clear();

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        Doctor d;
        size_t p1 = line.find("|");
        size_t p2 = line.find("|", p1 + 1);
        size_t p3 = line.find("|", p2 + 1);

        d.id = stoi(line.substr(0, p1));
        d.name = line.substr(p1 + 1, p2 - p1 - 1);
        d.specialization = line.substr(p2 + 1, p3 - p2 - 1);

        string sched = line.substr(p3 + 1);
        size_t pos;
        while ((pos = sched.find(";")) != string::npos) {
            d.schedule.push_back(sched.substr(0, pos));
            sched.erase(0, pos + 1);
        }
        if (!sched.empty()) d.schedule.push_back(sched);

        doctors.push_back(d);
    }
    file.close();
}

// 🔥 HARD RESET (FIXES YOUR ISSUE)
void resetDoctors() {
    doctors.clear();
    ofstream file("doctors.txt", ios::trunc);
    file.close();
    cout << GREEN << "Doctor data reset successfully!\n" << RESET;
}

// -------- DOCTOR FUNCTIONS --------

void addDoctor() {
    Doctor d;

    cout << CYAN << "Enter Doctor ID: " << RESET;
    cin >> d.id;
    cin.ignore();

    cout << CYAN << "Enter Doctor Name: " << RESET;
    getline(cin, d.name);

    cout << CYAN << "Enter Specialization: " << RESET;
    getline(cin, d.specialization);

    doctors.push_back(d);
    saveDoctors();

    cout << GREEN << "Doctor added successfully!\n" << RESET;
}

void viewAllDoctors() {
    if (doctors.empty()) {
        cout << YELLOW << "No doctors found.\n" << RESET;
        return;
    }

    cout << BOLD << BLUE << "\n--- All Doctors ---\n" << RESET;
    for (auto &d : doctors) {
        cout << "ID: " << d.id
             << " | Name: " << d.name
             << " | Specialization: " << d.specialization << endl;
    }
}

void editDoctor(int id) {
    for (auto &d : doctors) {
        if (d.id == id) {
            cin.ignore();
            cout << CYAN << "New Name: " << RESET;
            getline(cin, d.name);
            cout << CYAN << "New Specialization: " << RESET;
            getline(cin, d.specialization);
            saveDoctors();
            cout << GREEN << "Doctor updated.\n" << RESET;
            return;
        }
    }
    cout << RED << "Doctor not found.\n" << RESET;
}

void deleteDoctor(int id) {
    for (size_t i = 0; i < doctors.size(); i++) {
        if (doctors[i].id == id) {
            doctors.erase(doctors.begin() + i);
            saveDoctors();
            cout << GREEN << "Doctor deleted.\n" << RESET;
            return;
        }
    }
    cout << RED << "Doctor not found.\n" << RESET;
}

void viewDoctorSchedule(int id) {
    for (auto &d : doctors) {
        if (d.id == id) {
            cout << MAGENTA << "Schedule for Dr. " << d.name << ":\n" << RESET;
            if (d.schedule.empty())
                cout << "No appointments.\n";
            else
                for (auto &s : d.schedule) cout << "- " << s << endl;
            return;
        }
    }
    cout << RED << "Doctor not found.\n" << RESET;
}

void doctorReport(int id) {
    for (auto &d : doctors) {
        if (d.id == id) {
            cout << BOLD << MAGENTA << "\n--- Doctor Report ---\n" << RESET;
            cout << "ID: " << d.id << "\nName: " << d.name
                 << "\nSpecialization: " << d.specialization << endl;
            cout << "Appointments: " << d.schedule.size() << endl;
            return;
        }
    }
    cout << RED << "Doctor not found.\n" << RESET;
}

// -------- MENU --------

void doctorMenu() {
    int choice;
    while (true) {
        cout << BOLD << CYAN << "\n--- Doctor Module ---\n" << RESET;
        cout << GREEN
             << "1 Add Doctor\n"
             << "2 View All Doctors\n"
             << "3 Edit Doctor\n"
             << "4 Delete Doctor\n"
             << "5 View Doctor Schedule\n"
             << "6 Doctor Report\n"
             << "7 RESET Doctor Data\n"
             << "8 Back to Main Menu\n" << RESET;

        cout << YELLOW << "Enter choice: " << RESET;
        cin >> choice;

        switch (choice) {
            case 1: addDoctor(); break;
            case 2: viewAllDoctors(); break;
            case 3: { int id; cin >> id; editDoctor(id); break; }
            case 4: { int id; cin >> id; deleteDoctor(id); break; }
            case 5: { int id; cin >> id; viewDoctorSchedule(id); break; }
            case 6: { int id; cin >> id; doctorReport(id); break; }
            case 7: resetDoctors(); break;
            case 8: return;
            default: cout << RED << "Invalid choice!\n" << RESET;
        }
    }
}
