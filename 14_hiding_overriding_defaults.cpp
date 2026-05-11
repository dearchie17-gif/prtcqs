// Q: Method Hiding vs Overriding, Default Arguments, Factorial Overloading

#include <iostream>
using namespace std;

// ============================================================
// Method Overriding (runtime polymorphism with virtual)
// ============================================================
class Animal {
public:
    virtual void speak() {
        cout << "[Animal::speak] Generic animal sound." << endl;
    }
};

class Dog : public Animal {
public:
    void speak() override {
        cout << "[Dog::speak]    Woof!" << endl;
    }
};

// ============================================================
// Method Hiding (no virtual — compile-time resolution)
// ============================================================
class Base {
public:
    void show() {        // NOT virtual
        cout << "[Base::show]  Base class show()" << endl;
    }
};

class Derived : public Base {
public:
    void show() {        // HIDES Base::show — not overriding
        cout << "[Derived::show] Derived class show()" << endl;
    }
};

// ============================================================
// Default Arguments
// ============================================================
void greet(const string& name, const string& msg = "Hello") {
    cout << msg << ", " << name << "!" << endl;
}

int power(int base, int exp = 2) {
    int result = 1;
    for (int i = 0; i < exp; i++) result *= base;
    return result;
}

// ============================================================
// Factorial using Method Overloading
// ============================================================
long long factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

double factorial(double n) {
    // Gamma-based approximation for non-integers (Stirling)
    // For simplicity, cast to int
    return (double)factorial((int)n);
}

// ============================================================
// Runtime polymorphism with base pointer
// ============================================================
void demonstrateRuntimePoly() {
    Animal* a = new Dog();   // base pointer to derived object
    a->speak();              // calls Dog::speak because virtual
    delete a;
}

int main() {
    // Hiding vs Overriding
    cout << "=== Method Hiding ===" << endl;
    Base* bp = new Derived();
    bp->show();           // calls Base::show — hiding, NOT overriding
    Derived* dp = new Derived();
    dp->show();           // calls Derived::show
    delete bp; delete dp;

    cout << "\n=== Method Overriding ===" << endl;
    Animal* ap = new Dog();
    ap->speak();          // calls Dog::speak — true overriding
    delete ap;

    cout << "\n=== Runtime Polymorphism ===" << endl;
    demonstrateRuntimePoly();

    cout << "\n=== Default Arguments ===" << endl;
    greet("Alice");              // uses default "Hello"
    greet("Bob", "Good morning");
    cout << "power(3)    = " << power(3)    << endl;
    cout << "power(3, 3) = " << power(3, 3) << endl;

    cout << "\n=== Factorial Overloading ===" << endl;
    cout << "factorial(5)    = " << factorial(5)    << endl;
    cout << "factorial(7)    = " << factorial(7)    << endl;
    cout << "factorial(5.0)  = " << factorial(5.0)  << endl;

    return 0;
}
