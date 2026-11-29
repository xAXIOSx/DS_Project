#include "AppointmentQueue.h"

#include <iostream>

#include "Utils.h"

using namespace std;

AppointmentQueue::AppointmentQueue() {
}

bool AppointmentQueue::enqueue(int patientId) {
    return false;
}

bool AppointmentQueue::dequeue(int& patientId) {
    return false;
}

bool AppointmentQueue::isEmpty() {
    return true;
}

bool AppointmentQueue::isFull() {
    return false;
}

void registerAppointment(PatientList& list, AppointmentQueue& queue) {
    cout << "Not implemented yet.\n";
}

void callNextPatient(PatientList& list, AppointmentQueue& queue, HistoryStack& history) {
    cout << "Not implemented yet.\n";
}
