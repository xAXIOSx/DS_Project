#include <iostream>

#include "AppointmentQueue.h"
#include "HistoryStack.h"
#include "PatientList.h"
#include "SearchSort.h"
#include "Utils.h"

using namespace std;

int main() {
    PatientList patients;
    AppointmentQueue appointments;
    HistoryStack history;

    while (true) {
        cout << "\n===== HOSPITAL SYSTEM =====\n";
        cout << "1. Add patient\n";
        cout << "2. Update patient\n";
        cout << "3. Delete patient\n";
        cout << "4. Show all patients\n";
        cout << "5. Register patient for appointment\n";
        cout << "6. Call next patient\n";
        cout << "7. Show consultation history\n";
        cout << "8. Search patient by ID\n";
        cout << "9. Search patient by name\n";
        cout << "10. Sort patients by appointment time\n";
        cout << "11. Sort patients by ID\n";
        cout << "0. Exit\n";

        int choice = readInt("Choose: ", 0, 11);

        switch (choice) {
            case 1: addPatient(patients); break;
            case 2: updatePatient(patients); break;
            case 3: deletePatient(patients); break;
            case 4: patients.display(); break;
            case 5: registerAppointment(patients, appointments); break;
            case 6: callNextPatient(patients, appointments, history); break;
            case 7: history.display(); break;
            case 8: searchById(patients); break;
            case 9: searchByName(patients); break;
            case 10: sortByTime(patients); break;
            case 11: sortById(patients); break;
            case 0: return 0;
        }
    }
}
