#include "EmergencyQueue.h"
#include <iostream>

EmergencyQueue::EmergencyQueue() : front(nullptr), length(0) {}
EmergencyQueue::~EmergencyQueue()
{
    Patient temp{};
    while (dequeue(temp)) {}
}
void EmergencyQueue::enqueue(const Patient& p)
{
    Node* node = new Node(p);
    if (front == nullptr || p.priority > front->data.priority)
    {
        node->next = front;
        front = node;
    }
    else
    {
        Node* current = front;
        while (current->next != nullptr &&
               current->next->data.priority >= p.priority)
            current = current->next;
        node->next = current->next;
        current->next = node;
    }
    ++length;
}
bool EmergencyQueue::dequeue(Patient& p)
{
    if (isEmpty()) return false;
    Node* temp = front;
    p = temp->data;
    front = front->next;
    delete temp;
    --length;
    return true;
}
bool EmergencyQueue::peek(Patient& p) const
{
    if (isEmpty()) return false;
    p = front->data;
    return true;
}
void EmergencyQueue::displayQueue() const
{
    if (isEmpty()) { std::cout << "\nEmergency queue is empty.\n"; return; }
    for (Node* current = front; current != nullptr; current = current->next)
        std::cout << "\nID: " << current->data.id << "\nName: " << current->data.name
                  << "\nPriority: " << current->data.priority
                  << "\nDepartment: " << current->data.department << "\n";
}
bool EmergencyQueue::isEmpty() const { return front == nullptr; }
int EmergencyQueue::getSize() const { return length; }
