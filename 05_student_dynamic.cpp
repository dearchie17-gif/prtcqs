// Q5: Student class with dynamic Subject array, N students, topper

#include <iostream>
#include <string>
using namespace std;

struct Subject {
    string name;
    int marks;
};

class Student {
private:
    int roll;
    string name;
    Subject* subjects;
    int n;  // number of subjects

public:
    // Constructor — allocates dynamic memory
    Student() : roll(0), n(0), subjects(nullptr) {}

    void input(int numSubjects) {
        n = numSubjects;
        subjects = new Subject[n];
        cout << "Enter Roll No: ";    cin >> roll;
        cout << "Enter Name: ";       cin >> name;
        for (int i = 0; i < n; i++) {
            cout << "Subject " << i + 1 << " name: ";
            cin >> subjects[i].name;
            cout << "Subject " << i + 1 << " marks: ";
            cin >> subjects[i].marks;
        }
    }

    void display() const {
        cout << "\nRoll: " << roll << "  Name: " << name << endl;
        for (int i = 0; i < n; i++)
            cout << "  " << subjects[i].name << ": " << subjects[i].marks << endl;
        cout << "  Total: " << total() << "  Grade: " << grade() << endl;
    }

    int total() const {
        int sum = 0;
        for (int i = 0; i < n; i++) sum += subjects[i].marks;
        return sum;
    }

    char grade() const {
        double avg = (n > 0) ? (double)total() / n : 0;
        if (avg >= 90) return 'A';
        if (avg >= 75) return 'B';
        if (avg >= 60) return 'C';
        if (avg >= 40) return 'D';
        return 'F';
    }

    int getRoll() const { return roll; }
    string getName() const { return name; }

    // Destructor — free dynamic memory
    ~Student() {
        delete[] subjects;
    }
};

int main() {
    int N, numSub;
    cout << "Enter number of students: ";  cin >> N;
    cout << "Enter number of subjects: ";  cin >> numSub;

    Student* students = new Student[N];  // pointer to object array

    for (int i = 0; i < N; i++) {
        cout << "\n--- Student " << i + 1 << " ---" << endl;
        students[i].input(numSub);
    }

    cout << "\n===== All Student Records =====";
    for (int i = 0; i < N; i++)
        students[i].display();

    // Find topper
    int topperIdx = 0;
    for (int i = 1; i < N; i++)
        if (students[i].total() > students[topperIdx].total())
            topperIdx = i;

    cout << "\n===== Topper =====" << endl;
    students[topperIdx].display();

    delete[] students;  // free all memory
    return 0;
}
