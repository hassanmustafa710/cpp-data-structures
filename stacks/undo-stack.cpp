#include<iostream>
#include<string>
using namespace std;
class Stack2{

    string* arr;
    int capacity;
   int top;
public:
Stack2( int size){
    capacity=size;
    arr=new string[capacity];
    top=-1;
}
bool is_Empty(){
    return top==-1;
}
bool is_full(){
    return top==capacity-1;
}
void push(string c){
if(is_full()){
    capacity*=2;
    string* newArr=new string[capacity];
     for(int i=0;i<=top;i++){
        newArr[i]=arr[i];
     }delete[] arr;
    arr=newArr;
}
arr[++top]=c;
}

string pop(){
if(is_Empty()){
    
    return"";
}else{
    return arr[top--];
}
}
void printState(){
    if(is_Empty()){
        cout<<"The Stack is empty"<<endl;
        return;
    }
    else{
        cout<<"Stack: "<<endl;
        for(int i=0;i<=top;i++){
            cout<<arr[i]<<" | ";
        }
        cout<<endl;
    }
}
public:
~Stack2(){
    delete[] arr;
}

};
int main(){
   Stack2 s(2);
   string cmd;
   while(cin>>cmd){
    if(cmd=="DO"){
        string word;
        cin>>word;
        s.push("TYPE "+ word);
          cout<<"Done "<<word<<endl;        
    }
    else if(cmd=="DEL"){
        string word;
        cin>>word;
        s.push("Deleted"+word);
        cout<<"DELETED"<<word<<endl;
   }
   else if(cmd=="UNDO"){
       if(s.is_Empty()){
        cout<<"UNDO Fail!"<<endl;
        
       }
       else
       cout<<"UNDONE"<<s.pop()<<endl;
   }
   else if(cmd=="STATE"){
    s.printState();
   }
   else if(cmd=="EXIT"){
    break;
   }
   
} return 0 ;};