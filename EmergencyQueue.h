#pragma once
#include "Patient.h"

class EmergencyQueue
{
private:
    struct Node
    {
        Patient data;
        Node* next;
        explicit Node(const Patient& p) : data(p), next(nullptr) {}
    };
    Node* front;
    int length;

public:
    EmergencyQueue();
    ~EmergencyQueue();
    EmergencyQueue(const EmergencyQueue&) = delete;
    EmergencyQueue& operator=(const EmergencyQueue&) = delete;

    void enqueue(const Patient& p);
    bool dequeue(Patient& p);
    bool peek(Patient& p) const;
    void displayQueue() const;
    bool isEmpty() const;
    int getSize() const;
};
