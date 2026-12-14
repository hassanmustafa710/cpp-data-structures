#include<iostream>
using namespace std;

struct node{
    int key;
    node* left;
    node* right;
    int height=0;
};
class AVl{
  
int height(node* n){
     if(n==nullptr){
        return -1;
     }
     return n->height;
    }
int balancefactor(node* n){
if(n==nullptr){
    return 0;
}
return  height(n->left)-height(n->right); 
}
void updateHeight(node* n){
    n->height=1+max(height(n->left),height(n->right));
}
node* RotateRight(node* y){
    node* x=y->left;
    node* T2=x->right;

    x->right=y;
    y->left=T2;


    updateHeight(y);
    updateHeight(x);
    return x;

}
node* rotateLeft(node* x){
    node* y=x->right;
    node* t2=y->left;
 
    x->right=t2;
    y->left=x;

    updateHeight(x);
    updateHeight(y);
    return y;

}
node* Rebalance(node* n){
    updateHeight(n);
    int bf=balancefactor(n);

    if(bf>1){ //It means LL or LR case
        
        //LR  case 
        if(balancefactor(n->left)<0){
            n->left=rotateLeft(n->left);
        }
        
        //LL case 
        n->left=RotateRight(n);
    }

    if(bf<-1){ //it means RR or Rl case
         //Rl case 
        if(balancefactor(n->right)>0){
            n->right=RotateRight(n->right);
        }
        //RR
        n->right=rotateLeft(n);
    }
    return n;
}

node* insert(node* root,int key){
    if(root==nullptr){
        return new node(key);
    }
    if(key<root->key){
        root->left=insert(root->left,key);
    }
   else if(key>root->key){
        root->right=insert(root->right,key);
    }
    else 
    return root;

    return Rebalance(root);
}
bool search(node* root,int key){
    if(root==nullptr){
        return false;
    }
    if(root->key==key){
        return true;
    }
    else if(key<root->key){
        return search(root->left,key);
    }
    else{
        return search(root->right,key);
    }
}
node* minNode(node* root){
    node* cur=root;
while(cur->left!=nullptr){
     cur=cur->left;
}
return cur;
}
node* deletion(node* root,int key){
    if(root==nullptr){
        return root;
    }
    if(key<root->key){
        root->left=deletion(root->left,key);
    }
    if(key>root->key){
        root->right=deletion(root->right,key);
    }
    else{
         
        if(root->left==nullptr || root->right==nullptr){
            node* temp;
            if(root->left!=nullptr){
                temp=root->left;
                delete temp;
                return root;
            }
            if(root->right!=nullptr){
                temp=root->right;
                delete temp;
                return root;
            }    
        }
        
        //node has two child 
            node* temp=minNode(root->right);
            root->key=temp->key;
            root->right=deletion(root->right,temp->key);

    }
    return Rebalance(root);
}

};
int main(){
    int n;
    cout<<"Enter the the number of nodes you want to print: ";
    cin>>n;

    
}