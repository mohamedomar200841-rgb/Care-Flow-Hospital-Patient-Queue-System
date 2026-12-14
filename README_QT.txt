CAREFLOW — HOSPITAL PATIENT QUEUE SYSTEM
========================================
A Qt Widgets desktop application built with C++17 and CMake.

OPEN IN QT CREATOR
1. Extract this ZIP to a normal writable folder.
2. Open Qt Creator.
3. Select File > Open File or Project.
4. Open CMakeLists.txt from this extracted folder.
5. Select Desktop Qt 6.12.1 MinGW 64-bit (or another installed Desktop Qt Widgets kit).
6. Keep Debug selected and click Configure Project.
7. Click Build (hammer icon) and then Run (green triangle).

APPLICATION FEATURES
- Professional CareFlow dashboard with patient overview cards.
- Register a patient with name, age, phone, department and priority.
- Critical and Emergency patients are served before Normal patients.
- Emergency patients are ordered by priority; equal-priority patients retain FIFO order.
- Serve the next waiting patient and mark the patient In Treatment.
- Complete treatment for a selected patient.
- Search records by ID, name, phone, department, priority or status.
- Live patient counters and priority statistics.
- Patient records are stored in Patients.txt beside the application executable.

PROJECT STRUCTURE
- main.cpp: application entry point.
- mainwindow.h / mainwindow.cpp: Qt dashboard and user interactions.
- Patient.h / Patient.cpp: patient data model.
- PatientLinkedList.*: linked-list patient record storage and file persistence.
- PatientQueue.*: FIFO queue for Normal patients.
- EmergencyQueue.*: priority queue for Emergency and Critical patients.
- CMakeLists.txt: build configuration.

NOTES
- This is the Qt Widgets GUI version of the data-structures project.
- A Desktop Qt Widgets kit and compatible C++ compiler must be installed.
- The build has not been verified on the target Windows machine; configure/build there in Qt Creator.
- Keep Patients.txt in the same folder as the built executable so records persist between runs.
