#include <iostream>
#include <string>
using namespace std;

struct Node {
    string name;
    int priority;
    string status;      // "pending", "in-progress", "completed"
    Node* next;

    Node(string n, int p, string s = "pending")
        : name(n), priority(p), status(s), next(nullptr) {}
};

class TaskSchedule {
    Node* head = nullptr;
    Node* tail = nullptr;
    Node* current = nullptr;   // round-robin position

    void printTask(Node* t) const {
        cout << "Name: " << t->name
             << " | Priority: " << t->priority
             << " | Status: " << t->status << endl;
    }

public:
    // Add a task at the end, keeping the list circular
    void addTask(string name, int priority, string status = "pending") {
        Node* newNode = new Node(name, priority, status);
        if (head == nullptr) {
            head = tail = current = newNode;
            newNode->next = newNode;          // points to itself
        } else {
            tail->next = newNode;
            newNode->next = head;             // keep circular
            tail = newNode;
        }
        cout << "Task '" << name << "' added.\n";
    }

    // Remove a task by name
    void removeTask(const string& name) {
        if (head == nullptr) {
            cout << "List is empty.\n";
            return;
        }

        Node* prev = tail;
        Node* temp = head;
        do {
            if (temp->name == name) {
                if (temp == head && temp == tail) {      // only node
                    head = tail = current = nullptr;
                } else {
                    prev->next = temp->next;
                    if (temp == head) head = temp->next;
                    if (temp == tail) tail = prev;
                    if (temp == current) current = temp->next;
                }
                delete temp;
                cout << "Task '" << name << "' removed.\n";
                return;
            }
            prev = temp;
            temp = temp->next;
        } while (temp != head);

        cout << "Task '" << name << "' not found.\n";
    }

    // Next pending task in round-robin order (skips completed ones)
    Node* getNextTask() {
        if (head == nullptr) {
            cout << "List is empty.\n";
            return nullptr;
        }

        Node* temp = current;
        do {
            if (temp->status == "pending") {
                current = temp->next;    // next call starts after this task
                return temp;
            }
            temp = temp->next;
        } while (temp != current);

        cout << "No pending tasks.\n";
        return nullptr;
    }

    // Display all tasks starting from head until we return to head
    void displayAll() const {
        if (head == nullptr) {
            cout << "List is empty.\n";
            return;
        }
        Node* temp = head;
        do {
            printTask(temp);
            temp = temp->next;
        } while (temp != head);
    }

    // Update status by name and display the result
    void updateStatus(const string& name, const string& newStatus) {
        if (head == nullptr) {
            cout << "List is empty.\n";
            return;
        }
        Node* temp = head;
        do {
            if (temp->name == name) {
                temp->status = newStatus;
                cout << "Updated: ";
                printTask(temp);
                return;
            }
            temp = temp->next;
        } while (temp != head);

        cout << "Task '" << name << "' not found.\n";
    }

    ~TaskSchedule() {
        if (head == nullptr) return;
        tail->next = nullptr;            // break the circle
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

int main() {
    TaskSchedule ts;
    ts.addTask("Design", 1);
    ts.addTask("Coding", 2);
    ts.addTask("Testing", 3);

    cout << "\nAll tasks:\n";
    ts.displayAll();

    cout << "\nRound-robin:\n";
    for (int i = 0; i < 4; i++) {
        Node* t = ts.getNextTask();
        if (t) cout << "Next: " << t->name << endl;
    }

    cout << endl;
    ts.updateStatus("Coding", "completed");

    cout << "\nAfter completing Coding:\n";
    for (int i = 0; i < 3; i++) {
        Node* t = ts.getNextTask();
        if (t) cout << "Next: " << t->name << endl;
    }

    cout << endl;
    ts.removeTask("Design");
    ts.displayAll();
    return 0;
}
