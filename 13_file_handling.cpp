// Q: File Handling — write, read, append, copy, count chars/words/lines
//    Student records stored in file

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
using namespace std;

// -------------------------------------------------------
// Write data to a file
// -------------------------------------------------------
void writeToFile(const string& filename) {
    ofstream out(filename);
    if (!out) { cerr << "Cannot open " << filename << endl; return; }
    out << "Hello, World!" << endl;
    out << "This is a C++ file handling demo." << endl;
    out << "Line three." << endl;
    out.close();
    cout << "Written to " << filename << endl;
}

// -------------------------------------------------------
// Read data from a file
// -------------------------------------------------------
void readFromFile(const string& filename) {
    ifstream in(filename);
    if (!in) { cerr << "Cannot open " << filename << endl; return; }
    cout << "\n--- Reading " << filename << " ---" << endl;
    string line;
    while (getline(in, line))
        cout << line << endl;
    in.close();
}

// -------------------------------------------------------
// Append data to a file
// -------------------------------------------------------
void appendToFile(const string& filename) {
    ofstream out(filename, ios::app);
    if (!out) { cerr << "Cannot open " << filename << endl; return; }
    out << "Appended line!" << endl;
    out.close();
    cout << "Appended to " << filename << endl;
}

// -------------------------------------------------------
// Copy file contents to another file
// -------------------------------------------------------
void copyFile(const string& src, const string& dest) {
    ifstream in(src);
    ofstream out(dest);
    if (!in || !out) { cerr << "File error." << endl; return; }
    out << in.rdbuf();
    cout << "Copied " << src << " → " << dest << endl;
}

// -------------------------------------------------------
// Count characters, words, lines in a file
// -------------------------------------------------------
void countFile(const string& filename) {
    ifstream in(filename);
    if (!in) { cerr << "Cannot open " << filename << endl; return; }
    int chars = 0, words = 0, lines = 0;
    string line;
    while (getline(in, line)) {
        lines++;
        chars += (int)line.size() + 1;  // +1 for newline
        istringstream ss(line);
        string word;
        while (ss >> word) words++;
    }
    in.close();
    cout << "\n--- Stats for " << filename << " ---" << endl;
    cout << "Lines: " << lines << "  Words: " << words << "  Chars: " << chars << endl;
}

// -------------------------------------------------------
// Student records in file
// -------------------------------------------------------
struct StudentRecord {
    int roll;
    string name;
    float marks;
};

void saveStudents(const string& filename) {
    ofstream out(filename);
    if (!out) { cerr << "Cannot open " << filename << endl; return; }
    StudentRecord students[] = {
        {1, "Alice", 89.5f},
        {2, "Bob",   75.0f},
        {3, "Carol", 92.3f}
    };
    for (auto& s : students)
        out << s.roll << " " << s.name << " " << s.marks << "\n";
    out.close();
    cout << "Student records saved to " << filename << endl;
}

void displayStudentsFromFile(const string& filename) {
    ifstream in(filename);
    if (!in) { cerr << "Cannot open " << filename << endl; return; }
    cout << "\n--- Student Records from File ---" << endl;
    StudentRecord s;
    while (in >> s.roll >> s.name >> s.marks)
        cout << "Roll: " << s.roll << "  Name: " << s.name << "  Marks: " << s.marks << endl;
    in.close();
}

int main() {
    const string f1 = "demo.txt";
    const string f2 = "copy.txt";
    const string sf = "students.txt";

    writeToFile(f1);
    readFromFile(f1);
    appendToFile(f1);
    readFromFile(f1);
    copyFile(f1, f2);
    countFile(f1);

    saveStudents(sf);
    displayStudentsFromFile(sf);

    return 0;
}
