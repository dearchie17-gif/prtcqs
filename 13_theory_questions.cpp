// THEORY ANSWERS — Common C++ Questions
// Compile and run to see all explanations with live output

#include <iostream>
#include <cstdio>
using namespace std;

void q_memory_leak() {
    cout << "\n=== Q: int *p = new int; p = NULL — What happens? ===" << endl;
    cout << "ANSWER: Memory LEAK." << endl;
    cout << "The heap memory allocated by 'new int' is never freed." << endl;
    cout << "After p = NULL, you lose the pointer — no way to call delete." << endl;
    cout << "Correct way: delete p; p = nullptr;" << endl;
}

void q_heap_vs_stack() {
    cout << "\n=== Q: Why is heap allocation slower than stack? ===" << endl;
    cout << "Stack: allocation is just moving a stack pointer — O(1), very fast." << endl;
    cout << "Heap:  OS must find a free block, manage fragmentation, update bookkeeping." << endl;
    cout << "       'new' may call malloc() which does system calls internally." << endl;
}

void q_cannot_control_addresses() {
    cout << "\n=== Q: Why can't programmers control variable memory addresses? ===" << endl;
    cout << "Modern OS uses virtual memory + ASLR (Address Space Layout Randomization)." << endl;
    cout << "The OS assigns virtual addresses at load time to prevent exploits." << endl;
    cout << "You can see addresses but not choose them (except with mmap/placement new)." << endl;
}

void q_when_use_new_delete() {
    cout << "\n=== Q: When to use new/delete vs stack? ===" << endl;
    cout << "Use new/delete when:" << endl;
    cout << "  1. Size not known at compile time (dynamic input)." << endl;
    cout << "  2. Object must outlive the function scope." << endl;
    cout << "  3. Very large data that would overflow the stack." << endl;
    cout << "  4. Building dynamic data structures (linked list, tree)." << endl;
    cout << "Otherwise, prefer stack — faster, auto-managed, safer." << endl;
}

void q_delete_array() {
    cout << "\n=== Q: Why is delete[] required for arrays? ===" << endl;
    cout << "delete  — calls destructor once, frees single object's memory." << endl;
    cout << "delete[] — calls destructor for EACH element, then frees the block." << endl;
    cout << "Using delete on an array is UNDEFINED BEHAVIOR (may crash or leak)." << endl;
    // Demo:
    int* arr = new int[5]{1,2,3,4,5};
    delete[] arr;  // correct
    cout << "delete[] used correctly — all 5 ints freed." << endl;
}

void q_new_internal() {
    cout << "\n=== Q: What happens internally when you use 'new'? ===" << endl;
    cout << "1. operator new() is called — like malloc() under the hood." << endl;
    cout << "2. It requests memory from the heap (may call OS via brk/mmap)." << endl;
    cout << "3. The constructor is called on the allocated memory." << endl;
    cout << "4. The address is returned to the pointer." << endl;
    cout << "If allocation fails, std::bad_alloc exception is thrown." << endl;
}

void q_double_delete() {
    cout << "\n=== Q: What happens with delete ptr; delete ptr? ===" << endl;
    cout << "Double-free = UNDEFINED BEHAVIOR." << endl;
    cout << "Likely outcomes: crash, heap corruption, security vulnerability." << endl;
    cout << "Fix: always set ptr = nullptr after delete." << endl;
    cout << "     delete nullptr is safe (does nothing)." << endl;
}

void q_printf_undefined() {
    cout << "\n=== Q: printf(\"%d %d %d\") with no args — what happens? ===" << endl;
    cout << "UNDEFINED BEHAVIOR." << endl;
    cout << "printf reads garbage values from the stack for the format specifiers." << endl;
    cout << "Output is unpredictable. Some compilers warn about this." << endl;
    // Do NOT demonstrate — it's UB
}

void q_binary_vs_text() {
    cout << "\n=== Q: Binary files vs Text files ===" << endl;
    cout << "Text files:   human-readable, newlines translated (\\n <-> \\r\\n on Windows)." << endl;
    cout << "              Use ifstream/ofstream in default (text) mode." << endl;
    cout << "Binary files: raw bytes, no translation, exact copy of memory." << endl;
    cout << "              Use ios::binary mode. Faster, smaller for numeric data." << endl;
    cout << "Example:      ofstream out(\"data.bin\", ios::binary);" << endl;
}

void q_stack_vs_array() {
    cout << "\n=== Q: When is a stack preferable to an array? ===" << endl;
    cout << "1. LIFO ordering needed (undo/redo, function call stack, DFS)." << endl;
    cout << "2. Only top element needs access — no random access needed." << endl;
    cout << "3. Dynamic size — array needs reallocation, stack abstracts this." << endl;
    cout << "4. Clearer intent — communicates algorithm structure to readers." << endl;
}

void q_destructor_importance() {
    cout << "\n=== Q: Why are destructors important for files and dynamic memory? ===" << endl;
    cout << "Files: if destructor not called, file buffer may not flush — data LOST." << endl;
    cout << "       RAII: destructor ensures file.close() always called." << endl;
    cout << "Memory: without destructor, dynamic memory leaks on every object destroy." << endl;
    cout << "        Destructor = guaranteed cleanup point even on exception." << endl;
}

void q_pointers_for_linked_structures() {
    cout << "\n=== Q: Why are pointers important for linked lists? ===" << endl;
    cout << "Nodes can be anywhere in memory — pointers link them logically." << endl;
    cout << "Insert/delete = just update a pointer, no data shifting (O(1))." << endl;
    cout << "Dynamic size — no pre-allocation needed unlike arrays." << endl;
    cout << "Trees, graphs, queues — all depend on pointer-based node linking." << endl;
}

void q_virtual_functions_importance() {
    cout << "\n=== Q: Why are virtual functions needed in large systems? ===" << endl;
    cout << "Allow writing generic code that works on base pointers." << endl;
    cout << "New derived classes can be added without changing existing code." << endl;
    cout << "Core of the Open/Closed Principle (SOLID)." << endl;
    cout << "Enable plugin architectures, GUI frameworks, game engines." << endl;
    cout << "Without virtual: you need if/switch chains per type — unmaintainable." << endl;
}

int main() {
    q_memory_leak();
    q_heap_vs_stack();
    q_cannot_control_addresses();
    q_when_use_new_delete();
    q_delete_array();
    q_new_internal();
    q_double_delete();
    q_printf_undefined();
    q_binary_vs_text();
    q_stack_vs_array();
    q_destructor_importance();
    q_pointers_for_linked_structures();
    q_virtual_functions_importance();

    return 0;
}
