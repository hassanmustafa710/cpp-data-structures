#include<iostream>
using namespace std;
class DynamicQueue{
private:
    struct Node{
        int data;
        Node* next;
    };
    Node* front;
    Node* rear;
public:
DynamicQueue(){
   front=nullptr;
   rear=nullptr;
}
bool is_empty(){
    if(front==nullptr){
        return true;
    }
    else{
        return false;
    }
}
void enque(int x){
    Node* newNode=new Node;
    newNode->data=x;
    newNode->next=nullptr;
    if(is_empty()){
        front=rear=newNode;
    }
    else{
        rear->next=newNode;
        rear=newNode;
    }
}
int deque(){
    if(is_empty()){
        cout<<"The list is Empty!"<<endl;
        return -1;
    }
    int x;
    Node* temp=front;
    x=temp->data;
    front=front->next;
    if(front==nullptr){
        rear=nullptr;
    }
    delete temp;
    return x;
}
void display(){
    if(is_empty()){
        cout<<"The list is empty!"<<endl;
        return;
    }
    for( Node* p=front;p!=nullptr;p=p->next){
        cout<<p->data<<" ";
    }
    cout<<endl;
}
~DynamicQueue(){
    while(!is_empty()){
          deque();
    }
}
};
int main(){
    DynamicQueue q;
    q.enque(10);
    q.enque(20);
    q.enque(30);
    q.display();

    q.deque();
    q.display();
    return 0;
}