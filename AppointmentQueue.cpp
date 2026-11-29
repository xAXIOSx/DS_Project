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

void registerAppointment(PatientList& list, AppointmentQueue& queue) {
    int id = readInt("Enter patient ID: ", 1, 999999);
    Patient* patient = list.findById(id);

    if (patient == nullptr) {
        cout << "Patient not found!" << endl;
        return;
    }

    if (queue.enqueue(id)) {
        cout << "Appointment registered for " << patient->name << endl;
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

    //need to change after historystack.h is ready
    Consultation consultation;
    consultation.patientId = id;
    history.push(consultation);
    cout << "Consultation recorded in history!" << endl;
}
