// PatientList.h
// Task 1: patient records stored in a singly linked list.

#pragma once

#include "Patient.h"

const int MAX_PATIENTS = 100;

struct PatientNode {
    Patient data;
    PatientNode* next;
};

class PatientList {
public:
    PatientList();
    ~PatientList();
    bool add(const Patient& p);
    bool remove(int id);
    Patient* findById(int id);
    void display();
    int toArray(Patient arr[]);

private:
    PatientNode* head;
    int count;
};

void addPatient(PatientList& list);
void updatePatient(PatientList& list);
void deletePatient(PatientList& list);
