#include <iostream>
#include <string>
#include <exception>

using namespace std;

class EmptyQueueException : public exception {
public:
    const char* what() const noexcept override {
        return "Queue is empty! No patient available to serve.";
    }
};

class Patient {
public:
    string name;
    int severity;     // 1 = Critical, 2 = Urgent, 3 = Moderate, 4 = Normal
    int arrival;

    Patient() {
        name = "";
        severity = 4;
        arrival = 0;
    }

    Patient(string n, int s, int a) {
        name = n;
        severity = s;
        arrival = a;
    }

    // Lower severity value has higher priority; tie broken by arrival order
    bool operator<(const Patient& other) const {
        if (severity != other.severity) {
            return severity < other.severity;
        }
        return arrival < other.arrival;
    }
};

template <typename T>
class PriorityQueue {
private:
    T* arr;
    int cap;
    int front;
    int count;

    void resize() {
        int newCap = cap * 2;
        cout << "\n[Resize Trace] Capacity " << cap << " full -> expanding to " << newCap << endl;

        T* temp = new T[newCap];
        for (int i = 0; i < count; i++) {
            temp[i] = arr[(front + i) % cap];
        }

        delete[] arr;
        arr = temp;
        cap = newCap;
        front = 0;
    }

public:
    PriorityQueue(int initialCap = 4) {
        cap = initialCap;
        arr = new T[cap];
        front = 0;
        count = 0;
    }

    ~PriorityQueue() {
        delete[] arr;
        cout << "[Memory Freed] Destructor released array of capacity " << cap << endl;
    }

    bool isEmpty() {
        return count == 0;
    }

    int size() {
        return count;
    }

    int capacity() {
        return cap;
    }

    void enqueue(T item) {
        if (count == cap) {
            resize();
        }

        // Shift elements in circular array to keep highest priority at front
        int i = count - 1;
        while (i >= 0) {
            int curr = (front + i) % cap;
            int next = (front + i + 1) % cap;

            if (item < arr[curr]) {
                arr[next] = arr[curr];
                i--;
            } else {
                break;
            }
        }

        arr[(front + i + 1) % cap] = item;
        count++;
    }

    T dequeue() {
        if (isEmpty()) {
            throw EmptyQueueException();
        }

        T top = arr[front];
        front = (front + 1) % cap;
        count--;
        return top;
    }

    T get(int index) {
        return arr[(front + index) % cap];
    }
};

void displayQueue(PriorityQueue<Patient>& pq) {
    if (pq.isEmpty()) {
        cout << "\nNo patients in queue.\n";
        return;
    }

    cout << "\nWaiting List (Size: " << pq.size() << "/" << pq.capacity() << "):\n";
    cout << "Name\t\tSeverity\tArrival\n";
    cout << "----------------------------------------\n";
    for (int i = 0; i < pq.size(); i++) {
        Patient p = pq.get(i);
        cout << p.name << "\t\t" << p.severity << "\t\t" << p.arrival << "\n";
    }
}

void demoTenPatients() {
    cout << "\n--- Running 10-Patient Triage Demo (Start Capacity = 4) ---\n";
    PriorityQueue<Patient> pq(4);

    Patient data[10] = {
        Patient("Rohan",  3, 1),
        Patient("Meera",  1, 2),
        Patient("Amit",   4, 3),
        Patient("Sneha",  2, 4),
        Patient("Vikram", 1, 5),
        Patient("Pooja",  3, 6),
        Patient("Karan",  1, 7),
        Patient("Neha",   2, 8),
        Patient("Arjun",  4, 9),
        Patient("Sunita", 2, 10)
    };

    for (int i = 0; i < 10; i++) {
        cout << "Admitting: " << data[i].name << " (Severity " << data[i].severity << ")\n";
        pq.enqueue(data[i]);
    }

    displayQueue(pq);

    cout << "\n--- Serving Patients in Priority Order ---\n";
    while (!pq.isEmpty()) {
        Patient p = pq.dequeue();
        cout << "Served: " << p.name << " (Severity: " << p.severity << ", Arrival: " << p.arrival << ")\n";
    }

    cout << "\n--- Checking Empty Queue Exception ---\n";
    try {
        pq.dequeue();
    } catch (EmptyQueueException& e) {
        cout << "Caught Exception: " << e.what() << "\n";
    }
}

int main() {
    PriorityQueue<Patient> triage(4);
    int arrivalCount = 1;
    int ch;

    while (true) {
        cout << "\n=== Emergency Triage System ===\n";
        cout << "1. Run 10-Patient Demo\n";
        cout << "2. Add Patient\n";
        cout << "3. Serve Next Patient\n";
        cout << "4. View Queue\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> ch;

        switch (ch) {
            case 1:
                demoTenPatients();
                break;

            case 2: {
                string name;
                int sev;
                cout << "Enter patient name: ";
                cin >> ws;
                getline(cin, name);
                cout << "Enter severity (1-Critical, 2-Urgent, 3-Moderate, 4-Normal): ";
                cin >> sev;

                if (sev < 1 || sev > 4) {
                    cout << "Invalid severity, defaulting to 4.\n";
                    sev = 4;
                }

                triage.enqueue(Patient(name, sev, arrivalCount++));
                cout << "Patient added.\n";
                break;
            }

            case 3:
                try {
                    Patient p = triage.dequeue();
                    cout << "Serving -> " << p.name << " (Severity: " << p.severity << ")\n";
                } catch (EmptyQueueException& e) {
                    cout << e.what() << "\n";
                }
                break;

            case 4:
                displayQueue(triage);
                break;

            case 5:
                return 0;

            default:
                cout << "Invalid option!\n";
        }
    }
}