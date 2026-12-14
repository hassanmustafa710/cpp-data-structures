#include<iostream>
#include<string>
using namespace std;

struct Node{
    char data;
    Node* link;


};
class DynamicStack{
    private:
    Node* head;

    public:
     DynamicStack(){
          head=nullptr;
    }
    ~DynamicStack(){
        while(head!=nullptr){
            Node* temp=head;
            head=head->link;
            delete temp;
        }
    }
void push( char e){
    Node* temp=new Node;
    temp->data = e;
    temp->link=head;
    head=temp;

}
char pop(){
    if(head==nullptr){
        cout<<"The list is empty!"<<endl;
        return ' ';
    }
    Node* temp=head;
    char data=temp->data;
    head=temp->link;
    delete temp;

    return data;
}
char peek(){
    if(head==nullptr){
        return ' ';
    }
    return head->data;
}
bool isEmpty(){
    if(head==nullptr){
       return true;
    }
    return false;
}
bool isbalanced(string ch){
    for(int i=0;i<ch.length();i++){
        if(ch[i]=='(' || ch[i]=='{' || ch[i]=='['){
            push(ch[i]);
        }
        else if(ch[i]==')' || ch[i]=='}' || ch[i]==']'){
            if(head==nullptr){
                return false;
            }
            char top=pop();
         if((ch[i]=='(' && top!=')')||
            (ch[i]=='{' && top!='}')||
            (ch[i]=='[' && top!=']')){
                return false;
            }        
        }
     

    }
       return head==nullptr;
}
};
int precedence(char op){
    switch(op){
        case '^': return 3;
        case '*':
        case '/': 
        case '%': return 2;
        case '+': 
        case '-': return 1;
        default: return 0;
        }
}
bool isOperator(char c){
    return c=='+' || c=='-' || c=='*' || c=='/' || c=='%' || c=='^';
}

bool IsOperand(char c){
    return (c>='a' && c<='z') || (c>='A' && c<='Z') || (c>=0 && c<=9);

}

string InfixToPostfix(string infix){
    DynamicStack st;
    string postfix;
    for(size_t i=0;i<infix.length();i++){
             char c=infix[i];
    
    if(c==' '){
        continue;
    }
    if(IsOperand(c)){
        postfix+=c;
    }
    else if(c=='('){
        st.push(c);
    }
    else if(c==')'){
        while(!st.isEmpty() && st.peek()!='('){
            postfix+=st.pop();
        }
        if(st.isEmpty()){
            return "Invalid Expression!";
        }
        st.pop();

    }
    else if(isOperator(c)){
        while(!st.isEmpty() && st.peek()!='(' &&
        (precedence(st.peek())>precedence(c)||
        (precedence(st.peek())==precedence(c) && c!='^'))){
            postfix+=st.pop();
        }
        st.push(c);
    }
}
    while(!st.isEmpty()){
        char top=st.pop();
        if(top=='('){
            return "Invalid Expression!";
        }
        postfix+=top;
    }
 return postfix;
}


int main(){
/*DynamicStack* mystack=new DynamicStack;
int n;
cout<<"Enter the number:";
cin>>n;
string ch="";
for(int i=0;i<n;i++){
    char brackets;
    cout<<"Enter the bracket"<<(i+1)<<":";
    cin>>brackets;
    ch+=brackets;
}
if(mystack->isbalanced(ch)){
    cout<<"The brackets are balanced!"<<endl;
}else
{
    cout<<"The brackets are not balanced!"<<endl;
}
delete mystack;
return 0;*/

string n[]={
    "A+B*C",
    "A+(B-C)",
    "A+(B*C)",
    "A+(B/C"
};
for(const string& t:n){
    cout<<"Infix: "<<t<<endl;
    cout<<"Postfix: "<<InfixToPostfix(t)<<endl;

}
return 0;
}