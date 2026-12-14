#include<iostream>
using namespace std;
struct Node{
    int data;
    Node* next;
    Node* prev;
};
void createCircularList(Node*& head, Node*& tail) {
    head = tail = nullptr;
    int value;
    cin >> value;
    while (value != -1) {
        Node* p = new Node;
        p->data = value;
        if (head == nullptr) {
            p->next = p->prev = p;      // akela node khud ko point kare
            head = tail = p;
        } else {
            p->prev = tail;
            p->next = head;
            tail->next = p;
            head->prev = p;
            tail = p;
        }
        cin >> value;
    }
}
Node* AccessNode(Node* head, int key) {
    if (head == nullptr) {
        cout << "The list is empty!" << endl;
        return nullptr;                 // stop here
    }

    Node* cur = head;

    do {
        if (cur->data == key)           // check first
            return cur;                 // found it
        cur = cur->next;                // then move
    } while (cur != head);              // stop after one full circle

    return nullptr;                     // not found
}
Node* insert(Node*& head, Node*& tail, int key, int value) {
    Node* node = new Node;
    node->data = value;

    // 1. Empty
    if (head == nullptr) {
        node->next = node->prev = node;
        head = tail = node;
        return node;
    }

    // 2. Start (aap ki convention: key <= 0)
    if (key <= 0) {
        node->next = head;
        node->prev = tail;
        head->prev = node;
        tail->next = node;
        head = node;
        return node;
    }

    // 3. Middle / End: key wale node ke baad insert
    Node* cur = head;
    do {
        if (cur->data == key) {
            node->next = cur->next;
            node->prev = cur;
            cur->next->prev = node;
            cur->next = node;

            if (cur == tail) tail = node;   // end par ho to tail update
            return node;
        }
        cur = cur->next;
    } while (cur != head);

    // 4. Key nahi mili
    delete node;
    return nullptr;
}
void deleteNode(Node*& head,Node*& tail,int key){

    if(head==nullptr){
        cout<<"The List is Empty!"<<endl;
        return ;
    }

    Node* cur=head;
    do{
        if(cur->data==key){
           if(cur==head){           //deleting first node
           head=head->next;
           head->prev=tail;
           tail->next=head;
           delete cur;
            
           }
           else if(cur==tail){
              tail=tail->prev;
              tail->next=head;
              head->prev=tail;
              delete cur;
           }    
          else{
            cur->prev->next=cur->next;
            cur->next->prev=cur->prev;
            delete cur;

          }
        }
        cur=cur->next;

    }while(cur!=head);
     cout << "Key not found!" << endl;
}
void deleteList(Node*& head,Node*& tail){
    if(head==nullptr){
        return ;
    }
    Node* cur=head;
    Node* temp;
    
   do{
    temp=cur;
    cur=cur->next;
    delete temp;
   }while(cur!=head);

   head=nullptr;
   tail=nullptr;
}



