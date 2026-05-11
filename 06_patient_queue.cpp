// Q6: PatientQueue using linked list with severity-based priority

#include <iostream>
#include <string>
using namespace std;

struct Node {
    int id;
    string name;
    int severity;   // higher = more urgent
    Node* next;

    Node(int i, const string& n, int s)
        : id(i), name(n), severity(s), next(nullptr) {}
};

class PatientQueue {
private:
    Node* front;

public:
    PatientQueue() : front(nullptr) {}

    // Enqueue: insert by descending severity (highest first)
    void enqueue(int id, const string& name, int severity) {
        Node* newNode = new Node(id, name, severity);

        // Insert at head if queue empty or new node has higher priority
        if (!front || severity > front->severity) {
            newNode->next = front;
            front = newNode;
            return;
        }

        // Find correct position
        Node* curr = front;
        while (curr->next && curr->next->severity >= severity)
            curr = curr->next;

        newNode->next = curr->next;
        curr->next = newNode;
    }

    // Dequeue: remove the highest priority patient
    void dequeue() {
        if (!front) {
            cout << "Queue is empty. No patient to treat." << endl;
            return;
        }
        Node* temp = front;
        cout << "Treating Patient: " << temp->name
             << " (ID: " << temp->id
             << ", Severity: " << temp->severity << ")" << endl;
        front = front->next;
        delete temp;
    }

    void display() const {
        if (!front) { cout << "Queue is empty." << endl; return; }
        cout << "\n--- Patient Queue (Highest Priority First) ---" << endl;
        Node* curr = front;
        while (curr) {
            cout << "ID: " << curr->id
                 << "  Name: " << curr->name
                 << "  Severity: " << curr->severity << endl;
            curr = curr->next;
        }
        cout << "----------------------------------------------" << endl;
    }

    ~PatientQueue() {
        while (front) {
            Node* temp = front;
            front = front->next;
            delete temp;
        }
    }
};

int main() {
    PatientQueue pq;

    pq.enqueue(1, "Alice", 5);
    pq.enqueue(2, "Bob",   9);
    pq.enqueue(3, "Carol", 3);
    pq.enqueue(4, "Dave",  7);

    pq.display();

    cout << "\n--- Treating patients ---" << endl;
    pq.dequeue();
    pq.dequeue();

    pq.display();

    return 0;
}
