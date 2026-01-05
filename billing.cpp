#include "billing.h"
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

void saveBills() {
    ofstream file("bills.txt");
    if(file.is_open()) {
        for(auto &b: bills)
            file << b.type << "," << b.amount << "," << b.patientID << endl;
        file.close();
    }
}

void loadBills() {
    ifstream file("bills.txt");
    if(file.is_open()) {
        bills.clear();
        string line;
        while(getline(file,line)) {
            Bill b;
            size_t pos=0;
            pos=line.find(","); b.type=line.substr(0,pos); line=line.substr(pos+1);
            pos=line.find(","); b.amount=stod(line.substr(0,pos)); line=line.substr(pos+1);
            b.patientID=stoi(line);
            bills.push_back(b);
        }
        file.close();
    }
}

// ------------------- BILLING FUNCTIONS -------------------

void addBill(int patientID,string type,double amount) {
    Bill b={type,amount,patientID};
    bills.push_back(b);

    for(auto &p: patients)
        if(p.id==patientID) { p.bills.push_back(amount); break; }

    saveBills();
    savePatients();
    cout << GREEN << "Bill added successfully!\n" << RESET;
}

void addBill(int patientID,double amount) {
    addBill(patientID,"General",amount);
}

void viewBills(int patientID) {
    double total=0;
    cout << BOLD << MAGENTA << "--- Bills for Patient ID " << patientID << " ---\n" << RESET;
    for(auto &b: bills)
        if(b.patientID==patientID) {
            cout << "Type: " << b.type << " | Amount: $" << fixed << setprecision(2) << b.amount << endl;
            total+=b.amount;
        }
    cout << BOLD << "Total: $" << total << RESET << endl;
}

// ------------------- UPDATE BILL -------------------

void updateBill() {
    int patientID;
    string type;
    double newAmount;
    cout << CYAN << "Enter Patient ID: " << RESET; cin >> patientID;
    cout << CYAN << "Enter Bill Type to Update: " << RESET; cin >> type;

    for(auto &b: bills) {
        if(b.patientID==patientID && b.type==type) {
            cout << "Current Amount: $" << fixed << setprecision(2) << b.amount << endl;
            cout << CYAN << "Enter New Amount: " << RESET; cin >> newAmount;
            b.amount = newAmount;

            // Update in patient record
            for(auto &p: patients) {
                if(p.id==patientID) {
                    for(int i=0; i<p.bills.size(); i++) {
                        if(p.bills[i]==b.amount) { // Assuming first match
                            p.bills[i] = newAmount;
                            break;
                        }
                    }
                    break;
                }
            }

            saveBills();
            savePatients();
            cout << GREEN << "Bill updated successfully!\n" << RESET;
            return;
        }
    }
    cout << RED << "Bill not found for the given Patient ID and Type!\n" << RESET;
}

// ------------------- BILLING MENU -------------------

void billingMenu() {
    int choice;
    while(true) {
        cout << BOLD << CYAN << "\n--- Billing Module ---\n" << RESET;
        cout << GREEN << "1 Add Bill\n2 View Bills for Patient\n3 Update Bill\n4 Back to Main Menu\n" << RESET;
        cout << YELLOW << "Enter choice: " << RESET;
        cin >> choice;
        switch(choice) {
            case 1: {
                int id; string type; double amt;
                cout << CYAN << "Enter Patient ID: " << RESET; cin >> id;
                cout << CYAN << "Enter Bill Type: " << RESET; cin >> type;
                cout << CYAN << "Enter Amount: " << RESET; cin >> amt;
                addBill(id,type,amt);
                break;
            }
            case 2: {
                int id; cout << CYAN << "Enter Patient ID: " << RESET; cin >> id;
                viewBills(id);
                break;
            }
            case 3: updateBill(); break;  // NEW OPTION
            case 4: return;
            default: cout << RED << "Invalid choice!\n" << RESET;
        }
    }
}
