#include<iostream>
using namespace std;
class LinkedDeque{
private: 
struct Node{
    int data;
    Node* next;
    Node* prev;
};
 Node* front;
 Node* rear;

 public:
 LinkedDeque(){
   front=nullptr;
   rear=nullptr;

 }
 bool is_empty(){
    if(front==nullptr){
        return true;
    }else{
        return false;
    }
 }
 void insertRear(int x){
    Node* newNode=new Node;
    newNode->data=x;
    newNode->next=nullptr;
    newNode->prev=nullptr;
    if(is_empty()){
        front=rear=newNode;
    }
    else{
        newNode->prev=rear;
        rear->next=newNode;
        rear=newNode;
    }
 }
 void insertfront(int x){
 Node*  newNode=new Node;
 newNode->data=x;
newNode->next=nullptr;
newNode->prev=nullptr;
if(is_empty()){
    front=rear=newNode;
}else{
    newNode->next=front;
    front->prev=newNode;
    front=newNode;
}
 }
int deleteRear(){

    if(is_empty()){
        cout<<"The DeQue is Empty!"<<endl;
        return -1;
    }
    Node* temp=rear;
    int x=temp->data;
    rear=rear->prev;
    if(rear==nullptr){
        front=nullptr;
    }else{
        rear->next=nullptr;
    }
    delete temp;
    return x;
}
int deleteFront(){
    if(is_empty()){
        cout<<"The DeqQue is Empty!"<<endl;
        return -1;
    }
    Node* temp=front;
    int x=temp->data;
    front=front->next;
    if(front==nullptr){
        rear=nullptr;
    }
    else{
        front->prev=nullptr;
    }
    delete temp;
    return x;
}
void display(){
    if(is_empty()){
        cout<<"The Queue is Empty!"<<endl;
        return;
    }
    for(Node* p=front;p!=nullptr;p=p->next){
        cout<<p->data<<" ";

    }
    cout<<endl;

}
};
int main(){
    LinkedDeque q;
   q.insertRear(10);
   q.insertRear(20);
   q.insertRear(30);
   q.insertfront(5);
   q.display();
   q.deleteRear();
   q.display();
}

