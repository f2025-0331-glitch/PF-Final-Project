#include "hospital.h"
#include "patient.h"
#include "doctor.h"
#include "appointment.h"
#include "billing.h"
#include <iostream>
using namespace std;

// =================== COLORS (MAIN MENU ONLY) ===================
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define WHITE   "\033[97m"
#define ORANGE  "\033[38;5;208m"
#define PURPLE  "\033[38;5;141m"
#define TEAL    "\033[38;5;44m"
#define RED     "\033[31m"

// =================== GLOBAL VECTORS ===================
vector<Patient> patients;
vector<Doctor> doctors;
vector<Appointment> appointments;
vector<Bill> bills;

// =================== SYSTEM RUNNER ===================
void runHospitalSystem() {
    loadPatients();
    loadDoctors();
    loadAppointments();
    loadBills();

    int choice;

    while (true) {
        cout << BOLD << PURPLE
             << "\n=====================================\n"
             << "   HOSPITAL MANAGEMENT SYSTEM\n"
             << "=====================================\n"
             << RESET;

        cout << TEAL   << "1. Patient Module\n"     << RESET;
        cout << TEAL   << "2. Doctor Module\n"      << RESET;
        cout << TEAL   << "3. Appointment Module\n" << RESET;
        cout << TEAL   << "4. Billing Module\n"     << RESET;
        cout << RED    << "5. Exit System\n"        << RESET;

        cout << ORANGE << "\nEnter choice: " << RESET;
        cin >> choice;

        switch (choice) {
            case 1:
                patientMenu();
                break;
            case 2:
                doctorMenu();
                break;
            case 3:
                appointmentMenu();
                break;
            case 4:
                billingMenu();
                break;
            case 5:
                cout << RED << "\nExiting Dabeer's Hospital,have a good day !\n" << RESET;
                return;
            default:
                cout << RED << "Invalid choice! Try again.\n" << RESET;
        }
    }
}
