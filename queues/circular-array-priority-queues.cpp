#include <iostream>
using namespace std;

struct patient
{
public:
    string pName;
    int time;
    int pId;
    int prio;
    patient()
    {
        pName = "";
        time = 0;
        pId = 0;
        prio = 0;
    }
    patient(string pName, int time, int pId, int prio)
    {
        this->pName = pName;
        this->time = time;
        this->pId = pId;
        this->prio = prio;
    }
};

class Queue
{
public:
    int front;
    int rear;
    int count;
    int capacity;
    patient *arr;
    Queue()
    {
        front = 0;
        rear = -1;
        count = 0;
        capacity = 10;
        arr = new patient[capacity];
    }
    ~Queue()
    {
        delete[] arr;
    }

    bool isEmpty()
    {
        return count == 0;
    }
    bool isFull()
    {
        return count == capacity;
    }
    int nextFront()
    {
        return (front + 1) % capacity;
    }
    int nextRear()
    {
        return (rear + 1) % capacity;
    }
    int nextIndex(int i)
    {
        return (i + 1) % capacity;
    }
    int nextIndexDisplay(int i)
    {
        return (front + i) % capacity; // to print ith index is liya mei front mei i add kr rha hn to print that index arr
    }
    void enqeue(patient *p)
    {

        arr[nextIndex(rear)] = *p;
        rear = nextRear();
        count++;
    }
    patient dequeue()
    {
        patient p = arr[nextIndex(front - 1)];
        front = nextFront();
        count--;
        return p;
    }
    void display()
    {

        cout << "ID\tName\t\tTime\tPriority\n";
        cout << "-----------------------------------\n";
        for (int i = 0; i < count; i++)
        {
            int idx = nextIndexDisplay(i);
            cout << arr[idx].pId << "\t"
                 << arr[idx].pName << "\t\t"
                 << arr[idx].time << "\t"
                 << arr[idx].prio << endl;
        }
        cout << "-----------------------------------\n\n";
    }

    bool roundRobin()
    {
        arr[nextIndex(front - 1)].time = arr[nextIndex(front - 1)].time - 3;
        bool isDone = false;
        if (arr[nextIndex(front - 1)].time <= 0)
        {
            isDone = true;
            return isDone;
        }
        return isDone;
    }
};
int main()
{
    Queue *critQ = new Queue();
    Queue *stdQ = new Queue();
    patient *newPat = new patient();

    int choice = -1;
    do
    {
        cout << "Enter choice: " << "\n0.Exit\n"
             << "1.Enter patient\n"
             << "2.Remove Patient\n"
             << "3.Display Patients\n"
             << "4.Rounnd Robbin Processing\n";
        cin >>
            choice;
        switch (choice)
        {
        case 0:
            cout << "Exiting Programme\n";
            return 0;
        case 1:
            cout << "Enter parient ID: ";
            cin >> newPat->pId;
            cout << "Enter parient name: ";
            cin >> newPat->pName;
            cout << "Enter parient urgency: ";
            cin >> newPat->prio;
            cout << "Enter parient time: ";
            cin >> newPat->time;

            if (newPat->prio == 1)
            {
                if (critQ->isFull())
                {
                    cout << "Critical queue is full\n";
                    break;
                }
                critQ->enqeue(newPat);
            }
            else
            {
                if (stdQ->isFull())
                {
                    cout << "Critical queue is full\n";
                    break;
                }
                stdQ->enqeue(newPat);
            }
            break;

        case 2:
            int choice;
            cout << "Deqeue?(Choose 1/2)\n"
                 << "1.Critical\n"
                 << "2.Standard\n";
            cin >> choice;

            if (choice == 1 && !critQ->isEmpty())
                critQ->dequeue();

            else if (choice == 2 && !stdQ->isEmpty())
                stdQ->dequeue();
            else
            {
                if (choice != 1 && choice != 2)
                {
                    cout << "Invalid choice\n";
                    break;
                }
                cout << "Empty Queue\n";
            }
            break;
        case 3:
            cout << "Critical Patients:\n";
            if (!critQ->isEmpty())
                critQ->display();
            else
                cout << "Critical patients Queue is empty\n";

            cout << "Normal Patients:\n";
            if (!stdQ->isEmpty())
                stdQ->display();
            else
                cout << "Normal patients Queue is empty\n";

            break;
        case 4:
            cout << "Patient and it's time: \n";
            if (!critQ->isEmpty())
                critQ->display();
            if (!stdQ->isEmpty())
                stdQ->display();

            cout << "Round Robin Start: \n";
            while (!critQ->isEmpty()) // if critical is not empty then process critical first
            {
                if (critQ->roundRobin())
                { // if examination for 1 patient is complketed then discharge that one
                    patient p = critQ->dequeue();
                    cout << p.pName << " examined/discharged from critical list\n";
                }
                else
                {
                    critQ->display();
                    patient p = critQ->dequeue();
                    cout << "Patient dequeud after 3 minutes\n";
                    critQ->enqeue(&p);
                    cout << "Patient equeud at last\n";
                }
            }
            while (!stdQ->isEmpty())
            {
                if (stdQ->roundRobin())
                { // if examination for 1 patient is complketed then discharge that one
                    patient p = stdQ->dequeue();
                    cout << p.pName << " examined/discharged from normal queue\n";
                }
                else
                {
                    stdQ->display();
                    patient p = stdQ->dequeue();
                    cout << "Patient dequeud after 3 minutes\n";
                    stdQ->enqeue(&p);
                    cout << "Patient equeud at last\n";
                }
            }
            break;
        default:
            cout << "Invalid\n";
        }
    } while (choice != 0);

    return 0;
}