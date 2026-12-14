#include<iostream>
using namespace std;

class Queue{
public:
    int size;
    int *q;
    int front;
    int rear;

    Queue(){
        size = 10;
        q = new int[size];
        front = -1;
        rear = -1;
    }

    Queue(int x){
        size = x;
        q = new int[size];
        front = -1;
        rear = -1;
    }

    ~Queue(){
        delete[] q;
    }

    bool is_empty(){
        return rear == -1;
    }

    bool is_full(){
        return rear == size - 1;
    }

    void display(){
        if(is_empty()){
            cout << "The Queue is empty" << endl;
            return;
        }
        for(int i = front; i <= rear; i++){
            cout << "Value at Index " << i << ": " << q[i] << endl;
        }
    }

    void enque(int x){
        if(is_full()){
            cout << "No space!" << endl;
            return;
        }
        if(is_empty()){
            front = rear = 0;
        }
        else{
            rear++;
        }
        q[rear] = x;
    }

    // front++ wala tareeqa
    int deque(){
        if(is_empty()){
            cout << "Queue is already empty" << endl;
            return -1;
        }
        int x = q[front];
        if(front == rear){
            front = rear = -1;
        }
        else{
            front++;
        }
        return x;
    }

    // shifting wala tareeqa
    int deQueLeft(){
        int temp;
        if(!is_empty()){
            temp = q[front];
            if(front == rear){
                front = rear = -1;
            }
            else{
                shiftLeft();
                rear--;
            }
        }
        else{
            cout << "The list is empty!" << endl;
            temp = -1;
        }
        return temp;
    }

    void shiftLeft(){
        for(int i = front; i < rear; i++){
            q[i] = q[i + 1];
        }
    }
}
;

int main()
{
    Queue q1;        // default size
    Queue q2(5);     // size 5
    Queue q3(15);    // size 15

    q1.enque(5);
    q2.enque(7);
    q3.enque(6);

    int x = q2.deque();
    cout << "Dequeued element from q2 is: " << x << endl;

    int y = q1.deQueLeft();
    cout << "DeQueLeft element from q1 is: " << y << endl;

    return 0;
}