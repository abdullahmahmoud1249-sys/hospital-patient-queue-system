#include <iostream>
#include <string>
#include <limits>
#include <cctype>

using namespace std;

// One patient record stored in the linked list.
struct Patient {
    int id;
    string name;
    int age;
    string clinic;
    bool urgent;
    bool waiting;
};

// Custom linked list: keeps all patient files, including patients already seen.
class PatientList {
private:
    struct Node {
        Patient data;
        Node* next;
        explicit Node(const Patient& patient) : data(patient), next(nullptr) {}
    };

    Node* head;
    Node* tail;

public:
    PatientList() : head(nullptr), tail(nullptr) {}

    ~PatientList() {
        while (head != nullptr) {
            Node* oldHead = head;
            head = head->next;
            delete oldHead;
        }
    }

    Patient* find(int id) {
        for (Node* current = head; current != nullptr; current = current->next) {
            if (current->data.id == id) return &current->data;
        }
        return nullptr;
    }

    const Patient* find(int id) const {
        for (Node* current = head; current != nullptr; current = current->next) {
            if (current->data.id == id) return &current->data;
        }
        return nullptr;
    }

    bool add(const Patient& patient) {
        if (find(patient.id) != nullptr) return false;
        Node* node = new Node(patient);
        if (head == nullptr) head = tail = node;
        else {
            tail->next = node;
            tail = node;
        }
        return true;
    }

    bool remove(int id) {
        Node* previous = nullptr;
        Node* current = head;
        while (current != nullptr && current->data.id != id) {
            previous = current;
            current = current->next;
        }
        if (current == nullptr) return false;
        if (previous == nullptr) head = current->next;
        else previous->next = current->next;
        if (tail == current) tail = previous;
        delete current;
        return true;
    }

    void displayAll() const {
        if (head == nullptr) {
            cout << "No patient records.\n";
            return;
        }
        cout << "\nAll patient records:\n";
        for (Node* current = head; current != nullptr; current = current->next) {
            printPatient(current->data);
        }
    }

    static void printPatient(const Patient& patient) {
        cout << "ID: " << patient.id << " | Name: " << patient.name
             << " | Age: " << patient.age << " | Clinic: " << patient.clinic
             << " | Priority: " << (patient.urgent ? "Urgent" : "Regular")
             << " | Status: " << (patient.waiting ? "Waiting" : "Seen") << '\n';
    }
};

// Custom FIFO queue: stores patient IDs in order of registration.
class PatientQueue {
private:
    struct Node {
        int patientId;
        Node* next;
        explicit Node(int id) : patientId(id), next(nullptr) {}
    };

    struct Lane {
        Node* front;
        Node* rear;
        Lane() : front(nullptr), rear(nullptr) {}
    } urgentLane, regularLane;

    static bool laneEmpty(const Lane& lane) { return lane.front == nullptr; }

    static void enqueueTo(Lane& lane, int id) {
        Node* node = new Node(id);
        if (lane.rear == nullptr) lane.front = lane.rear = node;
        else {
            lane.rear->next = node;
            lane.rear = node;
        }
    }

    static bool dequeueFrom(Lane& lane, int& id) {
        if (laneEmpty(lane)) return false;
        Node* oldFront = lane.front;
        id = oldFront->patientId;
        lane.front = lane.front->next;
        if (lane.front == nullptr) lane.rear = nullptr;
        delete oldFront;
        return true;
    }

    static bool removeFrom(Lane& lane, int id) {
        Node* previous = nullptr;
        Node* current = lane.front;
        while (current != nullptr && current->patientId != id) {
            previous = current;
            current = current->next;
        }
        if (current == nullptr) return false;
        if (previous == nullptr) lane.front = current->next;
        else previous->next = current->next;
        if (lane.rear == current) lane.rear = previous;
        delete current;
        return true;
    }

    static void displayLane(const Lane& lane, const PatientList& patients) {
        for (Node* current = lane.front; current != nullptr; current = current->next) {
            const Patient* patient = patients.find(current->patientId);
            if (patient != nullptr) PatientList::printPatient(*patient);
        }
    }

public:
    ~PatientQueue() {
        int ignored;
        while (dequeue(ignored)) {}
    }

    bool isEmpty() const { return laneEmpty(urgentLane) && laneEmpty(regularLane); }

    void enqueue(int id, bool urgent) {
        if (urgent) enqueueTo(urgentLane, id);
        else enqueueTo(regularLane, id);
    }

    bool dequeue(int& id) {
        if (!laneEmpty(urgentLane)) return dequeueFrom(urgentLane, id);
        return dequeueFrom(regularLane, id);
    }

    // Used when deleting a patient file that is still waiting.
    bool remove(int id) {
        if (removeFrom(urgentLane, id)) return true;
        return removeFrom(regularLane, id);
    }

    void display(const PatientList& patients) const {
        if (isEmpty()) {
            cout << "The waiting queue is empty.\n";
            return;
        }
        cout << "\nWaiting queue (urgent first; FIFO within each priority):\n";
        displayLane(urgentLane, patients);
        displayLane(regularLane, patients);
    }
};

int readInt(const string& prompt, int minimum) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minimum) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Enter a whole number >= " << minimum << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readText(const string& prompt) {
    string value;
    while (true) {
        cout << prompt;
        getline(cin, value);
        bool hasNonSpace = false;
        for (char character : value) {
            if (!isspace(static_cast<unsigned char>(character))) {
                hasNonSpace = true;
                break;
            }
        }
        if (hasNonSpace) return value;
        cout << "This field cannot be empty.\n";
    }
}

void registerPatient(PatientList& patients, PatientQueue& waitingQueue) {
    Patient patient;
    patient.id = readInt("Patient ID (positive number): ", 1);
    if (patients.find(patient.id) != nullptr) {
        cout << "A patient with this ID already exists.\n";
        return;
    }
    patient.name = readText("Patient name: ");
    patient.age = readInt("Age (0 or more): ", 0);
    patient.clinic = readText("Clinic: ");
    int priority = readInt("Priority (1 = urgent, 2 = regular): ", 1);
    while (priority > 2) {
        cout << "Choose 1 for urgent or 2 for regular.\n";
        priority = readInt("Priority (1 = urgent, 2 = regular): ", 1);
    }
    patient.urgent = (priority == 1);
    patient.waiting = true;

    patients.add(patient);
    waitingQueue.enqueue(patient.id, patient.urgent);
    cout << "Patient registered and added to the end of the waiting queue.\n";
}

void callNextPatient(PatientList& patients, PatientQueue& waitingQueue) {
    int id;
    if (!waitingQueue.dequeue(id)) {
        cout << "There are no patients waiting.\n";
        return;
    }
    Patient* patient = patients.find(id);
    if (patient == nullptr) {
        cout << "Queue data error: the patient record was not found.\n";
        return;
    }
    patient->waiting = false;
    cout << "Now calling: ";
    PatientList::printPatient(*patient);
}

void searchPatient(PatientList& patients) {
    int id = readInt("Enter patient ID to search: ", 1);
    Patient* patient = patients.find(id);
    if (patient == nullptr) cout << "Patient not found.\n";
    else PatientList::printPatient(*patient);
}

void editPatient(PatientList& patients) {
    int id = readInt("Enter patient ID to edit: ", 1);
    Patient* patient = patients.find(id);
    if (patient == nullptr) {
        cout << "Patient not found.\n";
        return;
    }
    cout << "Enter the updated information.\n";
    patient->name = readText("New name: ");
    patient->age = readInt("New age (0 or more): ", 0);
    patient->clinic = readText("New clinic: ");
    cout << "Patient record updated.\n";
}

void deletePatient(PatientList& patients, PatientQueue& waitingQueue) {
    int id = readInt("Enter patient ID to delete: ", 1);
    Patient* patient = patients.find(id);
    if (patient == nullptr) {
        cout << "Patient not found.\n";
        return;
    }
    if (patient->waiting) waitingQueue.remove(id);
    patients.remove(id);
    cout << "Patient record deleted.\n";
}

void showMenu() {
    cout << "\n=== Hospital Patient Queue System ===\n"
         << "1. Register a patient\n"
         << "2. Call the next patient\n"
         << "3. Search patient file\n"
         << "4. Edit patient file\n"
         << "5. Delete patient file\n"
         << "6. Display waiting queue\n"
         << "7. Display all patient records\n"
         << "0. Exit\n";
}

int main() {
    PatientList patients;
    PatientQueue waitingQueue;
    int choice;

    do {
        showMenu();
        choice = readInt("Choose an operation: ", 0);
        switch (choice) {
            case 1: registerPatient(patients, waitingQueue); break;
            case 2: callNextPatient(patients, waitingQueue); break;
            case 3: searchPatient(patients); break;
            case 4: editPatient(patients); break;
            case 5: deletePatient(patients, waitingQueue); break;
            case 6: waitingQueue.display(patients); break;
            case 7: patients.displayAll(); break;
            case 0: cout << "Goodbye.\n"; break;
            default: cout << "Choose a number from the menu.\n";
        }
    } while (choice != 0);

    return 0;
}
