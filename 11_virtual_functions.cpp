// Q11 & Q12: Runtime Polymorphism with virtual functions
// Device hierarchy + FileHandler hierarchy

#include <iostream>
#include <string>
using namespace std;

// ============================================================
// Part A: Device hierarchy
// ============================================================
class Device {
public:
    virtual void operate() = 0;  // pure virtual
    virtual ~Device() { cout << "[Device destructor]" << endl; }
};

class Light : public Device {
public:
    void operate() override {
        cout << "Light: Turning on bulb — illuminating the room." << endl;
    }
};

class Fan : public Device {
public:
    void operate() override {
        cout << "Fan: Spinning blades at 1200 RPM." << endl;
    }
};

class AirConditioner : public Device {
public:
    void operate() override {
        cout << "AirConditioner: Cooling room to 24°C." << endl;
    }
};

// ============================================================
// Part B: FileHandler hierarchy
// ============================================================
class FileHandler {
public:
    virtual void readFile(const string& path) = 0;
    virtual ~FileHandler() {}
};

class TextFile : public FileHandler {
public:
    void readFile(const string& path) override {
        cout << "[TextFile]  Reading plain text from: " << path << endl;
    }
};

class PDFFile : public FileHandler {
public:
    void readFile(const string& path) override {
        cout << "[PDFFile]   Parsing PDF structure from: " << path << endl;
    }
};

class ImageFile : public FileHandler {
public:
    void readFile(const string& path) override {
        cout << "[ImageFile] Decoding image pixels from: " << path << endl;
    }
};

int main() {
    // --- Device polymorphism ---
    cout << "=== Smart Home Device Control ===" << endl;
    Device* devices[] = { new Light(), new Fan(), new AirConditioner() };
    for (Device* d : devices) {
        d->operate();
        delete d;
    }

    // --- FileHandler polymorphism ---
    cout << "\n=== File Handler Polymorphism ===" << endl;
    FileHandler* files[] = {
        new TextFile(),
        new PDFFile(),
        new ImageFile()
    };
    string paths[] = { "report.txt", "manual.pdf", "photo.png" };
    for (int i = 0; i < 3; i++) {
        files[i]->readFile(paths[i]);
        delete files[i];
    }

    return 0;
}
