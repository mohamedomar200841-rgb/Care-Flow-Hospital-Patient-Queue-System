#include "mainwindow.h"

#include <QAbstractItemView>
#include <QCoreApplication>
#include <QColor>
#include <QDir>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QComboBox>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <algorithm>

namespace {
QString dataFilePath()
{
    return QDir(QCoreApplication::applicationDirPath()).filePath("Patients.txt");
}

QString priorityText(int priority)
{
    switch (priority) {
    case 3: return "Critical";
    case 2: return "Emergency";
    default: return "Normal";
    }
}

QTableWidgetItem *makeCell(const QString &text, Qt::Alignment alignment = Qt::AlignVCenter | Qt::AlignLeft)
{
    auto *item = new QTableWidgetItem(text);
    item->setTextAlignment(alignment);
    item->setFlags(item->flags() & ~Qt::ItemIsEditable);
    return item;
}
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("CareFlow | Hospital Patient Queue System");
    setMinimumSize(1000, 680);
    resize(1240, 790);

    loadQueuesAndNextId();

    auto *central = new QWidget(this);
    auto *root = new QVBoxLayout(central);
    root->setContentsMargins(30, 26, 30, 24);
    root->setSpacing(18);

    // Header
    auto *header = new QHBoxLayout;
    auto *brand = new QVBoxLayout;
    auto *title = new QLabel("CareFlow", central);
    title->setObjectName("pageTitle");
    auto *subtitle = new QLabel("HOSPITAL PATIENT QUEUE MANAGEMENT", central);
    subtitle->setObjectName("pageSubtitle");
    brand->addWidget(title);
    brand->addWidget(subtitle);
    header->addLayout(brand);
    header->addStretch();

    auto *systemBadge = new QLabel("●  SYSTEM READY", central);
    systemBadge->setObjectName("systemBadge");
    header->addWidget(systemBadge, 0, Qt::AlignVCenter);
    root->addLayout(header);

    auto *intro = new QLabel("Patient overview", central);
    intro->setObjectName("sectionTitle");
    root->addWidget(intro);

    // Summary cards
    auto *summary = new QHBoxLayout;
    summary->setSpacing(14);
    totalLabel = new QLabel(central);
    waitingLabel = new QLabel(central);
    treatmentLabel = new QLabel(central);
    completedLabel = new QLabel(central);
    const QStringList cardNames = {"totalCard", "waitingCard", "treatmentCard", "completedCard"};
    const QList<QLabel *> cards = {totalLabel, waitingLabel, treatmentLabel, completedLabel};
    for (int i = 0; i < cards.size(); ++i) {
        cards[i]->setObjectName(cardNames[i]);
        cards[i]->setMinimumHeight(88);
        cards[i]->setAlignment(Qt::AlignCenter);
        summary->addWidget(cards[i]);
    }
    root->addLayout(summary);

    // Action toolbar
    auto *toolbar = new QHBoxLayout;
    toolbar->setSpacing(10);
    auto *addButton = new QPushButton("＋  Add patient", central);
    auto *serveButton = new QPushButton("▶  Serve next", central);
    auto *completeButton = new QPushButton("✓  Complete treatment", central);
    auto *statsButton = new QPushButton("▦  Statistics", central);
    auto *refreshButton = new QPushButton("↻", central);
    addButton->setObjectName("primaryButton");
    serveButton->setObjectName("successButton");
    completeButton->setObjectName("secondaryButton");
    statsButton->setObjectName("secondaryButton");
    refreshButton->setObjectName("iconButton");
    refreshButton->setToolTip("Refresh patient records");
    for (QPushButton *button : {addButton, serveButton, completeButton, statsButton, refreshButton})
        toolbar->addWidget(button);
    toolbar->addStretch();
    root->addLayout(toolbar);

    // Patient records and search
    auto *recordsHeader = new QHBoxLayout;
    auto *recordsTitle = new QLabel("Patient records", central);
    recordsTitle->setObjectName("sectionTitle");
    recordsHeader->addWidget(recordsTitle);
    recordsHeader->addStretch();
    searchInput = new QLineEdit(central);
    searchInput->setObjectName("searchInput");
    searchInput->setPlaceholderText("Search by name, ID, department or status...");
    searchInput->setClearButtonEnabled(true);
    searchInput->setMinimumWidth(310);
    recordsHeader->addWidget(searchInput);
    root->addLayout(recordsHeader);

    patientsTable = new QTableWidget(0, 7, central);
    patientsTable->setObjectName("patientsTable");
    patientsTable->setHorizontalHeaderLabels({"PATIENT ID", "PATIENT NAME", "AGE", "PHONE", "DEPARTMENT", "PRIORITY", "STATUS"});
    patientsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    patientsTable->verticalHeader()->setVisible(false);
    patientsTable->verticalHeader()->setDefaultSectionSize(42);
    patientsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    patientsTable->setSelectionMode(QAbstractItemView::SingleSelection);
    patientsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    patientsTable->setAlternatingRowColors(true);
    patientsTable->setShowGrid(false);
    patientsTable->setFocusPolicy(Qt::NoFocus);
    root->addWidget(patientsTable, 1);

    auto *footer = new QLabel("Priority policy: Critical  →  Emergency  →  Normal     |     Records are stored locally in Patients.txt", central);
    footer->setObjectName("footer");
    footer->setAlignment(Qt::AlignCenter);
    root->addWidget(footer);

    setCentralWidget(central);
    applyApplicationStyle();

    connect(addButton, &QPushButton::clicked, this, &MainWindow::addPatient);
    connect(serveButton, &QPushButton::clicked, this, &MainWindow::serveNextPatient);
    connect(completeButton, &QPushButton::clicked, this, &MainWindow::completeSelectedPatient);
    connect(refreshButton, &QPushButton::clicked, this, &MainWindow::refreshTable);
    connect(statsButton, &QPushButton::clicked, this, &MainWindow::showStatistics);
    connect(searchInput, &QLineEdit::textChanged, this, &MainWindow::refreshTable);

    refreshTable();
}

void MainWindow::applyApplicationStyle()
{
    setStyleSheet(R"(
        QMainWindow, QWidget {
            background: #f3f6fb;
            color: #172b4d;
            font-family: "Segoe UI";
            font-size: 10pt;
        }
        QLabel#pageTitle { color: #12345a; font-size: 27pt; font-weight: 800; letter-spacing: 0.5px; }
        QLabel#pageSubtitle { color: #718096; font-size: 8pt; font-weight: 700; letter-spacing: 2px; }
        QLabel#systemBadge { background: #e6f6ef; color: #16845b; border: 1px solid #b9e8d2; border-radius: 14px; padding: 8px 13px; font-size: 8pt; font-weight: 800; }
        QLabel#sectionTitle { color: #173b63; font-size: 15pt; font-weight: 750; }
        QLabel#totalCard, QLabel#waitingCard, QLabel#treatmentCard, QLabel#completedCard {
            background: #ffffff; border: 1px solid #e2e9f2; border-radius: 13px;
            padding: 15px; font-size: 12pt; font-weight: 750;
        }
        QLabel#totalCard { border-top: 4px solid #3977b9; }
        QLabel#waitingCard { border-top: 4px solid #e3a13a; }
        QLabel#treatmentCard { border-top: 4px solid #8266c7; }
        QLabel#completedCard { border-top: 4px solid #2a9d75; }
        QPushButton { border: 0; border-radius: 8px; padding: 11px 16px; font-weight: 700; min-height: 20px; }
        QPushButton#primaryButton { background: #1769aa; color: white; }
        QPushButton#primaryButton:hover { background: #12578f; }
        QPushButton#successButton { background: #16845b; color: white; }
        QPushButton#successButton:hover { background: #116d4a; }
        QPushButton#secondaryButton { background: #e7eef7; color: #244768; }
        QPushButton#secondaryButton:hover { background: #d8e4f1; }
        QPushButton#iconButton { background: #ffffff; color: #315575; border: 1px solid #dce5ef; font-size: 16pt; min-width: 42px; max-width: 42px; }
        QLineEdit { background: #ffffff; border: 1px solid #d8e2ed; border-radius: 8px; padding: 10px 12px; selection-background-color: #1769aa; }
        QLineEdit:focus { border: 1px solid #4a91ca; }
        QTableWidget#patientsTable { background: #ffffff; alternate-background-color: #f7f9fc; border: 1px solid #e1e8f0; border-radius: 10px; padding: 5px; }
        QTableWidget::item { padding: 8px; border-bottom: 1px solid #edf1f6; }
        QTableWidget::item:selected { background: #e4f0fb; color: #173b63; }
        QHeaderView::section { background: #eaf0f7; color: #526b84; padding: 12px 8px; border: 0; font-size: 8pt; font-weight: 800; }
        QLabel#footer { color: #718096; font-size: 8pt; padding: 7px; }
        QDialog { background: #f7f9fc; }
        QDialog QLabel { color: #243b53; }
        QDialog QLineEdit, QDialog QSpinBox, QDialog QComboBox { background: white; border: 1px solid #d7e1ec; border-radius: 6px; padding: 7px; min-width: 180px; }
        QDialogButtonBox QPushButton { background: #1769aa; color: white; min-width: 90px; }
    )");
}

void MainWindow::loadQueuesAndNextId()
{
    patientList.loadFromFile(dataFilePath().toStdString());
    Patient patient{};
    for (int index = 0; index < patientList.getSize(); ++index) {
        if (!patientList.getPatientAt(index, patient))
            continue;
        nextID = std::max(nextID, patient.id + 1);
        if (patient.status == "Waiting") {
            if (patient.priority == 1)
                normalQueue.enqueue(patient);
            else
                emergencyQueue.enqueue(patient);
        }
    }
}

void MainWindow::savePatients() const
{
    patientList.saveToFile(dataFilePath().toStdString());
}

void MainWindow::addPatient()
{
    QDialog dialog(this);
    dialog.setWindowTitle("Register a new patient");
    dialog.setMinimumWidth(430);

    auto *form = new QFormLayout(&dialog);
    form->setContentsMargins(22, 22, 22, 18);
    form->setSpacing(13);

    auto *name = new QLineEdit(&dialog);
    auto *age = new QSpinBox(&dialog);
    auto *phone = new QLineEdit(&dialog);
    auto *department = new QLineEdit(&dialog);
    auto *priority = new QComboBox(&dialog);
    age->setRange(1, 120);
    age->setValue(25);
    phone->setMaxLength(20);
    priority->addItem("Normal", 1);
    priority->addItem("Emergency", 2);
    priority->addItem("Critical", 3);

    form->addRow("Patient name", name);
    form->addRow("Age", age);
    form->addRow("Phone number", phone);
    form->addRow("Department", department);
    form->addRow("Priority level", priority);

    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel, &dialog);
    form->addRow(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted)
        return;

    if (name->text().trimmed().isEmpty() || department->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Missing information", "Please enter the patient's name and department.");
        return;
    }

    Patient patient{};
    patient.id = nextID++;
    patient.name = name->text().trimmed().toStdString();
    patient.age = age->value();
    patient.phone = phone->text().trimmed().toStdString();
    patient.department = department->text().trimmed().toStdString();
    patient.priority = priority->currentData().toInt();
    patient.status = "Waiting";

    patientList.addPatient(patient);
    if (patient.priority == 1)
        normalQueue.enqueue(patient);
    else
        emergencyQueue.enqueue(patient);

    savePatients();
    refreshTable();
    QMessageBox::information(this, "Registration complete",
                             QString("Patient registered successfully.\nPatient ID: %1").arg(patient.id));
}

void MainWindow::serveNextPatient()
{
    Patient patient{};
    bool found = false;
    if (!emergencyQueue.isEmpty())
        found = emergencyQueue.dequeue(patient);
    else if (!normalQueue.isEmpty())
        found = normalQueue.dequeue(patient);

    if (!found) {
        QMessageBox::information(this, "Queue is empty", "There are no patients waiting to be served.");
        return;
    }

    if (Patient *record = patientList.searchPatient(patient.id))
        record->status = "In Treatment";

    savePatients();
    refreshTable();
    QMessageBox::information(this, "Now serving",
        QString("%1\nPatient ID: %2\nDepartment: %3\nPriority: %4")
            .arg(QString::fromStdString(patient.name))
            .arg(patient.id)
            .arg(QString::fromStdString(patient.department))
            .arg(priorityText(patient.priority)));
}

void MainWindow::completeSelectedPatient()
{
    const int row = patientsTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Select a patient", "Choose a patient record from the table first.");
        return;
    }

    const int id = patientsTable->item(row, 0)->text().toInt();
    Patient *patient = patientList.searchPatient(id);
    if (!patient || patient->status != "In Treatment") {
        QMessageBox::warning(this, "Action not available", "The selected patient is not currently in treatment.");
        return;
    }

    patient->status = "Completed";
    savePatients();
    refreshTable();
    QMessageBox::information(this, "Treatment completed", "The patient's status is now Completed.");
}

void MainWindow::refreshTable()
{
    patientsTable->setRowCount(0);
    const QString query = searchInput ? searchInput->text().trimmed().toLower() : QString{};
    int waiting = 0;
    int inTreatment = 0;
    int completed = 0;

    Patient patient{};
    for (int index = 0; index < patientList.getSize(); ++index) {
        if (!patientList.getPatientAt(index, patient))
            continue;

        const QString name = QString::fromStdString(patient.name);
        const QString phone = QString::fromStdString(patient.phone);
        const QString department = QString::fromStdString(patient.department);
        const QString status = QString::fromStdString(patient.status);
        const QString id = QString::number(patient.id);
        const QString priority = priorityText(patient.priority);
        const QString searchable = (id + " " + name + " " + phone + " " + department + " " + status + " " + priority).toLower();

        if (!query.isEmpty() && !searchable.contains(query))
            continue;

        const int row = patientsTable->rowCount();
        patientsTable->insertRow(row);
        patientsTable->setItem(row, 0, makeCell(id, Qt::AlignCenter));
        patientsTable->setItem(row, 1, makeCell(name));
        patientsTable->setItem(row, 2, makeCell(QString::number(patient.age), Qt::AlignCenter));
        patientsTable->setItem(row, 3, makeCell(phone));
        patientsTable->setItem(row, 4, makeCell(department));
        patientsTable->setItem(row, 5, makeCell(priority, Qt::AlignCenter));
        patientsTable->setItem(row, 6, makeCell(status, Qt::AlignCenter));

        if (patient.priority == 3)
            patientsTable->item(row, 5)->setForeground(QColor("#b42318"));
        else if (patient.priority == 2)
            patientsTable->item(row, 5)->setForeground(QColor("#b66a12"));
        else
            patientsTable->item(row, 5)->setForeground(QColor("#2871a8"));

        if (patient.status == "Waiting") ++waiting;
        else if (patient.status == "In Treatment") ++inTreatment;
        else if (patient.status == "Completed") ++completed;
    }

    totalLabel->setText(QString("TOTAL PATIENTS\n%1").arg(patientList.getSize()));
    waitingLabel->setText(QString("WAITING\n%1").arg(waiting));
    treatmentLabel->setText(QString("IN TREATMENT\n%1").arg(inTreatment));
    completedLabel->setText(QString("COMPLETED\n%1").arg(completed));
}

void MainWindow::showStatistics()
{
    int normal = 0;
    int emergency = 0;
    int critical = 0;
    Patient patient{};
    for (int index = 0; index < patientList.getSize(); ++index) {
        if (!patientList.getPatientAt(index, patient))
            continue;
        if (patient.priority == 3) ++critical;
        else if (patient.priority == 2) ++emergency;
        else ++normal;
    }

    QMessageBox::information(this, "Hospital statistics",
        QString("Total registered: %1\nNormal priority: %2\nEmergency priority: %3\nCritical priority: %4\n\nWaiting in priority queue: %5\nWaiting in normal queue: %6")
            .arg(patientList.getSize())
            .arg(normal)
            .arg(emergency)
            .arg(critical)
            .arg(emergencyQueue.getSize())
            .arg(normalQueue.getSize()));
}
