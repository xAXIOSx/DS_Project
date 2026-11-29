#pragma once

#ifndef APPOINTMENTQUEUE_H
#define APPOINTMENTQUEUE_H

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

private:
    int items[MAX_QUEUE];
    int front;
    int rear;
    int count;
};

void registerAppointment(PatientList& list, AppointmentQueue& queue);
void callNextPatient(PatientList& list, AppointmentQueue& queue, HistoryStack& history);

#endif