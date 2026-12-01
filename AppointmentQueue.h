// AppointmentQueue.h
// Tasks 2 and 3: queue of patient IDs on a circular array.

#pragma once

#include "HistoryStack.h"
#include "PatientList.h"

const int MAX_QUEUE = 20;

class AppointmentQueue {
public:
    AppointmentQueue();
    bool enqueue(int patientId);
    bool dequeue(int& patientId);
    bool isEmpty();
    bool isFull();
    bool contains(int patientId);

private:
    int items[MAX_QUEUE];
    int front;
    int rear;
    int count;
};

void registerAppointment(PatientList& list, AppointmentQueue& queue);
void callNextPatient(PatientList& list, AppointmentQueue& queue, HistoryStack& history);
