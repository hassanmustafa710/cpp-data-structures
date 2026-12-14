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
    Node<object> *front = nullptr;
    Node<object> *rear = nullptr;

    Queue()
    {
        front = nullptr;
        rear = nullptr;
    }

    void dequeue()
    {
        if (front == nullptr)
            return;

        Node<object> *tempNode = front;
        front = front->next;
        delete tempNode;

        if (front == nullptr)
            rear = nullptr;
    }

    void enqueue(object value)
    {
        Node<object> *newNode = new Node<object>();
        newNode->data = value;

        if (front == nullptr)
        {
            front = newNode;
            rear = newNode;
            rear->next = nullptr;
            return;
        }
        else
        {
            rear->next = newNode;
            newNode->next = nullptr;
            rear = newNode;
        }
    }

    void addAtEnd(object item)
    {
        Node<object> *newNode = new Node<object>();
        newNode->data = item;

        if (front == nullptr)
        {
            front = newNode;
            rear = newNode;
            rear->next = nullptr;
            return;
        }
        else
        {
            rear->next = newNode;
            newNode->next = nullptr;
            rear = newNode;
        }
    }

    void addAtBeginning(object item)
    {
        if (front == nullptr)
            return;

        Node<object> *newNode = new Node<object>();
        newNode->data = item;

        newNode->next = front;
        front = newNode;
    }

    void removeFromBeginning()
    {
        if (front == nullptr)
            return;

        Node<object> *tempNode = front;

        if (front == rear)
        {
            front = nullptr;
            rear = nullptr;
            delete tempNode;
            return;
        }

        front = front->next;
        delete tempNode;
    }

    void display()
    {
        Node<object> *ptr = front;

        while (ptr != nullptr)
        {
            cout << ptr->data << "->";
            ptr = ptr->next;
        }

        cout << "nullptr\n";
    }

    void removeFromEnd()
    {
        if (front == nullptr)
            return;

        if (front == rear)
        {
            delete front;
            front = nullptr;
            rear = nullptr;
            return;
        }

        Node<object> *ptr = front;
        Node<object> *previous = nullptr;

        while (ptr->next != nullptr)
        {
            previous = ptr;
            ptr = ptr->next;
        }

        rear = previous;
        rear->next = nullptr;
        delete ptr;
    }
};

int main()
{
    Queue<int> *q = new Queue<int>;
    int choice, number;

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
            cin >> number;
            q->enqueue(number);
            break;

        case 2:
            q->dequeue();
            break;

        case 3:
            cout << "Enter value: ";
            cin >> number;
            q->addAtBeginning(number);
            break;

        case 4:
            cout << "Enter value: ";
            cin >> number;
            q->addAtEnd(number);
            break;

        case 5:
            q->removeFromBeginning();
            break;

        case 6:
            q->removeFromEnd();
            break;

        case 7:
            q->display();
            break;

        case 8:
            cout << "Program terminated\n";
            break;

        default:
            cout << "Invalid choice\n";
        }

    } while (choice != 8);

    delete q;
    return 0;
}