// USE CASE 2: Employee Salary Management System with File Handling

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>
using namespace std;

class Employee {
private:
    int employee_id;
    string name;
    double base_salary;
    double bonus;
    double deduction;

public:
    Employee() : employee_id(0), base_salary(0), bonus(0), deduction(0) {}

    Employee(int id, const string& n, double sal, double bon = 0, double ded = 0)
        : employee_id(id), name(n), base_salary(sal), bonus(bon), deduction(ded) {}

    double calculateSalary() const {
        double net = base_salary + bonus - deduction;
        return (net < 0) ? 0 : net;
    }

    void display() const {
        cout << "ID: " << employee_id
             << "  Name: " << name
             << "  Base: " << base_salary
             << "  Bonus: " << bonus
             << "  Deduction: " << deduction
             << "  Net Salary: " << calculateSalary() << endl;
    }

    int getId() const { return employee_id; }
    string getName() const { return name; }

    // Serialize to file: id name base bonus deduction
    void writeToStream(ofstream& out) const {
        out << employee_id << " " << name << " "
            << base_salary << " " << bonus << " " << deduction << "\n";
    }

    // Deserialize from file
    bool readFromStream(ifstream& in) {
        return (bool)(in >> employee_id >> name >> base_salary >> bonus >> deduction);
    }
};

void loadEmployees(const string& filename, vector<Employee>& employees) {
    ifstream in(filename);
    if (!in) throw runtime_error("Cannot open file: " + filename);
    Employee e;
    while (e.readFromStream(in))
        employees.push_back(e);
    cout << "Loaded " << employees.size() << " employee(s) from " << filename << endl;
}

void saveEmployees(const string& filename, const vector<Employee>& employees) {
    ofstream out(filename);
    if (!out) throw runtime_error("Cannot write file: " + filename);
    for (const auto& e : employees)
        e.writeToStream(out);
    cout << "Saved " << employees.size() << " employee(s) to " << filename << endl;
}

int main() {
    const string filename = "employees.txt";

    // Create initial data
    {
        ofstream out(filename);
        out << "101 Alice  50000 5000 2000\n";
        out << "102 Bob    45000 3000 1500\n";
        out << "103 Carol  60000 8000 2500\n";
    }

    vector<Employee> employees;

    try {
        loadEmployees(filename, employees);

        cout << "\n=== Employee Salary Report ===" << endl;
        for (auto& e : employees)
            e.display();

        // Apply a bonus update and save back
        employees[0] = Employee(101, "Alice", 50000, 7000, 2000); // raise bonus
        saveEmployees(filename, employees);

        cout << "\n=== Updated Records ===" << endl;
        for (auto& e : employees)
            e.display();

    } catch (const runtime_error& ex) {
        cerr << "Error: " << ex.what() << endl;
    }

    return 0;
}
