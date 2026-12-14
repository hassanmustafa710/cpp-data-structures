#include <iostream>
using namespace std;

class Stack {
private:
    int tos;
    int size;
    char* values;

public:
    Stack(int x) {
        tos = -1;
        size = x;
        values = new char[size];
    }

    ~Stack() {
        delete[] values;
    }

    void push(char x) {
        if (tos == size - 1) {
            cout << "Your Stack is full!" << endl;
            return;
        }
        values[++tos] = x;
    }

    char pop() {
        if (tos == -1) {
            cout << "The stack is empty!" << endl;
            return ' ';
        }
        return values[tos--];
    }
};   // <-- class yahan band hoti hai

int main() {                 // <-- class ke baahar
    Stack* myStack = new Stack(10);

    myStack->push('R');
    myStack->push('A');
    myStack->push('N');
    myStack->push('D');
    myStack->push('I');

    for (int i = 0; i < 5; i++)
        cout << myStack->pop();
    cout << endl;

    delete myStack;
    return 0;
}

