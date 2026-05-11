// Q9: Student course registration with dynamic course array

#include <iostream>
#include <string>
using namespace std;

struct Course {
    string courseCode;
    string courseName;
    int credits;
};

class Student {
private:
    int roll;
    string name;
    Course* registeredCourses;
    int courseCount;
    int capacity;

    void resize() {
        capacity *= 2;
        Course* temp = new Course[capacity];
        for (int i = 0; i < courseCount; i++)
            temp[i] = registeredCourses[i];
        delete[] registeredCourses;
        registeredCourses = temp;
    }

public:
    Student(int r, const string& n) : roll(r), name(n), courseCount(0), capacity(4) {
        registeredCourses = new Course[capacity];
    }

    void registerCourse(const string& code, const string& cname, int credits) {
        if (courseCount == capacity) resize();
        registeredCourses[courseCount++] = {code, cname, credits};
        cout << name << " registered for " << cname << endl;
    }

    void dropCourse(const string& code) {
        for (int i = 0; i < courseCount; i++) {
            if (registeredCourses[i].courseCode == code) {
                cout << name << " dropped " << registeredCourses[i].courseName << endl;
                for (int j = i; j < courseCount - 1; j++)
                    registeredCourses[j] = registeredCourses[j + 1];
                courseCount--;
                return;
            }
        }
        cout << "Course " << code << " not found for " << name << endl;
    }

    void showCourses() const {
        cout << "\nStudent: " << name << " (Roll: " << roll << ")" << endl;
        if (courseCount == 0) { cout << "  No courses registered." << endl; return; }
        for (int i = 0; i < courseCount; i++) {
            cout << "  " << registeredCourses[i].courseCode
                 << "  " << registeredCourses[i].courseName
                 << "  [" << registeredCourses[i].credits << " credits]" << endl;
        }
        cout << "  Total Credits: " << totalCredits() << endl;
    }

    int totalCredits() const {
        int total = 0;
        for (int i = 0; i < courseCount; i++)
            total += registeredCourses[i].credits;
        return total;
    }

    bool isRegisteredIn(const string& code) const {
        for (int i = 0; i < courseCount; i++)
            if (registeredCourses[i].courseCode == code) return true;
        return false;
    }

    string getName() const { return name; }
    int getRoll() const { return roll; }

    ~Student() { delete[] registeredCourses; }
};

int main() {
    const int N = 3;
    Student* students[N] = {
        new Student(1, "Alice"),
        new Student(2, "Bob"),
        new Student(3, "Carol")
    };

    students[0]->registerCourse("CS101", "Data_Structures", 4);
    students[0]->registerCourse("CS102", "Algorithms",      4);
    students[0]->registerCourse("MA101", "Mathematics",     3);

    students[1]->registerCourse("CS101", "Data_Structures", 4);
    students[1]->registerCourse("CS103", "Networks",        3);

    students[2]->registerCourse("MA101", "Mathematics",     3);
    students[2]->registerCourse("CS102", "Algorithms",      4);

    for (int i = 0; i < N; i++)
        students[i]->showCourses();

    // Find students registered in CS101
    string targetCode = "CS101";
    cout << "\n=== Students registered in " << targetCode << " ===" << endl;
    for (int i = 0; i < N; i++)
        if (students[i]->isRegisteredIn(targetCode))
            cout << students[i]->getName() << " (Roll: " << students[i]->getRoll() << ")" << endl;

    students[0]->dropCourse("CS102");
    students[0]->showCourses();

    for (int i = 0; i < N; i++) delete students[i];
    return 0;
}
