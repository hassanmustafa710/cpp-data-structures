#include<iostream>
using namespace std;
struct PersonNode{
     int position;
    PersonNode* next;
    PersonNode(int p): position(p),next(nullptr){}
};
class josephus{
     PersonNode* head=nullptr;
     PersonNode* tail=nullptr;


     void printCircle(PersonNode* head){
        PersonNode* cur=head;
        do{
            cout<< cur->position<<" ";
            cur=cur->next;
        }while(cur!=head);
    cout<<endl;
     }
    PersonNode* buildCircle(int n,PersonNode*& tail){
        PersonNode* head=new PersonNode(1);
        tail=head;
        for(int i=2;i<=n;i++){
            tail->next=new PersonNode(i);
            tail=tail->next;
        }
        tail->next=head;
        return head;
    }
    PersonNode* killOne(PersonNode*& prev,PersonNode* cur,int m){
        for(int i=1;i<m;i++){
            prev=cur;
            cur=cur->next;
        }
        cout<<"Killed: "<<cur->position<<endl;
        prev->next=cur->next;
        delete cur;
        return prev->next;
    }
    public:
    int solve(int n,int m){
        if(n<0 || m<0){
            return -1;
        }
        head=buildCircle(n,tail);
        PersonNode* cur=head;
        PersonNode* prev=tail;
        
        while(cur->next!=cur){
            cur=killOne(prev,cur,n);
        }
        int survivor=cur->position;
        delete cur;
        head=tail=nullptr;
        return survivor;
    }
    };
    int main(){
          int m,n;
        cout<<"Enter the total number of Persons: ";
        cin>>n;
        cout<<"Enter the mth person to be killed: ";
        cin>>m;

        josephus j;
        cout<<"Elimination Order: "<<endl;;
        int safe=j.solve(n,m);
        cout<<"Safe position to survive: "<<safe<<endl;
        return 0;
    };


        

