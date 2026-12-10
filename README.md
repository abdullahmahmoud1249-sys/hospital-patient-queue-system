# Hospital Patient Queue System

**Course:** Data Structures (CF216)

## Team information

Team details:

1. Name: Abdailah Ali Farag  Student ID: 25030519
2. Name: Ahmad Shady  Student ID: 25030133
3. Name: ____________________  Student ID: ____________________
4. Name: ____________________  Student ID: ____________________
5. Name: ____________________  Student ID: ____________________

Group: 2
Team leader ID: 25030519

## Project idea

The system stores patient files and organizes waiting patients into urgent and regular categories. Urgent patients are called first, while FIFO order is preserved within each category. When a patient is called, their status changes to `Seen` and their file remains in the patient list. The priority category is user-entered for this educational simulation; it is not a medical assessment.

## Data structures implemented manually

- `PatientQueue`: two custom linked FIFO queues, one for urgent patients and one for regular patients.
- `PatientList`: a custom linked list that stores all patient files.

Urgent patients are served before regular patients. Both structures are implemented manually; the program does not use `queue`, `list`, or `priority_queue` from the C++ Standard Template Library.

## Operations

- Register a patient, reject duplicate IDs, and select a waiting category.
- Call the next patient and update their status.
- Search for a patient file.
- Edit a patient's name, age, and clinic.
- Delete a patient file and remove them from a waiting queue if needed.
- Display the waiting queues or all patient files.
- Validate text and numeric input, and handle empty queues and missing records.

## Complexity analysis

Let `n` be the number of patient files and `w` the number of waiting patients.

- Registration: duplicate-ID check is `O(n)`; insertion into the list and one queue is `O(1)`; extra space is `O(1)`.
- Call next patient: dequeue is `O(1)`; finding the patient file to update its status is `O(n)`; extra space is `O(1)`.
- Search or edit: `O(n)` time and `O(1)` extra space.
- Delete: `O(n)` to find the file and up to `O(w)` to remove it from a waiting queue; `O(1)` extra space.
- Display waiting queues: `O(w*n)` in this version because each queued ID is looked up in the patient list; `O(1)` extra space.
- Display all patient files: `O(n)` time and `O(1)` extra space.
- Total storage used by the data structures: `O(n+w)`.

## How to compile and run

Requires a C++11-compatible compiler. For example, with `g++`:

```text
g++ -std=c++11 -Wall -Wextra -pedantic hospital_patient_queue.cpp -o hospital_patient_queue
```

Run the resulting executable.

## Project files

- [Project report](Project_Report_Updated.pdf)
- [Presentation](Hospital_Patient_Queue_Presentation_v2.pptx)
- [Public GitHub repository](https://github.com/abdullahmahmoud1249-sys/hospital-patient-queue-system)

## Presentation split for two presenters

- **Presenter 1:** the problem and design, `Patient` and `PatientList`, registration, search, edit, delete, and linked-list complexity.
- **Presenter 2:** `PatientQueue`, urgent-first service and FIFO within each category, calling the next patient, displaying waiting patients, invalid input and empty-queue cases, and queue complexity.

Both presenters should be ready to explain the full program and answer questions about it.

## Team-size requirement from the instructions

The project sheet requires an official team of 4 to 5 students. The presentation split above is for two presenters; add the remaining team members' names and student IDs before submission.
