// AppointmentQueue.cpp
// Tasks 2 and 3: register patients for appointment and call the next one (FIFO).
// Queue of patient IDs on a circular array: next index = (index + 1) % MAX_QUEUE.
//
//   enqueue          - adds ID to the rear, false if queue is full       O(1)
//   dequeue          - removes ID from the front, false if queue is empty O(1)
//   isEmpty, isFull  - check how many patients are in the queue          O(1)
//   contains         - checks if patient is already in the queue          O(n)
//
//   registerAppointment - menu option 5: asks ID and time, puts patient in the queue
//   callNextPatient     - menu option 6: takes next patient, saves consultation to history

#include "AppointmentQueue.h"

#include <iostream>

#include "Utils.h"

using namespace std;

AppointmentQueue::AppointmentQueue() {
    front = 0;
    rear = -1;
    count = 0;
}

bool AppointmentQueue::enqueue(int patientId) {
    if (isFull()) {
        cout << "Appointment queue is full!" << endl;
        return false;
    }

    rear = (rear + 1) % MAX_QUEUE;
    items[rear] = patientId;

    count++;
    return true;
}

bool AppointmentQueue::dequeue(int& patientId) {
    if (isEmpty()) {
        cout << "Appointment queue is empty!" << endl;
        return false;
    }

    patientId = items[front];
    front = (front + 1) % MAX_QUEUE;
    count--;

    return true;
}

bool AppointmentQueue::isEmpty() {
    return count == 0;
}

bool AppointmentQueue::isFull() {
    return count == MAX_QUEUE;
}

bool AppointmentQueue::contains(int patientId) {
    for (int i = 0; i < count; i++) {
        if (items[(front + i) % MAX_QUEUE] == patientId) {
            return true;
        }
    }
    return false;
}

void registerAppointment(PatientList& list, AppointmentQueue& queue) {
    if (queue.isFull()) {
        cout << "Appointment queue is full!" << endl;
        return;
    }

    int id = readInt("Enter patient ID: ", 1, 999999);
    Patient* patient = list.findById(id);

    if (patient == nullptr) {
        cout << "Patient not found!" << endl;
        return;
    }

    if (queue.contains(id)) {
        cout << patient->name << " is already in the queue!" << endl;
        return;
    }

    int hours = readInt("Enter appointment hour (0-23): ", 0, 23);
    int minutes = readInt("Enter appointment minutes (0-59): ", 0, 59);

    if (queue.enqueue(id)) {
        patient->appointmentTime = hours * 100 + minutes;
        cout << "Appointment registered for " << patient->name
             << " at " << formatTime(patient->appointmentTime) << endl;
    }
}

void callNextPatient(PatientList& list, AppointmentQueue& queue, HistoryStack& history) {
    int id;

    if (!queue.dequeue(id)) {
        return;
    }

    Patient* patient = list.findById(id);

    if (patient == nullptr) {
        cout << "Patient record not found." << endl;
        return;
    }

    cout << "\n===NEXT PATIENT===\n";
    cout << "Patient ID: " << patient->id << endl;
    cout << "Name: " << patient->name << endl;
    cout << "Age: " << patient->age << endl;
    cout << "Appointment time: " << formatTime(patient->appointmentTime) << endl;

    Consultation consultation;
    consultation.patientId = id;
    consultation.patientName = patient->name;
    consultation.notes = readNonEmptyLine("Enter doctor's notes: ");
    history.push(consultation);
    cout << "Consultation recorded in history!" << endl;
}
