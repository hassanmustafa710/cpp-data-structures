#include<iostream>
using namespace std;
struct Node{
int data;
Node* next;
};

void DeleteAtEnd(Node* first,Node* last,Node* p){
if(first==nullptr){
    cout<<"The list is empty!";
}
else if(first==last){
     p=first;          //only one node
     first==nullptr;
     last==nullptr;
     delete p;
}
else{   //more than one node
    p=first;
    while(p->next!=last){
        p=p->next;
    }
      delete last;
      last=p;
      last->next=nullptr;
}
}
int main(){
Node* p;
Node* first=nullptr;
Node* last=nullptr;

 p=new Node;
p->data=33;
p->next=nullptr;
cout<<"The node containing list is: "<<p->data<<endl;

}