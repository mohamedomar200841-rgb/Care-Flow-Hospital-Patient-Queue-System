#pragma once
#include "Patient.h"

class PatientQueue
{
private:
    struct Node
    {
        Patient data;
        Node* next;
        explicit Node(const Patient& p) : data(p), next(nullptr) {}
    };
    Node* front;
    Node* rear;
    int length;

public:
    PatientQueue();
    ~PatientQueue();
    PatientQueue(const PatientQueue&) = delete;
    PatientQueue& operator=(const PatientQueue&) = delete;

    void enqueue(const Patient& p);
    bool dequeue(Patient& p);
    bool peek(Patient& p) const;
    void displayQueue() const;
    bool isEmpty() const;
    int getSize() const;
};
