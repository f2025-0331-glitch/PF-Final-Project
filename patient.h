#ifndef PATIENT_H
#define PATIENT_H

#include "hospital.h"
#include <string>
using namespace std;

// Patient module functions
void addPatient();
void viewMedicalHistory(int);
void addMedicalHistory(int, string);
void viewAllPatients();
void editPatient(int);
void deletePatient(int);
void patientReport(int);

// Patient menu
void patientMenu();

// File handling
void savePatients();
void loadPatients();

#endif
