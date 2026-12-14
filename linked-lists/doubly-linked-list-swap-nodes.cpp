#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node* prev;
};

// Get node at 1-based position
Node* getNode(Node* head, int pos) {
    Node* cur = head;
    for (int i = 1; cur != nullptr && i < pos; i++)
        cur = cur->next;
    return cur;
}

void display(Node* p) {
    while (p != nullptr) {
        cout << p->data << "->";
        p = p->next;
    }
    cout << "NULL" << endl << endl;
}

void swapNodes(Node*& head, Node*& tail, Node* p1, Node* p2) {
    if (head == nullptr || p1 == nullptr || p2 == nullptr || p1 == p2)
        return;

    // Make p1 always the earlier node if they are adjacent
    if (p2->next == p1) {
        Node* t = p1; p1 = p2; p2 = t;
    }

    Node* before1 = p1->prev;
    Node* after1  = p1->next;
    Node* before2 = p2->prev;
    Node* after2  = p2->next;

    if (p1->next == p2) {                 // adjacent: p1 then p2
        p2->prev = before1;
        p2->next = p1;
        p1->prev = p2;
        p1->next = after2;

        if (before1) before1->next = p2;
        if (after2)  after2->prev  = p1;
    } else {                              // non-adjacent
        p1->prev = before2;
        p1->next = after2;
        p2->prev = before1;
        p2->next = after1;

        if (before1) before1->next = p2;
        if (after1)  after1->prev  = p2;
        if (before2) before2->next = p1;
        if (after2)  after2->prev  = p1;
    }

    // Fix head and tail
    if (head == p1)      head = p2;
    else if (head == p2) head = p1;

    if (tail == p1)      tail = p2;
    else if (tail == p2) tail = p1;
}

int main() {
    int n;
    cout << "How many nodes?: ";
    cin >> n;

    Node* head = nullptr;
    Node* tail = nullptr;

    for (int i = 0; i < n; i++) {
        int value;
        cout << "Enter the value of Node " << i + 1 << ": ";
        cin >> value;

        Node* newNode = new Node{value, nullptr, tail};
        if (head == nullptr) head = newNode;
        else tail->next = newNode;
        tail = newNode;
    }

    int pos1, pos2;
    cout << "Enter the position of first node to swap: ";
    cin >> pos1;
    cout << "Enter the position of second node to swap: ";
    cin >> pos2;

    cout << "=====The original list=====" << endl;
    display(head);

    Node* a = getNode(head, pos1);
    Node* b = getNode(head, pos2);

    if (a == nullptr || b == nullptr) {
        cout << "Invalid position!" << endl;
    } else {
        swapNodes(head, tail, a, b);
        cout << "=====The SWAPPED LIST=====" << endl;
        display(head);
    }

    // Free memory
    while (head != nullptr) {
        Node* t = head;
        head = head->next;
        delete t;
    }
    return 0;
}
