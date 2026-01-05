#include "appointment.h"
#include "doctor.h"
#include <fstream>
#include <iostream>
using namespace std;

// ------------------- COLORS -------------------
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"
#define BOLD    "\033[1m"

// ------------------- FILE HANDLING -------------------

void saveAppointments() {
    ofstream file("appointments.txt");
    if(file.is_open()) {
        for(auto &a: appointments)
            file << a.date << "," << a.time << "," << a.patientID << "," << a.doctorID << endl;
        file.close();
    }
}

void loadAppointments() {
    ifstream file("appointments.txt");
    if(file.is_open()) {
        appointments.clear();
        string line;
        while(getline(file,line)) {
            Appointment a;
            size_t pos=0;
            pos=line.find(","); a.date=line.substr(0,pos); line=line.substr(pos+1);
            pos=line.find(","); a.time=line.substr(0,pos); line=line.substr(pos+1);
            pos=line.find(","); a.patientID=stoi(line.substr(0,pos)); line=line.substr(pos+1);
            a.doctorID=stoi(line);
            appointments.push_back(a);
        }
        file.close();
    }
}

// ------------------- APPOINTMENT FUNCTIONS -------------------

void scheduleAppointment() {
    Appointment a;
    cout << CYAN << "Enter Date (YYYY-MM-DD): " << RESET; cin >> a.date;
    cout << CYAN << "Enter Time (HH:MM): " << RESET; cin >> a.time;
    cout << CYAN << "Enter Patient ID: " << RESET; cin >> a.patientID;
    cout << CYAN << "Enter Doctor ID: " << RESET; cin >> a.doctorID;
    appointments.push_back(a);

    // Add to doctor's schedule
    for(auto &d: doctors) {
        if(d.id==a.doctorID) {
            d.schedule.push_back(a.date + "-" + a.time + "-" + to_string(a.patientID));
            break;
        }
    }

    saveAppointments();
    saveDoctors();
    cout << GREEN << "Appointment scheduled successfully!\n" << RESET;
}

void viewAppointments() {
    cout << BOLD << MAGENTA << "--- All Appointments ---\n" << RESET;
    for(auto &a: appointments)
        cout << "Date: " << a.date << " | Time: " << a.time
             << " | Patient ID: " << a.patientID
             << " | Doctor ID: " << a.doctorID << endl;
}

// ------------------- CANCEL APPOINTMENT -------------------

void cancelAppointment() {
    int patientID, doctorID;
    string date, time;
    cout << CYAN << "Enter Patient ID: " << RESET; cin >> patientID;
    cout << CYAN << "Enter Doctor ID: " << RESET; cin >> doctorID;
    cout << CYAN << "Enter Date (YYYY-MM-DD): " << RESET; cin >> date;
    cout << CYAN << "Enter Time (HH:MM): " << RESET; cin >> time;

    for(int i=0; i<appointments.size(); i++) {
        if(appointments[i].patientID==patientID && appointments[i].doctorID==doctorID &&
           appointments[i].date==date && appointments[i].time==time) {

            // Remove from doctor's schedule
            for(auto &d: doctors) {
                if(d.id==doctorID) {
                    string schedEntry = date + "-" + time + "-" + to_string(patientID);
                    for(int j=0; j<d.schedule.size(); j++) {
                        if(d.schedule[j]==schedEntry) {
                            d.schedule.erase(d.schedule.begin()+j);
                            break;
                        }
                    }
                    break;
                }
            }

            appointments.erase(appointments.begin()+i);
            saveAppointments();
            saveDoctors();
            cout << GREEN << "Appointment canceled successfully!\n" << RESET;
            return;
        }
    }
    cout << RED << "Appointment not found!\n" << RESET;
}

// ------------------- APPOINTMENT MENU -------------------

void appointmentMenu() {
    int choice;
    while(true) {
        cout << BOLD << CYAN << "\n--- Appointment Module ---\n" << RESET;
        cout << GREEN << "1 Schedule Appointment\n2 View All Appointments\n3 Cancel Appointment\n4 Back to Main Menu\n" << RESET;
        cout << YELLOW << "Enter choice: " << RESET;
        cin >> choice;
        switch(choice) {
            case 1: scheduleAppointment(); break;
            case 2: viewAppointments(); break;
            case 3: cancelAppointment(); break;
            case 4: return;
            default: cout << RED << "Invalid choice!\n" << RESET;
        }
    }
}
