#include<iostream>
using namespace std;
struct Node{
    int data;
    Node* next;
};
class singlyLinked{
    Node* head;
    Node* tail;
public: 
singlyLinked(): head(nullptr),tail(nullptr) {}

void insertAtEnd(int value){
    Node* newNode=new Node;
    newNode->data=value;
    newNode->next=nullptr;
    if(head==nullptr){
        head=tail=newNode;
    return;
    }else{
      tail->next=newNode;
      tail=newNode;
}
}
void insertAtStart(int value){
    Node* newNode=new Node;
    if(head==nullptr){
          head=tail=newNode;
    }else{
        newNode->next=head;
        head=newNode;
    }
}
bool search(int value){
    Node* cur=nullptr;
    while(cur!=nullptr){
        if(cur->data==value){
            return true;
            cur=cur->next;
        }
    }
    return false;
}
void insertAtPosition(int pos,int value){
    if(pos<0){
        return; 
    }
    if(pos==0){
        insertAtStart(value);
        return;
    }
    Node* cur=head;
    for(int i=0;i<pos-1 && cur!=nullptr;i++){
        cur=cur->next;

        if(cur==nullptr){
            cout<<"Invalid Position!"<<endl;
            return;
        }
        if(cur==tail){
            insertAtEnd(value);
           return;
        }
         Node* newNode=new Node;
         newNode->data=value;
         newNode->next=cur->next;
         cur->next=newNode;
    }
}
void deleteAtStart(){
    if(head==nullptr){
        cout<<"The list is empty!"<<endl;
        return;
    }
    else{
        Node* temp=head;
        head=head->next;
        if(head==nullptr){
            tail=nullptr;
        }
        delete temp;
    }
}
void deleteAtEnd(){
    if(head==nullptr){
        cout<<"The List is empty!"<<endl;
        return;
    }
    if(head==tail){
        delete head;
        head=tail=nullptr;
        return;
    }
    Node* cur=head;
    while(cur->next!=tail){
        cur=cur->next;
        delete tail;
     tail=cur;
     tail->next=nullptr;
    }
}
void deleteByValue( int value){
    if(head==nullptr){
        cout<<"The list is empty!"<<endl;
        return;
    }
    else{
        Node* cur=head;
        while(cur!=nullptr){
            if(cur->data==value){
                delete cur->data;
                
            }
        }
    }

}
};