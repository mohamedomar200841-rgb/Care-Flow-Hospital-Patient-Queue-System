#pragma once

#include <QMainWindow>
#include "PatientLinkedList.h"
#include "PatientQueue.h"
#include "EmergencyQueue.h"

class QLabel;
class QLineEdit;
class QTableWidget;

class MainWindow final : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void addPatient();
    void serveNextPatient();
    void completeSelectedPatient();
    void refreshTable();
    void showStatistics();

private:
    PatientLinkedList patientList;
    PatientQueue normalQueue;
    EmergencyQueue emergencyQueue;

    int nextID = 1001;
    QLineEdit *searchInput = nullptr;
    QTableWidget *patientsTable = nullptr;
    QLabel *totalLabel = nullptr;
    QLabel *waitingLabel = nullptr;
    QLabel *treatmentLabel = nullptr;
    QLabel *completedLabel = nullptr;

    void savePatients() const;
    void loadQueuesAndNextId();
    void applyApplicationStyle();
};
