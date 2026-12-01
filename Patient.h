// Patient.h
// One patient record. Used by all files.
// appointmentTime is stored as HHMM: 930 = 09:30, -1 = no appointment.

#pragma once

#include <string>

struct Patient {
    int id;
    std::string name;
    int age;
    int appointmentTime;
};
