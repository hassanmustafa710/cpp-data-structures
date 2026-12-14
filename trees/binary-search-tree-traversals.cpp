#include<iostream>
using namespace std;
struct Node{
int data;
Node* left;
Node* right;
};
class Tree{
Node* root =nullptr;
public:
Node* insert(Node* root,int val){

if(root==nullptr){
    Node* newNode=new Node;
    newNode->left=nullptr;
    newNode->right=nullptr;

    newNode->data=val;
    return newNode;

}
Node* cur=root;
if(val>root->data){
    root->right=insert(root->right,val);}

  if(val<root->data){
    root->left=insert(root->left,val);
  }
  return root;
}
public:
void displayInorder(Node* root){
  if(root==nullptr){
    return;
  }
  displayInorder(root->left);
  cout<<root->data<<" ";
  displayInorder(root->right);
}
public:
void displayPreOrder(Node* root){
  if(root==nullptr){
    return;}
    cout<<root->data<<" ";
  displayPreOrder(root->left);
  displayPreOrder(root->right);
}
public:
void displayPostOrder(Node* root){
  if(root==nullptr){
    return;}
   
  displayPostOrder(root->left);
  displayPostOrder(root->right);
 cout<<root->data<<" ";}

 public:
 void displayPreOrder(){
   displayPreOrder(root);
 }
 public:
 void displayInorder(){
  displayInorder(root);
 }
 public:
 void displayPostOrder(){
  displayPostOrder(root);
 }
 public:
 void insert(int val){
   root=insert(root,val);
 }
//Task 2:
public:
int count(Node* root){
  int counter=0;
  if(root==nullptr){
    return 0;
  }
  if(root!=nullptr && root->left==nullptr && root->right==nullptr){
    counter++;
    return counter;
  }
  return count(root->left)+count(root->right);
}
public:
void display(Node* root){
  if(root==nullptr){
    return;
  }
if(root->left==nullptr && root->right==nullptr){
   cout<<root->data<<" ";

}
display(root->left);
display(root->right);
}
public:
int counting(){
 return  count(root);
}
void Displaying(){
  display(root);
}
//Task 3: Delete a node
public:
Node* findMin(Node* root){
  while(root!=nullptr && root->left!=nullptr){
    root=root->left;
  }
  return root;
}

public:
Node* deleteNode(Node* root,int val){
  if(root==nullptr){
    return nullptr;              // value tree mein hai hi nahi
  }
  if(val<root->data){
    root->left=deleteNode(root->left,val);
  }
  else if(val>root->data){
    root->right=deleteNode(root->right,val);
  }
  else{
    // Case 1: Node without any child (leaf)
    if(root->left==nullptr && root->right==nullptr){
      delete root;
      return nullptr;
    }
    // Case 2: Node with one child
    else if(root->left==nullptr){
      Node* temp=root->right;
      delete root;
      return temp;
    }
    else if(root->right==nullptr){
      Node* temp=root->left;
      delete root;
      return temp;
    }
    else{
      Node* successor=findMin(root->right);   
      root->data=successor->data;             
      root->right=deleteNode(root->right,successor->data);
    }
  }
  return root;
}

public:
void deleteValue(int val){
  root=deleteNode(root,val);
}
};
int main(){
  Tree t;
int n,value;
cout<<"Enter the node you want to insert:";
cin>>n;
for(int i=0;i<n;i++){
  cout<<"Enter the node "<<i+1<<":";
  cin>>value;

  t.insert(value);
}
cout<<"PreOrder: ";
t.displayPreOrder();
cout<<"PostOrder: ";
t.displayPostOrder();
cout<<"Inorder: ";
t.displayInorder();

cout<<endl;
//For task 2
cout<<"Total Leaf Nodes: ";
cout<<t.counting()<<endl;
cout<<"Leaf Nodes: ";
t.Displaying();
//For task 3
int del;
cout<<"Enter the node you want to delete: ";
cin>>del;
t.deleteValue(del);
cout<<"Inorder after deletion: ";
t.displayInorder();
cout<<endl;
return 0;
}