#ifndef BILLING_H
#define BILLING_H

#include "hospital.h"
#include <string>
using namespace std;

// Billing module
void addBill(int patientID, string type, double amount);
void addBill(int patientID, double amount);
void viewBills(int patientID);
void updateBill();  // NEW FUNCTION

// File handling
void saveBills();
void loadBills();

// Billing Menu
void billingMenu();

#endif
