// SearchSort.cpp
// Tasks 5 and 6: search patients and sort records.
// For search by name and sorting, patients are copied into an array with list.toArray().
//
//   searchById    - finds patient by ID (linear search in the list)              O(n)
//   searchByName  - linear search, name contains the text, case is ignored       O(n * m)
//   sortByTime    - bubble sort by appointment time, patients without time last  O(n^2)
//   sortById      - bubble sort by patient ID                                    O(n^2)

#include "SearchSort.h"

#include <cctype>
#include <iostream>
#include <string>

#include "Utils.h"

using namespace std;

static void printPatient(const Patient& p) {
    cout << "ID: " << p.id << " | Name: " << p.name << " | Age: " << p.age
         << " | Appointment time: " << formatTime(p.appointmentTime) << "\n";
}

static int timeKey(int appointmentTime) {
    if (appointmentTime < 0) {
        return 10000;
    }
    return appointmentTime;
}

static string toLower(string s) {
    for (char& c : s) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return s;
}

void searchById(PatientList& list) {
    int id = readInt("Enter patient ID: ", 1, 999999);
    Patient* found = list.findById(id);
    if (found == nullptr) {
        cout << "Patient with ID " << id << " not found.\n";
        return;
    }
    cout << "Patient found:\n";
    printPatient(*found);
}

void searchByName(PatientList& list) {
    string query = readLine("Enter patient name (or part of it): ");
    if (query.empty()) {
        cout << "Name cannot be empty.\n";
        return;
    }
    string needle = toLower(query);

    Patient arr[MAX_PATIENTS];
    int n = list.toArray(arr);

    int matches = 0;
    for (int i = 0; i < n; i++) {
        if (toLower(arr[i].name).find(needle) != string::npos) {
            if (matches == 0) {
                cout << "Matching patients:\n";
            }
            printPatient(arr[i]);
            matches++;
        }
    }
    if (matches == 0) {
        cout << "No patients found with name \"" << query << "\".\n";
    }
}
void sortByTime(PatientList& list) {
    Patient arr[MAX_PATIENTS];
    int n = list.toArray(arr);

    if (n == 0) {
        cout << "No patients available.\n";
        return;
    }

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {

            if (timeKey(arr[j].appointmentTime) >
                timeKey(arr[j + 1].appointmentTime)) {

                Patient temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    cout << "\nPatients sorted by appointment time:\n";

    for (int i = 0; i < n; i++) {
        printPatient(arr[i]);
    }
}
void sortById(PatientList& list) {
    Patient arr[MAX_PATIENTS];
    int n = list.toArray(arr);

    if (n == 0) {
        cout << "No patients available.\n";
        return;
    }

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {

            if (arr[j].id > arr[j + 1].id) {

                Patient temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    cout << "\nPatients sorted by patient ID:\n";

    for (int i = 0; i < n; i++) {
        printPatient(arr[i]);
    }
}
