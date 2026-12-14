#include "PatientLinkedList.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <utility>

PatientLinkedList::PatientLinkedList() : head(nullptr), tail(nullptr), length(0) {}

PatientLinkedList::~PatientLinkedList()
{
    Node* current = head;
    while (current != nullptr)
    {
        Node* next = current->next;
        delete current;
        current = next;
    }
    head = tail = nullptr;
    length = 0;
}

void PatientLinkedList::addPatient(const Patient& p)
{
    Node* node = new Node(p);
    if (head == nullptr) head = tail = node;
    else { tail->next = node; tail = node; }
    ++length;
}

Patient* PatientLinkedList::searchPatient(int id)
{
    for (Node* current = head; current != nullptr; current = current->next)
        if (current->data.id == id) return &current->data;
    return nullptr;
}

void PatientLinkedList::displayPatients() const
{
    if (isEmpty()) { std::cout << "\nNo patients found.\n"; return; }
    std::cout << "\n========== PATIENT LIST ==========\n";
    for (Node* current = head; current != nullptr; current = current->next)
    {
        const Patient& p = current->data;
        std::cout << "\nID: " << p.id << "\nName: " << p.name
                  << "\nAge: " << p.age << "\nPhone: " << p.phone
                  << "\nDepartment: " << p.department << "\nPriority: " << p.priority
                  << "\nStatus: " << p.status
                  << "\n----------------------------------\n";
    }
}

void PatientLinkedList::displayPatientsByDepartment(const std::string& department) const
{
    bool found = false;
    for (Node* current = head; current != nullptr; current = current->next)
    {
        const Patient& p = current->data;
        if (p.department == department)
        {
            found = true;
            std::cout << "\nID: " << p.id << "\nName: " << p.name
                      << "\nAge: " << p.age << "\nPhone: " << p.phone
                      << "\nPriority: " << p.priority << "\nStatus: " << p.status << "\n";
        }
    }
    if (!found) std::cout << "\nNo patients found in this department.\n";
}

void PatientLinkedList::displayPatientsByPriority(int priority) const
{
    bool found = false;
    for (Node* current = head; current != nullptr; current = current->next)
    {
        const Patient& p = current->data;
        if (p.priority == priority)
        {
            found = true;
            std::cout << "\nID: " << p.id << "\nName: " << p.name
                      << "\nAge: " << p.age << "\nDepartment: " << p.department
                      << "\nStatus: " << p.status << "\n";
        }
    }
    if (!found) std::cout << "\nNo patients found with this priority.\n";
}

int PatientLinkedList::getSize() const { return length; }
bool PatientLinkedList::isEmpty() const { return head == nullptr; }

void PatientLinkedList::saveToFile(const std::string& filename) const
{
    std::ofstream file(filename);
    if (!file.is_open())
    {
        std::cout << "\nCannot save patient data to " << filename << ".\n";
        return;
    }
    for (Node* current = head; current != nullptr; current = current->next)
    {
        const Patient& p = current->data;
        file << p.id << '|' << p.name << '|' << p.age << '|' << p.phone << '|'
             << p.department << '|' << p.priority << '|' << p.status << '\n';
    }
    if (!file) std::cout << "\nAn error occurred while writing patient data.\n";
}

void PatientLinkedList::loadFromFile(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file.is_open()) return;

    Node* current = head;
    while (current != nullptr)
    {
        Node* next = current->next;
        delete current;
        current = next;
    }
    head = tail = nullptr;
    length = 0;

    std::string line;
    while (std::getline(file, line))
    {
        if (line.empty()) continue;
        std::stringstream ss(line);
        Patient p{};
        std::string idText, ageText, priorityText;

        if (!std::getline(ss, idText, '|') ||
            !std::getline(ss, p.name, '|') ||
            !std::getline(ss, ageText, '|') ||
            !std::getline(ss, p.phone, '|') ||
            !std::getline(ss, p.department, '|') ||
            !std::getline(ss, priorityText, '|') ||
            !std::getline(ss, p.status))
        {
            std::cout << "\nSkipped an invalid patient record.\n";
            continue;
        }

        try
        {
            p.id = std::stoi(idText);
            p.age = std::stoi(ageText);
            p.priority = std::stoi(priorityText);
            if (p.priority < 1 || p.priority > 3) p.priority = 1;
            addPatient(p);
        }
        catch (...)
        {
            std::cout << "\nSkipped an invalid patient record.\n";
        }
    }
}

bool PatientLinkedList::getPatientAt(int index, Patient& p) const
{
    if (index < 0 || index >= length) return false;
    Node* current = head;
    for (int i = 0; i < index; ++i) current = current->next;
    p = current->data;
    return true;
}

bool PatientLinkedList::updatePatient(int id, const Patient& updated)
{
    Patient* existing = searchPatient(id);
    if (existing == nullptr) return false;
    existing->name = updated.name;
    existing->age = updated.age;
    existing->phone = updated.phone;
    existing->department = updated.department;
    return true;
}

bool PatientLinkedList::deletePatient(int id)
{
    Node* current = head;
    Node* previous = nullptr;
    while (current != nullptr)
    {
        if (current->data.id == id)
        {
            if (current->data.status != "Completed") return false;
            if (previous == nullptr) head = current->next;
            else previous->next = current->next;
            if (current == tail) tail = previous;
            delete current;
            --length;
            return true;
        }
        previous = current;
        current = current->next;
    }
    return false;
}
