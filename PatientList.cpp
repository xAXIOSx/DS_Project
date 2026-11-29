#include "PatientList.h"

#include <iostream>

#include "Utils.h"

using namespace std;

PatientList::PatientList() {
}

bool PatientList::add(const Patient& p) {
    return false;
}

bool PatientList::remove(int id) {
    return false;
}

Patient* PatientList::findById(int id) {
    return nullptr;
}

void PatientList::display() {
    cout << "Not implemented yet.\n";
}

int PatientList::toArray(Patient arr[]) {
    return 0;
}

void addPatient(PatientList& list) {
    cout << "Not implemented yet.\n";
}

void updatePatient(PatientList& list) {
    cout << "Not implemented yet.\n";
}

void deletePatient(PatientList& list) {
    cout << "Not implemented yet.\n";
}
