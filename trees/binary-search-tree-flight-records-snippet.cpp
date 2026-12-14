#include<iostream>
using namespace std;
struct ticket{
    int fid;
    string source;
    string destination;
    string airline;
    string departureTime;
    string arrivalTime;
    string flightDuration;
    int Price;
    bool status;
    ticket* left;
    ticket* right;
};
class flight{
ticket* root=nullptr;
public:
bool duplicate(ticket* t1, ticket* t2) {
    if(t1->fid == t2->fid)
        return true;
    else
        return false;
}
public:
ticket* insert(ticket* root, ticket* t) {

    if(root == nullptr) {
        return t;
    }

    if(t->fid < root->fid) {
        root->left = insert(root->left, t);
    }
    else if(t->fid > root->fid) {
        root->right = insert(root->right, t);
    }
    else {
        if(duplicate(root, t))
            cout << "Duplication Error!" << endl;
    }

    return root;
}
public:
ticket* Addflight(ticket* root,int fid){
ticket* newId=new ticket;
if(newId==nullptr){
    return;
}
if(newId<root){
    newId->left=Addflight(newId->left,fid);
}
if(newId>root){
    newId->right=Addflight(newId->right,fid);
}
if(duplicate(root,newId)){
    return ;
}
}
public:
ticket* search(ticket* node,int id){
    if(node==nullptr || id==node->fid){
       return node;
    }
    if(id<node->fid){
        return search(node->left,id);
    }
    else{
        return search(node->right,id);
    }
}
public:
ticket* searchflight(int id){
    ticket* t=search(t,id);
    if(t==nullptr){
        cout<<"Flight" <<id<<" Not Found! "<<endl;
        return;
    }
    cout << "Flight ID       : " << t->fid << endl;
    cout << "Source          : " << t->source << endl;
    cout << "Destination     : " << t->destination << endl;
    cout << "Airline         : " << t->airline << endl;
    cout << "Departure Time  : " << t->departureTime << endl;
    cout << "Arrival Time    : " << t->arrivalTime << endl;
    cout << "Duration        : " << t->flightDuration << endl;
    cout << "Price           : " << t->Price << endl;
    cout << "Status          : " << t->status << endl;
}

};