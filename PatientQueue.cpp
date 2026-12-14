#include "PatientQueue.h"
#include <iostream>

PatientQueue::PatientQueue() : front(nullptr), rear(nullptr), length(0) {}
PatientQueue::~PatientQueue()
{
    Patient temp{};
    while (dequeue(temp)) {}
}
void PatientQueue::enqueue(const Patient& p)
{
    Node* node = new Node(p);
    if (isEmpty()) front = rear = node;
    else { rear->next = node; rear = node; }
    ++length;
}
bool PatientQueue::dequeue(Patient& p)
{
    if (isEmpty()) return false;
    Node* temp = front;
    p = temp->data;
    front = front->next;
    if (front == nullptr) rear = nullptr;
    delete temp;
    --length;
    return true;
}
bool PatientQueue::peek(Patient& p) const
{
    if (isEmpty()) return false;
    p = front->data;
    return true;
}
void PatientQueue::displayQueue() const
{
    if (isEmpty()) { std::cout << "\nNormal queue is empty.\n"; return; }
    for (Node* current = front; current != nullptr; current = current->next)
        std::cout << "\nID: " << current->data.id << "\nName: " << current->data.name
                  << "\nDepartment: " << current->data.department << "\n";
}
bool PatientQueue::isEmpty() const { return front == nullptr; }
int PatientQueue::getSize() const { return length; }
