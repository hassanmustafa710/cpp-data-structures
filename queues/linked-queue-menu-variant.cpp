#include <iostream>
using namespace std;

template <typename object>
struct Node
{
    object data;
    Node *next;
};
template <typename object>
class Queue
{
public:
    Node<object> *head = nullptr;
    Node<object> *tail = nullptr;

    Queue()
    {
        head = nullptr;
        tail = nullptr;
    }
    void deqeue()
    {
        if (head == nullptr)
            return;

        Node<object> *victim = head;
        head = head->next;
        delete victim;
    }
    void enqueue(object value)
    {
        Node<object> *newNode = new Node<object>();
        newNode->data = value;
        if (head == nullptr)
        {
            head = newNode;
            tail = newNode;
            tail->next = nullptr;
            head->next = nullptr;
            return;
        }
        else
        {
            tail->next = newNode;
            newNode->next = nullptr;
            tail = newNode;
        }
    }
    void insertAtEnd(object vlaue)
    {
        Node<object> *newNode = new Node<object>();
        newNode->data = vlaue;
        if (head == nullptr)
        {
            head = newNode;
            tail = newNode;
            tail->next = nullptr;
            head->next = nullptr;
            return;
        }
        else
        {
            tail->next = newNode;
            newNode->next = nullptr;
            tail = newNode;
        }
    }

    void insertAtStart(object value)
    {
        if (head == nullptr)
            return;

        Node<object> *newNode = new Node<object>();
        newNode->data = value;

        newNode->next = head;
        head = newNode;
    }

    void deleteFromStart()
    {
        if (head == nullptr)
            return;
        Node<object> *victim = head;
        if (head == tail)
        {
            victim = head;
            head = nullptr;
            tail == nullptr;
            delete victim;
            return;
        }

        head = head->next;
        delete victim;
    }

    void printList()
    {
        Node<object> *current = head;
        while (current != nullptr)
        {
            cout << current->data << "->";
            current = current->next;
        }
        cout << "nullptr\n";
    }
    void deleteFromLast()
    {
        if (head == nullptr)
            return;
        Node<object> *temp = nullptr;
        if (head == tail)
        {
            temp = head;
            head = nullptr;
            tail == nullptr;
            delete temp;
            return;
        }

        Node<object> *current = head;
        while (current != nullptr)
        {
            if (current->next == nullptr)
            {
                tail = temp;
                tail->next = nullptr;
                return;
            }

            temp = current;
            current = current->next;
        }
        delete temp;
    }
};

int main()
{
    Queue<int> *q = new Queue<int>;
    int choice, value;

    do
    {
        cout << "\n----- QUEUE MENU -----\n";
        cout << "1. Enqueue\n";
        cout << "2. Dequeue\n";
        cout << "3. Insert At Start\n";
        cout << "4. Insert At End\n";
        cout << "5. Delete From Start\n";
        cout << "6. Delete From Last\n";
        cout << "7. Print List\n";
        cout << "8. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter value: ";
            cin >> value;
            q->enqueue(value);
            break;

        case 2:
            q->deqeue();
            break;

        case 3:
            cout << "Enter value: ";
            cin >> value;
            q->insertAtStart(value);
            break;

        case 4:
            cout << "Enter value: ";
            cin >> value;
            q->insertAtEnd(value);
            break;

        case 5:
            q->deleteFromStart();
            break;

        case 6:
            q->deleteFromLast();
            break;

        case 7:
            q->printList();
            break;

        case 8:
            cout << "Program terminated\n";
            break;

        default:
            cout << "Invalid choice\n";
        }

    } while (choice != 8);

    return 0;
}