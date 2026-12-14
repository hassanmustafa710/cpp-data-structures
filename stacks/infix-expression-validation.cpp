#include <iostream>
#include <string>
using namespace std;

class Solution
{

public:
    char *data;
    int top;
    int capacity;
    string infix;
    Solution()
    {
        capacity = 50;
        top = -1;
        data = new char[capacity];
    }
    void push(char value)
    {
        if (top == capacity - 1) // mean if stack capacity is full
        {
            cout << "Stack is full." << endl;
            return;
        }
        data[++top] = value;
    }
    void inputInfix()
    {
        cout << "Enter infix: " << endl;
        cin >> infix;
    }
    bool isOperator(char ch)
    {
        if (ch == '+' || ch == '*' || ch == '-' || ch == '/')
            return true;
        return false;
    }
    bool isFull()
    {
        return top == capacity - 1;
    }
    bool isEmpty()
    {
        return top == -1;
    }
    bool searchTwoConsectiveOperator(int indexTop)
    {
        for (int i = 0; i < indexTop - 1; i++)
        {
            if (isOperator(infix[i]))
            {
                if (isOperator(infix[i + 1]))
                    return true;
            }
        }

        return false;
    }

    void printStack()
    {
        int size = top;
        if (size == -1)
        {
            cout << "stack is empty\n";
            return;
        }

        for (int i = top; i >= 0; i--) // now print stack
        {
            cout << data[size] << endl;
            --size;

            if (size == -1)
                return;
        }
    }

    char peek()
    {
        if (top == -1)
        {
            cout << "Stack is empty\n";
            return '\0';
        }
        return data[top];
    }
    char pop()
    {
        if (top == -1)
            return '\0';

        char value = data[top];
        top--;
        return value;
    }

    bool balancedPranthesis(string array)
    {
        Solution stackCreated;

        for (int i = 0; i < array.size(); i++)
        { // push in the stack while considering the precedence

            if (array[i] == '[' || array[i] == '{' || array[i] == '(')
            {
                stackCreated.push(array[i]);
            }

            else if (array[i] == ']' || array[i] == '}' || array[i] == ')') // if it is closing brackets
            {
                if (stackCreated.isEmpty())
                    return false;

                char currentTop = stackCreated.data[stackCreated.top];

                // now match pairs
                if (
                    (array[i] == ')' && currentTop == '(') ||
                    (array[i] == ']' && currentTop == '[') ||
                    (array[i] == '}' && currentTop == '{'))
                {
                    char val = stackCreated.pop();
                }
                else // if stack still contains unmatched then return false
                {
                    return false;
                }
            }
        }
        return stackCreated.isEmpty(); // return the stack is empty or not
    }
    bool isValidInfix()
    {
        if (infix.empty())
        {
            cout << "Empty String\n";
            return false;
        }
        if (!balancedPranthesis(infix))
        {
            cout << "Unbalanced Brackets\n";
            cout << "Invalid Infix\n";
            return false;
        }
        cout << "Balanced Brackets\n";
        if (isOperator(infix[0]) ||
            isOperator(infix[infix.size() - 1]))
        {
            cout << "Invalid Infix\n";
            return false;
        }

        if (searchTwoConsectiveOperator(infix.size()))
        {
            cout << "Invalid Infix\n";
            return false;
        }
        bool expectOperand = true;

        for (int i = 0; i < infix.size(); i++)
        {
            char ch = infix[i];

            // now it is operand
            if (
                (ch >= 'A' && ch <= 'Z') ||
                (ch >= 'a' && ch <= 'z') ||
                (ch >= '0' && ch <= '9'))
            {
                if (!expectOperand)
                {
                    cout << "Invalid Infix\n";
                    return false;
                }
                expectOperand = false;
            }
            else if (ch == '(' || ch == '{' || ch == '[')
            {
                if (!expectOperand)
                {
                    cout << "Invalid Infix\n";
                    return false;
                }
                expectOperand = true;
            }
            else if (ch == ')' || ch == '}' || ch == ']')
            {
                if (expectOperand)
                {
                    cout << "Invalid Infix\n";
                    return false;
                }
                expectOperand = false;
            }
            else if (isOperator(ch))
            {
                if (expectOperand)
                {
                    cout << "Invalid Infix\n";
                    return false;
                }
                expectOperand = true;
            }
            else
            {
                cout << "Invalid Infix\n";
                return false;
            }
        }
        if (expectOperand)
        {
            cout << "Invalid Infix\n";
            return false;
        }
        cout << "Valid Infix\n";
        return true;
    }
    int precedence(char ch)
    {
        if (ch == '+' || ch == '-')
            return 1;
        if (ch == '*' || ch == '/')
            return 2;

        return 0;
    }
    string convertPostfix(string question)
    {
        Solution stackChar;
        string postfix = "";
        for (int i = 0; i < question.size(); i++)
        {
            char ch = question[i];

            if (
                (ch >= 'A' && ch <= 'Z') ||
                (ch >= 'a' && ch <= 'z') ||
                (ch >= '0' && ch <= '9'))
            {
                postfix += ch;
            }
            else if (isOperator(ch)) // if it is operator then check the precedence and if precedence is sam rhtne check the associativity
            {
                while (
                    (!stackChar.isEmpty()) &&
                    stackChar.peek() != '(' &&
                    stackChar.peek() != '{' &&
                    stackChar.peek() != '[' &&
                    precedence(ch) <= precedence(stackChar.peek()))
                {
                    postfix += stackChar.pop();
                }
                stackChar.push(ch);
            }
            else if (ch == '(' || ch == '{' || ch == '[')
            {
                stackChar.push(ch);
            }

            else if (ch == ')' || ch == '}' || ch == ']')
            {
                while (
                    !stackChar.isEmpty() &&
                    stackChar.peek() != '(' &&
                    stackChar.peek() != '{' &&
                    stackChar.peek() != '[')
                {
                    postfix += stackChar.pop();
                }

                stackChar.pop(); // discard this bracket (
            }
        }
        while (!stackChar.isEmpty())
        {
            postfix += stackChar.pop();
        }

        return postfix;
    }
};
int main()
{
    Solution *sol = new Solution();
    sol->inputInfix();
    if (sol->isValidInfix())
    {
        string postfix = sol->convertPostfix(sol->infix);
        cout << "Postfix: " << postfix << endl;

        sol->convertPostfix(postfix);
    }
    delete sol;

    return 0;
}