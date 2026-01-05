#ifndef HOSPITAL_H
#define HOSPITAL_H

#include <iostream>
#include <vector>
#include <string>
using namespace std;

// ------------------- STRUCTS -------------------

struct Patient {
    int id;
    string name;
    int age;
    vector<string> medicalHistory;
    vector<double> bills;
};

struct Doctor;
struct Appointment {
    string date;
    string time;
    int patientID;
    int doctorID;
};

struct Bill {
    string type; // "Medical", "Room", "Operation"
    double amount;
    int patientID;
};

// ------------------- GLOBAL VECTORS (extern) -------------------

extern vector<Patient> patients;
extern vector<Doctor> doctors;
extern vector<Appointment> appointments;
extern vector<Bill> bills;

// ------------------- SYSTEM -------------------

void runHospitalSystem();

#endif
