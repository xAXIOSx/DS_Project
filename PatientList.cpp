// PatientList.cpp
// Task 1: add, update and delete patient records (singly linked list).
//
//   add           - adds patient to the end of the list, no duplicate IDs   O(n)
//   remove        - deletes patient by ID                                    O(n)
//   findById      - finds patient by ID (linear search)                      O(n)
//   display       - prints all patients                                      O(n)
//   toArray       - copies patients into an array for search and sort        O(n)
//   ~PatientList  - frees memory of all nodes                                O(n)
//
//   addPatient, updatePatient, deletePatient - menu options 1, 2, 3

#include "PatientList.h"

#include <iostream>

#include "Utils.h"

using namespace std;

PatientList::PatientList() {
    head = nullptr;
    count = 0;
}

PatientList::~PatientList() {
    while (head != nullptr) {
        PatientNode* next = head->next;
        delete head;
        head = next;
    }
}

bool PatientList::add(const Patient& p) {
    if (count >= MAX_PATIENTS) {
        cout << "Patient list is full!" << endl;
        return false;
    }
    if (findById(p.id) != nullptr) {
        cout << "Patient with this ID already exists!" << endl;
        return false;
    }

    PatientNode* node = new PatientNode;
    node->data = p;
    node->next = nullptr;

    if (head == nullptr) {
        head = node;
    } else {
        PatientNode* current = head;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = node;
    }

    count++;
    return true;
}

bool PatientList::remove(int id) {
    PatientNode* previous = nullptr;
    PatientNode* current = head;

    while (current != nullptr && current->data.id != id) {
        previous = current;
        current = current->next;
    }

    if (current == nullptr) {
        return false;
    }

    if (previous == nullptr) {
        head = current->next;
    } else {
        previous->next = current->next;
    }

    delete current;
    count--;
    return true;
}

Patient* PatientList::findById(int id) {
    PatientNode* current = head;
    while (current != nullptr) {
        if (current->data.id == id) {
            return &current->data;
        }
        current = current->next;
    }
    return nullptr;
}

void PatientList::display() {
    if (head == nullptr) {
        cout << "No patients yet." << endl;
        return;
    }

    cout << "All patients (" << count << "):" << endl;
    PatientNode* current = head;
    while (current != nullptr) {
        cout << "ID: " << current->data.id
             << " | Name: " << current->data.name
             << " | Age: " << current->data.age
             << " | Appointment time: " << formatTime(current->data.appointmentTime) << endl;
        current = current->next;
    }
}

int PatientList::toArray(Patient arr[]) {
    int i = 0;
    PatientNode* current = head;
    while (current != nullptr && i < MAX_PATIENTS) {
        arr[i] = current->data;
        i++;
        current = current->next;
    }
    return i;
}

void addPatient(PatientList& list) {
    Patient p;
    p.id = readInt("Enter patient ID: ", 1, 999999);

    if (list.findById(p.id) != nullptr) {
        cout << "Patient with this ID already exists!" << endl;
        return;
    }

    p.name = readNonEmptyLine("Enter name: ");
    p.age = readInt("Enter age: ", 0, 120);
    p.appointmentTime = -1;

    if (list.add(p)) {
        cout << "Patient " << p.name << " added." << endl;
    }
}

void updatePatient(PatientList& list) {
    int id = readInt("Enter patient ID to update: ", 1, 999999);
    Patient* patient = list.findById(id);

    if (patient == nullptr) {
        cout << "Patient not found!" << endl;
        return;
    }

    cout << "Current data: " << patient->name << ", age " << patient->age << endl;
    patient->name = readNonEmptyLine("Enter new name: ");
    patient->age = readInt("Enter new age: ", 0, 120);
    cout << "Patient updated." << endl;
}

void deletePatient(PatientList& list) {
    int id = readInt("Enter patient ID to delete: ", 1, 999999);

    if (list.remove(id)) {
        cout << "Patient deleted." << endl;
    } else {
        cout << "Patient not found!" << endl;
    }
}
