// HistoryStack.cpp
// Task 4: history of finished consultations (stack on a linked list).
// The newest consultation is on top (LIFO).
//
//   push           - puts consultation on top              O(1)
//   pop            - removes consultation from top         O(1)
//   isEmpty        - true if there are no consultations    O(1)
//   display        - prints from newest to oldest          O(n)
//   ~HistoryStack  - frees memory of all nodes             O(n)

#include "HistoryStack.h"

#include <iostream>

using namespace std;

HistoryStack::HistoryStack() {
    top = nullptr;
}

HistoryStack::~HistoryStack() {
    Consultation c;
    while (pop(c)) {
    }
}

void HistoryStack::push(const Consultation& c) {
    ConsultationNode* node = new ConsultationNode;
    node->data = c;
    node->next = top;
    top = node;
}

bool HistoryStack::pop(Consultation& c) {
    if (top == nullptr) {
        return false;
    }

    c = top->data;
    ConsultationNode* old = top;
    top = top->next;
    delete old;
    return true;
}

bool HistoryStack::isEmpty() {
    return top == nullptr;
}

void HistoryStack::display() {
    if (top == nullptr) {
        cout << "No consultations yet." << endl;
        return;
    }

    cout << "Consultation history (newest first):" << endl;
    ConsultationNode* current = top;
    int number = 1;
    while (current != nullptr) {
        cout << number << ". ID: " << current->data.patientId
             << " | Name: " << current->data.patientName
             << " | Notes: " << current->data.notes << endl;
        current = current->next;
        number++;
    }
}
