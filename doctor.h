#ifndef DOCTOR_H
#define DOCTOR_H

#include <string>
#include <vector>
using namespace std;

struct Doctor {
    int id;
    string name;
    string specialization;
    vector<string> schedule;
};

extern vector<Doctor> doctors;

// File handling
void saveDoctors();
void loadDoctors();
void resetDoctors();

// Doctor functions
void addDoctor();
void viewAllDoctors();
void editDoctor(int id);
void deleteDoctor(int id);
void viewDoctorSchedule(int id);
void doctorReport(int id);

// Menu
void doctorMenu();

#endif
