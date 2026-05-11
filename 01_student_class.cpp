// Q1: Student class with name, roll number, marks
// Input and display 3 objects

#include <iostream>
#include <string>
using namespace std;

class Student {
private:
    string name;
    int rollNumber;
    float marks;

public:
    void input() {
        cout << "Enter Name: ";
        cin >> name;
        cout << "Enter Roll Number: ";
        cin >> rollNumber;
        cout << "Enter Marks: ";
        cin >> marks;
    }

    void display() const {
        cout << "Name       : " << name << endl;
        cout << "Roll Number: " << rollNumber << endl;
        cout << "Marks      : " << marks << endl;
        cout << "--------------------------" << endl;
    }
};

int main() {
    Student s1, s2, s3;

    cout << "=== Enter details for Student 1 ===" << endl;
    s1.input();
    cout << "=== Enter details for Student 2 ===" << endl;
    s2.input();
    cout << "=== Enter details for Student 3 ===" << endl;
    s3.input();

    cout << "\n=== Student Records ===" << endl;
    s1.display();
    s2.display();
    s3.display();

    return 0;
}
