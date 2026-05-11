// Q3: Employee class with private salary, getter/setter, validation

#include <iostream>
#include <string>
using namespace std;

class Employee {
private:
    string name;
    int empId;
    double salary;  // private — cannot be accessed directly

public:
    Employee(int id, const string& n) : empId(id), name(n), salary(0.0) {}

    // Setter with validation
    void setSalary(double s) {
        if (s < 0) {
            cout << "Error: Salary cannot be negative!" << endl;
        } else {
            salary = s;
        }
    }

    // Getter
    double getSalary() const {
        return salary;
    }

    void display() const {
        cout << "Employee ID  : " << empId << endl;
        cout << "Name         : " << name << endl;
        cout << "Salary       : Rs. " << salary << endl;
        cout << "--------------------------" << endl;
    }
};

int main() {
    Employee e1(1001, "Alice");
    e1.setSalary(75000.0);
    e1.display();

    Employee e2(1002, "Bob");
    e2.setSalary(-5000.0);  // Should trigger validation error
    e2.setSalary(60000.0);
    e2.display();

    cout << "Bob's salary via getter: " << e2.getSalary() << endl;

    return 0;
}
