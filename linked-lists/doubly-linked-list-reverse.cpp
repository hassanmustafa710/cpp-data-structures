#include<iostream>
using namespace std;
struct Node{
    int data;
    Node* next;
    Node* prev;
};
void ReverseList(Node*& head){
    Node* cur=head;
    Node* prev=nullptr;
    if(first==nullptr || last==nullptr || first==last){
        return;
    }
    while(cur!=nullptr){
        Node* temp=cur->next;
        cur->next=cur->prev;
        cur->prev=temp;
        
        prev=cur;
        cur=temp;        
    }
    head=prev;
}
void display(Node* head){
    for(Node* p=head;p!=nullptr;p=p->next){
        cout<<p->data<<" ";
        }
        cout<<endl;
}
    int main(){
        int n;
        cout<<"How many nodes: ";
        cin>>n;

        Node* head=nullptr;
        Node* tail=nullptr;

        for(int i=0;i<n;i++){
            Node* p=new Node;
            cout<<"Enter the node "<<i+1<<": ";
            cin>>p->data;

           p->next=nullptr;
           p->prev=tail;
           tail->next=p;
           tail=p;
        }
        cout<<"The original List: "<<endl;
        display(head);
          
        ReverseList(head,nullptr,nullptr);
       cout<<"The Reverse List: "<<endl;
       display(head);
       return 0;
    }
