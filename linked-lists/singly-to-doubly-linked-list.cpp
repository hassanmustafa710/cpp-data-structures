#include<iostream>
using namespace std;
struct DNode{
    int data;
    DNode* next;
    DNode* prev;
};
struct SNode{
int data;
SNode* next;
};
DNode* convert(SNode* head){
    DNode* newHead=nullptr;
    DNode* tail=nullptr;
    while(head!=nullptr){
        DNode* node=new DNode{head->data,nullptr,tail};
        if(newHead==nullptr){
            newHead=node;
        }else{
            tail->next=node;
        }
        tail=node;
        head=head->next;
    }
  return newHead;
}
int main(){
    SNode* head=nullptr;
    SNode* tail=nullptr;

    int n;
    cout<<"How many Nodes?: ";
    cin>>n;
    
    for(int i=0;i<n;i++){
        int value;
        cout<<"Enter the Node "<<i+1<<": ";
         cin>>value;

         SNode* node=new SNode{value,nullptr};
         if(head==nullptr){           //if list is empty
           head=tail=node;        //only one node
         }else{
            tail->next=node;   //if not then add next to tail
         tail=node;
    }}
    DNode* newHead=convert(head);

    //Forward checking next is working
    cout<<"Forward: "<<endl;
    DNode* last=nullptr;
for(DNode* cur=newHead;cur!=nullptr;cur=cur->next){
    cout<<cur->data<<"->";
    last=cur;
}
cout<<endl;
    
cout<<"Backward: "<<endl;
for(DNode* cur=last;cur!=nullptr;cur=cur->prev){
      cout<<cur->data<<"->";
}
cout<<endl;
while(head!=nullptr){ SNode* t=head; head=head->next; delete t; }
    while(newHead!=nullptr){ DNode* t=newHead; newHead=newHead->next; delete t; }

    return 0;
}

