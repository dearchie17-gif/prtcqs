// USE CASE 1: Student Record Management System

#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Student {
protected:
    int roll_number;
    string name;
    vector<float> marks;

public:
    // Default constructor
    Student() : roll_number(0), name("Unknown") {}

    // Constructor with full info
    Student(int roll, const string& n, const vector<float>& m)
        : roll_number(roll), name(n), marks(m) {}

    // Constructor with only roll number
    explicit Student(int roll) : roll_number(roll), name("TBD") {}

    virtual ~Student() {}

    virtual void addStudent(int roll, const string& n, const vector<float>& m) {
        roll_number = roll;
        name = n;
        marks = m;
    }

    // Overloaded addStudent — add just name
    virtual void addStudent(const string& n) {
        name = n;
    }

    void modifyStudent(const string& newName, const vector<float>& newMarks) {
        name = newName;
        marks = newMarks;
    }

    virtual void displayStudent() const {
        cout << "Roll: " << roll_number << "  Name: " << name << endl;
        cout << "Marks: ";
        for (float m : marks) cout << m << " ";
        cout << endl;
        cout << "Average: " << calculateAverage() << endl;
        cout << "----------------------------" << endl;
    }

    float calculateAverage() const {
        if (marks.empty()) return 0.0f;
        float sum = 0;
        for (float m : marks) sum += m;
        return sum / marks.size();
    }

    int getRoll() const { return roll_number; }
};

// Subclass: UndergraduateStudent
class UndergraduateStudent : public Student {
    string program;
public:
    UndergraduateStudent(int roll, const string& n, const vector<float>& m, const string& prog)
        : Student(roll, n, m), program(prog) {}

    void displayStudent() const override {
        cout << "[UG] ";
        Student::displayStudent();
        cout << "Program: " << program << endl;
        cout << "----------------------------" << endl;
    }
};

// Subclass: GraduateStudent
class GraduateStudent : public Student {
    string researchTopic;
public:
    GraduateStudent(int roll, const string& n, const vector<float>& m, const string& topic)
        : Student(roll, n, m), researchTopic(topic) {}

    void displayStudent() const override {
        cout << "[PG] ";
        Student::displayStudent();
        cout << "Research: " << researchTopic << endl;
        cout << "----------------------------" << endl;
    }
};

int main() {
    vector<Student*> records;

    records.push_back(new UndergraduateStudent(1, "Alice", {85, 90, 78}, "B.Tech_CSE"));
    records.push_back(new GraduateStudent(2, "Bob", {92, 88, 95}, "Machine_Learning"));
    records.push_back(new UndergraduateStudent(3, "Carol", {70, 65, 80}, "B.Tech_ECE"));

    cout << "=== All Student Records ===" << endl;
    for (auto s : records)
        s->displayStudent();

    // Modify a student
    records[2]->modifyStudent("Carol_Updated", {75, 70, 85});
    cout << "\n=== After Modification ===" << endl;
    records[2]->displayStudent();

    // Find student by roll
    int searchRoll = 2;
    cout << "\n=== Searching Roll " << searchRoll << " ===" << endl;
    for (auto s : records) {
        if (s->getRoll() == searchRoll) {
            s->displayStudent();
            break;
        }
    }

    for (auto s : records) delete s;
    return 0;
}
