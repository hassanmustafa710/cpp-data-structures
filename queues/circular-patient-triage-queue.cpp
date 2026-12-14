#include <iostream>
using namespace std;

struct patient
{
public:
    string nm;
    int tm;
    int pid;
    int pri;

    patient()
    {
        nm = "";
        tm = 0;
        pid = 0;
        pri = 0;
    }

    patient(string nm, int tm, int pid, int pri)
    {
        this->nm = nm;
        this->tm = tm;
        this->pid = pid;
        this->pri = pri;
    }
};

class Queue
{
public:
    int fr;
    int rr;
    int sz;
    int cap;
    patient *arr;

    Queue()
    {
        fr = 0;
        rr = -1;
        sz = 0;
        cap = 10;
        arr = new patient[cap];
    }

    ~Queue()
    {
        delete[] arr;
    }

    bool isEmpty()
    {
        return sz == 0;
    }

    bool isFull()
    {
        return sz == cap;
    }

    int nextFront()
    {
        return (fr + 1) % cap;
    }

    int nextRear()
    {
        return (rr + 1) % cap;
    }

    int nextIndex(int idx)
    {
        return (idx + 1) % cap;
    }

    int nextIndexDisplay(int idx)
    {
        return (fr + idx) % cap; // Find the index of the patient to display
    }

    void enqeue(patient *pt)
    {
        arr[nextIndex(rr)] = *pt;
        rr = nextRear();
        sz++;
    }

    patient dequeue()
    {
        patient pt = arr[nextIndex(fr - 1)];
        fr = nextFront();
        sz--;
        return pt;
    }

    void display()
    {
        cout << "ID\tName\t\tTime\tPriority\n";
        cout << "-----------------------------------\n";

        for (int i = 0; i < sz; i++)
        {
            int idx = nextIndexDisplay(i);

            cout << arr[idx].pid << "\t"
                 << arr[idx].nm << "\t\t"
                 << arr[idx].tm << "\t"
                 << arr[idx].pri << endl;
        }

        cout << "-----------------------------------\n\n";
    }

    bool roundRobin()
    {
        arr[nextIndex(fr - 1)].tm = arr[nextIndex(fr - 1)].tm - 3;

        bool done = false;

        if (arr[nextIndex(fr - 1)].tm <= 0)
        {
            done = true;
            return done;
        }

        return done;
    }
};

int main()
{
    Queue *cq = new Queue();
    Queue *sq = new Queue();
    patient *np = new patient();

    int ch = -1;

    do
    {
        cout << "Enter choice: " << "\n0.Exit\n"
             << "1.Enter patient\n"
             << "2.Remove Patient\n"
             << "3.Display Patients\n"
             << "4.Rounnd Robbin Processing\n";

        cin >> ch;

        switch (ch)
        {
        case 0:
            cout << "Exiting Programme\n";
            return 0;

        case 1:
            cout << "Enter parient ID: ";
            cin >> np->pid;

            cout << "Enter parient name: ";
            cin >> np->nm;

            cout << "Enter parient urgency: ";
            cin >> np->pri;

            cout << "Enter parient time: ";
            cin >> np->tm;

            if (np->pri == 1)
            {
                if (cq->isFull())
                {
                    cout << "Critical queue is full\n";
                    break;
                }

                cq->enqeue(np);
            }
            else
            {
                if (sq->isFull())
                {
                    cout << "Critical queue is full\n";
                    break;
                }

                sq->enqeue(np);
            }

            break;

        case 2:
            int qch;

            cout << "Deqeue?(Choose 1/2)\n"
                 << "1.Critical\n"
                 << "2.Standard\n";

            cin >> qch;

            if (qch == 1 && !cq->isEmpty())
                cq->dequeue();

            else if (qch == 2 && !sq->isEmpty())
                sq->dequeue();

            else
            {
                if (qch != 1 && qch != 2)
                {
                    cout << "Invalid choice\n";
                    break;
                }

                cout << "Empty Queue\n";
            }

            break;

        case 3:
            cout << "Critical Patients:\n";

            if (!cq->isEmpty())
                cq->display();
            else
                cout << "Critical patients Queue is empty\n";

            cout << "Normal Patients:\n";

            if (!sq->isEmpty())
                sq->display();
            else
                cout << "Normal patients Queue is empty\n";

            break;

        case 4:
            cout << "Patient and it's time: \n";

            if (!cq->isEmpty())
                cq->display();

            if (!sq->isEmpty())
                sq->display();

            cout << "Round Robin Start: \n";

            while (!cq->isEmpty()) // Process critical patients first
            {
                if (cq->roundRobin())
                {
                    patient pt = cq->dequeue();
                    cout << pt.nm << " examined/discharged from critical list\n";
                }
                else
                {
                    cq->display();

                    patient pt = cq->dequeue();

                    cout << "Patient dequeud after 3 minutes\n";

                    cq->enqeue(&pt);

                    cout << "Patient equeud at last\n";
                }
            }

            while (!sq->isEmpty()) // Process standard patients
            {
                if (sq->roundRobin())
                {
                    patient pt = sq->dequeue();
                    cout << pt.nm << " examined/discharged from normal queue\n";
                }
                else
                {
                    sq->display();

                    patient pt = sq->dequeue();

                    cout << "Patient dequeud after 3 minutes\n";

                    sq->enqeue(&pt);

                    cout << "Patient equeud at last\n";
                }
            }

            break;

        default:
            cout << "Invalid\n";
        }

    } while (ch != 0);

    return 0;
}