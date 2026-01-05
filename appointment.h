#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include "hospital.h"
#include <string>
using namespace std;

// Appointment module
void scheduleAppointment();
void viewAppointments();
void cancelAppointment();  // NEW FUNCTION

// File handling
void saveAppointments();
void loadAppointments();

// Appointment Menu
void appointmentMenu();

#endif
