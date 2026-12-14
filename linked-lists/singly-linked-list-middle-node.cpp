#include<iostream>
using namespace std;
struct Node{
  int data;
  Node* next;
};
Node* middleNode(Node* first){
    Node* p=first;
    int count=0;
    while(p!=nullptr){
        p=p->next;
        count++;
    }
    int middle=(count+1)/2;
    p=first;
    for(int i=1;i<middle;i++){
      p=p->next;
    }
    return p;
}
int main(){
    Node* first=new Node;
    Node* second=new Node;
    Node* third=new Node;
    Node* fourth=new Node;
    Node* p=new Node;
 first->data=22;
 first->next=second;

 second->data=33;
 second->next=third;
  

 third->data=44;
 third->next=fourth;

fourth->data=55;
fourth->next=nullptr;

Node* middle=middleNode(first);
cout<<"THe middle node of linked List is: " <<middle->data<<endl;
return 0;
}