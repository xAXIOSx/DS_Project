// HistoryStack.h
// Task 4: history of finished consultations, stack on a linked list.

#pragma once

#include <string>

struct Consultation {
    int patientId;
    std::string patientName;
    std::string notes;
};

struct ConsultationNode {
    Consultation data;
    ConsultationNode* next;
};

class HistoryStack {
public:
    HistoryStack();
    ~HistoryStack();
    void push(const Consultation& c);
    bool pop(Consultation& c);
    bool isEmpty();
    void display();

private:
    ConsultationNode* top;
};
