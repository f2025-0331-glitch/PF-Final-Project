#include "patient.h"
#include <fstream>
#include <iostream>
#include <iomanip>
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

void savePatients() {
    ofstream file("patients.txt");
    if(file.is_open()) {
        for(auto &p: patients) {
            file << p.id << "," << p.name << "," << p.age << ",";
            for(size_t i=0;i<p.medicalHistory.size();++i) {
                file << p.medicalHistory[i];
                if(i<p.medicalHistory.size()-1) file << ";";
            }
            file << ",";
            for(size_t i=0;i<p.bills.size();++i) {
                file << p.bills[i];
                if(i<p.bills.size()-1) file << ";";
            }
            file << endl;
        }
        file.close();
    }
}

void loadPatients() {
    ifstream file("patients.txt");
    if(file.is_open()) {
        patients.clear();
        string line;
        while(getline(file,line)) {
            Patient p;
            size_t pos = 0;
            pos=line.find(","); p.id=stoi(line.substr(0,pos)); line=line.substr(pos+1);
            pos=line.find(","); p.name=line.substr(0,pos); line=line.substr(pos+1);
            pos=line.find(","); p.age=stoi(line.substr(0,pos)); line=line.substr(pos+1);
            pos=line.find(","); string hist=line.substr(0,pos); line=line.substr(pos+1);
            size_t histPos=0;
            while((histPos=hist.find(";"))!=string::npos) {
                p.medicalHistory.push_back(hist.substr(0,histPos));
                hist.erase(0,histPos+1);
            }
            if(!hist.empty()) p.medicalHistory.push_back(hist);
            string billStr=line; size_t billPos=0;
            while((billPos=billStr.find(";"))!=string::npos) {
                p.bills.push_back(stod(billStr.substr(0,billPos)));
                billStr.erase(0,billPos+1);
            }
            if(!billStr.empty()) p.bills.push_back(stod(billStr));
            patients.push_back(p);
        }
        file.close();
    }
}

// ------------------- PATIENT FUNCTIONS -------------------

void addPatient() {
    Patient p;
    cout << CYAN << "Enter Patient ID: " << RESET; cin >> p.id;
    cout << CYAN << "Enter Patient Name: " << RESET; cin.ignore(); getline(cin,p.name);
    cout << CYAN << "Enter Patient Age: " << RESET; cin >> p.age;
    patients.push_back(p);
    savePatients();
    cout << GREEN << "Patient added successfully!\n" << RESET;
}

void viewMedicalHistory(int id) {
    for(auto &p: patients) {
        if(p.id==id) {
            cout << BOLD << MAGENTA << "\nMedical History for " << p.name << ":" << RESET << endl;
            for(auto &h:p.medicalHistory) cout << "- " << h << endl;
            return;
        }
    }
    cout << RED << "Patient not found!\n" << RESET;
}

void addMedicalHistory(int id,string history) {
    for(auto &p: patients) {
        if(p.id==id) {
            p.medicalHistory.push_back(history);
            savePatients();
            cout << GREEN << "Medical history added!\n" << RESET;
            return;
        }
    }
    cout << RED << "Patient not found!\n" << RESET;
}

void viewAllPatients() {
    cout << BOLD << BLUE << "\n--- All Patients ---\n" << RESET;
    for(auto &p: patients)
        cout << "ID: " << p.id << " | Name: " << p.name << " | Age: " << p.age << endl;
}

void editPatient(int id) {
    for(auto &p: patients) {
        if(p.id==id) {
            cout << YELLOW << "Editing Patient: " << p.name << RESET << endl;
            cout << CYAN << "Enter New Name: " << RESET; cin.ignore(); getline(cin,p.name);
            cout << CYAN << "Enter New Age: " << RESET; cin >> p.age;
            savePatients();
            cout << GREEN << "Patient Updated Successfully!\n" << RESET;
            return;
        }
    }
    cout << RED << "Patient not found!\n" << RESET;
}

void deletePatient(int id) {
    for(int i=0;i<patients.size();i++) {
        if(patients[i].id==id) {
            patients.erase(patients.begin()+i);
            savePatients();
            cout << GREEN << "Patient Deleted Successfully!\n" << RESET;
            return;
        }
    }
    cout << RED << "Patient not found!\n" << RESET;
}

void patientReport(int id) {
    for(auto &p: patients) {
        if(p.id==id) {
            cout << BOLD << MAGENTA << "\n--- Patient Report ---\n" << RESET;
            cout << "ID: " << p.id << "\nName: " << p.name << "\nAge: " << p.age << endl;
            cout << "\nMedical History:\n";
            for(auto &h:p.medicalHistory) cout << "- " << h << endl;
            double total=0; for(auto &b:p.bills) total+=b;
            cout << "\nTotal Bill Amount: $" << total << endl;
            return;
        }
    }
    cout << RED << "Patient not found!\n" << RESET;
}

// ------------------- PATIENT MENU -------------------

void patientMenu() {
    int choice;
    while(true) {
        cout << BOLD << CYAN << "\n--- Patient Module ---\n" << RESET;
        cout << GREEN << "1 Add Patient\n2 View All Patients\n3 Edit Patient\n4 Delete Patient\n" << RESET;
        cout << GREEN << "5 View Medical History\n6 Add Medical History\n7 Patient Report\n8 Back to Main Menu\n" << RESET;
        cout << YELLOW << "Enter choice: " << RESET;
        cin >> choice;
        switch(choice) {
            case 1: addPatient(); break;
            case 2: viewAllPatients(); break;
            case 3: { int id; cout << CYAN << "Enter Patient ID: " << RESET; cin >> id; editPatient(id); break; }
            case 4: { int id; cout << CYAN << "Enter Patient ID: " << RESET; cin >> id; deletePatient(id); break; }
            case 5: { int id; cout << CYAN << "Enter Patient ID: " << RESET; cin >> id; viewMedicalHistory(id); break; }
            case 6: { int id; string h; cout << CYAN << "Enter Patient ID: " << RESET; cin >> id; cin.ignore(); cout << CYAN << "Enter Medical History: " << RESET; getline(cin,h); addMedicalHistory(id,h); break; }
            case 7: { int id; cout << CYAN << "Enter Patient ID: " << RESET; cin >> id; patientReport(id); break; }
            case 8: return; // back to main menu
            default: cout << RED << "Invalid choice!\n" << RESET;
        }
    }
}
