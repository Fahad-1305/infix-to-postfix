#include <iostream>
using namespace std;

const int size1 = 20;
int top = -1;
char stack[size1];

void push(char ch) {
    if (top == size1 - 1) {
        cout << "Stack Overflow\n";
    }
    else {
        top++;
        stack[top] = ch;
    }
}

char pop() {
    if (top == -1) {
        cout << "Stack Underflow\n";
        return -1;
    }
    else {
        char item = stack[top];
        top--;
        return item;
    }
}
char peek() {
    return stack[top];
}

int precedence(char op) {
    if (op == '+' || op == '-')
        return 1;
    if (op == '*' || op == '/')
        return 2;
    return 0;
}

int main() {

    char infix[20], postfix[20];
    int i = 0, j = 0;

    cout << "Enter Infix Expression: ";
    cin >> infix;

    while (infix[i] != '\0') {

        
        if (isalnum(infix[i])) {
            postfix[j] = infix[i];
            j++;
        }

        
        else if (infix[i] == '(') {
            push(infix[i]);
        }

     
        else if (infix[i] == ')') {
            while (peek() != '(') {
                postfix[j] = pop();
                j++;
            }
            pop(); 
        }

        else {
            while (top != -1 && precedence(peek()) >= precedence(infix[i])) {
                postfix[j] = pop();
                j++;
            }
            push(infix[i]);
        }

        i++;
    }
    while (top != -1) {
        postfix[j] = pop();
        j++;
    }

    postfix[j] = '\0';

    cout << "Postfix Expression: " << postfix;

    return 0;
}