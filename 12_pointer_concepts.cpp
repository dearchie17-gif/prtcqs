// Q13-Q20: Pointer concepts, common questions, outputs explained

#include <iostream>
using namespace std;

// -------------------------------------------------------
// Swap using function (Q4 of second list)
// -------------------------------------------------------
void swapNums(int& a, int& b) {
    int temp = a; a = b; b = temp;
}

// -------------------------------------------------------
// Stack using array (Q16)
// -------------------------------------------------------
class Stack {
    int arr[100], top;
public:
    Stack() : top(-1) {}
    void push(int x) {
        if (top == 99) { cout << "Stack Overflow\n"; return; }
        arr[++top] = x;
    }
    int pop() {
        if (top == -1) { cout << "Stack Underflow\n"; return -1; }
        return arr[top--];
    }
    void display() const {
        for (int i = top; i >= 0; i--) cout << arr[i] << " ";
        cout << endl;
    }
};

// -------------------------------------------------------
// Queue using array (Q17)
// -------------------------------------------------------
class Queue {
    int arr[100], front, rear;
public:
    Queue() : front(0), rear(0) {}
    void enqueue(int x) {
        if (rear == 100) { cout << "Queue Full\n"; return; }
        arr[rear++] = x;
    }
    int dequeue() {
        if (front == rear) { cout << "Queue Empty\n"; return -1; }
        return arr[front++];
    }
    void display() const {
        for (int i = front; i < rear; i++) cout << arr[i] << " ";
        cout << endl;
    }
};

int main() {
    // --- Q: int *p = new int; p = NULL → memory leak ---
    cout << "=== Pointer set to NULL without delete === (memory leak)" << endl;
    {
        int* p = new int(42);
        // p = NULL;  // Would leak! Correct way:
        delete p;
        p = nullptr;
        cout << "Correctly freed and set to nullptr." << endl;
    }

    // --- Q: *p = 20 changes original variable ---
    cout << "\n=== Pointer modifies original value ===" << endl;
    {
        int a = 10;
        int* p = &a;
        *p = 20;
        cout << "a = " << a << "  (expected 20)" << endl;
    }

    // --- Q: int *p vs int* p — same thing ---
    cout << "\n=== int *p and int* p are identical ===" << endl;
    {
        int x = 5;
        int *p1 = &x;   // style 1
        int* p2 = &x;   // style 2 — same meaning
        cout << "*p1=" << *p1 << "  *p2=" << *p2 << endl;
    }

    // --- Q: int **ptr — pointer to pointer ---
    cout << "\n=== Double pointer (int **ptr) ===" << endl;
    {
        int val = 99;
        int* p = &val;
        int** pp = &p;
        cout << "**pp = " << **pp << "  (used in 2D arrays, dynamic alloc)" << endl;
    }

    // --- Q: pointer arithmetic p += 2 ---
    cout << "\n=== Pointer arithmetic ===" << endl;
    {
        int a[5] = {1, 2, 3, 4, 5};
        int* p = a;
        p += 2;
        cout << "*p = " << *p << "  (expected 3)" << endl;
    }

    // --- Q: *p++ vs (*p)++ ---
    cout << "\n=== *p++ vs (*p)++ ===" << endl;
    {
        int arr[] = {10, 20};
        int* p = arr;
        int v1 = *p++;      // reads *p then moves p forward → 10
        cout << "After *p++:    value=" << v1 << "  next *p=" << *p << endl;

        p = arr;
        int v2 = (*p)++;    // increments the value at p → arr[0] becomes 11
        cout << "After (*p)++:  value=" << v2 << "  arr[0]=" << arr[0] << endl;
    }

    // --- Q: Swap using function ---
    cout << "\n=== Swap using reference ===" << endl;
    {
        int x = 5, y = 10;
        swapNums(x, y);
        cout << "x=" << x << "  y=" << y << endl;
    }

    // --- Stack demo ---
    cout << "\n=== Stack using Array ===" << endl;
    {
        Stack s;
        s.push(10); s.push(20); s.push(30);
        cout << "Stack: "; s.display();
        cout << "Popped: " << s.pop() << endl;
        cout << "Stack: "; s.display();
    }

    // --- Queue demo ---
    cout << "\n=== Queue using Array ===" << endl;
    {
        Queue q;
        q.enqueue(1); q.enqueue(2); q.enqueue(3);
        cout << "Queue: "; q.display();
        cout << "Dequeued: " << q.dequeue() << endl;
        cout << "Queue: "; q.display();
    }

    // --- Pointer vs Reference ---
    cout << "\n=== Pointer vs Reference ===" << endl;
    {
        int a = 42;
        int* ptr = &a;   // pointer — can be reassigned, can be null
        int& ref = a;    // reference — alias, always bound to a

        *ptr = 100;
        cout << "After *ptr=100: a=" << a << "  ref=" << ref << endl;
        ref = 200;
        cout << "After ref=200:  a=" << a << "  *ptr=" << *ptr << endl;
    }

    // --- Predict output Q20: *p and a ---
    cout << "\n=== Predict output: *p and a ===" << endl;
    {
        int a = 5;
        int* p = &a;
        cout << *p << " " << a << "  (both 5)" << endl;
    }

    // --- Predict output Q21: *(p+3) ---
    cout << "\n=== Predict output: *(p+3) ===" << endl;
    {
        int a[5] = {10, 20, 30, 40, 50};
        int* p = a;
        cout << *(p + 3) << "  (expected 40)" << endl;
    }

    // --- Predict output Q22: Constructor/Destructor order ---
    cout << "\n=== Predict output: Constructor then Destructor ===" << endl;
    {
        struct A {
            A() { cout << "A"; }
            ~A() { cout << "B"; }
        };
        A x;  // Output: AB
    }

    return 0;
}
