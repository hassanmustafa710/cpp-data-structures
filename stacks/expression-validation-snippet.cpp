#include<iostream>
#include<vector>
using namespace std;

char st[100];
int top=-1;

void push(char c){
    st[++top]=c;  
}
char pop(){
   return  st[--top];

}
bool isEmpty(){
    return top==-1;
}

bool isDigit(char  c){
    return c>=0 || c<=9;
}
bool isAlpha(char c){
    return (c>='A' || c<='Z') || (c>='a' || c<='z'); 
}
bool isOperand(char c){
     return isDigit(c) || isAlpha(c);
}
bool isOpen(char c){
   return  c=='(' || c=='{' || c=='[';
  
}
bool isClose(char c){
   return c==')' || c=='}' || c==']';
}
bool isMatch(char o,char c){
    return (o=='(' && c==')') || (o=='{' && c=='}') || (o=='[' && c==']'); 
}
bool isOperator(char c){
    return(c=='+'||c=='-'||c=='*'||c=='/');
}
int precedence(char c){
    if(c=='+'||c=='-'){
    return 2;
    }else
    return 1;
}
bool checkBalanced(string e){
    top=-1;
    string seq="";
    bool ok=true;
    for(int i=0;i<e.length();i++){
        char c=e[i];
           if(isOpen(c)){
               seq+=c;
               push(c);
           }
           if(isClose(c)){
              if(isEmpty())ok=false;
              if(!isMatch(pop(),c)) ok=false;
           }
    }
    if(!isEmpty())ok=false;
     cout << "Bracket sequence: " << seq << (ok ? "  -> balanced hai" : "  -> balanced nahi hai") << endl;
    return ok;

}

bool isValid(string e){
    bool needOperand=true;
    for(int i=0;i<e.length();i++){
      char c=e[i];
      if(needOperand){
        if(isOperand(c)) needOperand=false;
        else if(!isOpen(c)) return false;
      }else{
        if(isOperator(c)) needOperand=true;
        else if(!isClose(c)) return false;
      }
    }
    return !needOperand;
}