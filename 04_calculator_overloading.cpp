// Q4: Calculator class with overloaded add() for int, double, three params

#include <iostream>
using namespace std;

class Calculator {
public:
    // add() for two ints
    int add(int a, int b) {
        cout << "[int + int]       ";
        return a + b;
    }

    // add() for two doubles
    double add(double a, double b) {
        cout << "[double + double] ";
        return a + b;
    }

    // add() for three ints
    int add(int a, int b, int c) {
        cout << "[int + int + int] ";
        return a + b + c;
    }
};

int main() {
    Calculator calc;

    cout << calc.add(3, 5) << endl;
    cout << calc.add(3.5, 2.7) << endl;
    cout << calc.add(1, 2, 3) << endl;

    return 0;
}
