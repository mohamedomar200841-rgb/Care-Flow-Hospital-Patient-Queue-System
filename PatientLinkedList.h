#pragma once
#include "Patient.h"
#include <string>

class PatientLinkedList
{
private:
    struct Node
    {
        Patient data;
        Node* next;
        explicit Node(const Patient& p) : data(p), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    int length;

public:
    PatientLinkedList();
    ~PatientLinkedList();

    PatientLinkedList(const PatientLinkedList&) = delete;
    PatientLinkedList& operator=(const PatientLinkedList&) = delete;

    void addPatient(const Patient& p);
    Patient* searchPatient(int id);
    void displayPatients() const;
    void displayPatientsByDepartment(const std::string& department) const;
    void displayPatientsByPriority(int priority) const;

    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);

    bool getPatientAt(int index, Patient& p) const;
    bool updatePatient(int id, const Patient& updated);
    bool deletePatient(int id);

    int getSize() const;
    bool isEmpty() const;
};
