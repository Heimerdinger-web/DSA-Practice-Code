/*
 * Program: Stack implementation using an array (C++)
 *
 * What this program does:
 *   It builds a simple stack data structure and demonstrates its basic
 *   operations: push (insert), pop (delete), peek (view the top),
 *   isEmpty and isFull.
 *
 * What a stack is:
 *   A stack follows the LIFO rule (Last In, First Out). The most recently
 *   added element is the first one to be removed, like a pile of plates:
 *   you add a plate on top and also take one from the top.
 *
 * How it is implemented:
 *   - An array of fixed size (MAXSIZE) stores the elements.
 *   - An integer "top" holds the index of the topmost element.
 *   - When top is -1, the stack is empty (array indexes start from 0, so
 *     -1 is used to mean "no element stored yet").
 *   - When top is MAXSIZE - 1, the stack is full (the last valid index).
 */

#include <iostream>
using namespace std;

const int MAXSIZE = 8;      // The stack can store a maximum of 8 elements
int stack[MAXSIZE];         // Array that holds the stack elements
int top = -1;               // Index of the top element; -1 means the stack is empty

/* isEmpty: checks whether the stack has no elements.
 * Returns true if empty, false otherwise. */
bool isEmpty() {
    return top == -1;       // top is -1 only when nothing has been pushed
}

/* isFull: checks whether the stack has reached its maximum size.
 * The last valid index of the array is MAXSIZE - 1, so the stack is full
 * when top reaches that index.
 * Returns true if full, false otherwise. */
bool isFull() {
    return top == MAXSIZE - 1;
}

/* peek: returns the topmost element WITHOUT removing it.
 * If the stack is empty there is nothing to read, so a message is shown
 * and -1 is returned to signal that no value exists. */
int peek() {
    if (isEmpty()) {
        cout << "Nothing to peek, stack is empty." << endl;
        return -1;
    }
    return stack[top];
}

/* pop: removes the topmost element and returns its value.
 * Steps:
 *   1. Check that the stack is not empty (otherwise it is an underflow).
 *   2. Read the value at the top.
 *   3. Decrease top by 1 so the next element becomes the top.
 * If the stack is empty, a message is shown and -1 is returned. */
int pop() {
    if (isEmpty()) {
        cout << "Could not retrieve data, stack is empty." << endl;
        return -1;
    }
    int data = stack[top];  // Access the element at the top
    top = top - 1;          // Move top down by one (the old slot is now free)
    return data;
}

/* push: inserts a new element on top of the stack.
 * Steps:
 *   1. Check that the stack is not full (otherwise it is an overflow).
 *   2. Increase top by 1 to point to the next free slot.
 *   3. Store the new data in that slot.
 * If the stack is full, a message is shown and nothing is inserted. */
void push(int data) {
    if (isFull()) {
        cout << "Could not insert data, stack is full." << endl;
        return;
    }
    top = top + 1;          // Move top up to point to an empty slot
    stack[top] = data;      // Place the new data in that slot
}

int main() {
    // Push five elements onto the stack. The last one pushed (15) ends up on top.
    push(44);
    push(10);
    push(62);
    push(123);
    push(15);

    // Look at the top element without removing it
    cout << "Element at top of the stack: " << peek() << endl;

    // Pop every element until the stack is empty. Because a stack is LIFO,
    // the elements come out in reverse order of how they were pushed:
    // 15, 123, 62, 10, 44.
    cout << "Elements: " << endl;
    while (!isEmpty()) {
        int data = pop();
        cout << data << endl;
    }

    // After popping everything the stack should be empty and not full.
    // (isFull() ? "true" : "false") converts the bool into readable text.
    cout << "Stack full: " << (isFull() ? "true" : "false") << endl;
    cout << "Stack empty: " << (isEmpty() ? "true" : "false") << endl;

    return 0;
}