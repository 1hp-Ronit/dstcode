#include <iostream>
#include <string>
#include <stack>

using namespace std;

int getPrecendence(char op){
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;  // brackets or unknown
}

bool checkBrackets(string expr){
    stack<char> s;

    for (char c : expr){
        if (c == '('){
            s.push(c);
        }
        else if (c == ')'){
            if (s.empty()){
                return false;
            }
            s.pop();
        }
    }
    return s.empty();
}

string infixtopostfix(string infix){
    stack<char> waitingroom;
    string postfix = "";
    
    for (char c : infix){
        if (isdigit(c)){
            postfix+=c;
        }
        else if (c == '('){
            waitingroom.push(c);
        }
        else if (c == ')'){
            while(waitingroom.top()!= '('){
                postfix+=waitingroom.top();
                waitingroom.pop();
            }
            waitingroom.pop(); // Throw away the '('
        }

        else{ // its an operator
            // Kick out the stroger or equal stronger operators from the stack

            while(!waitingroom.empty() && getPrecendence(waitingroom.top()) >= getPrecendence(c)){
                postfix+=waitingroom.top();
                waitingroom.pop();
            }
            waitingroom.push(c);
        }

        
    }
    // Empty what ever is left in the waiting room
    while(!waitingroom.empty()){
        postfix+=waitingroom.top();
        waitingroom.pop();
    }
    return postfix;
}

// postfix evaluation

int evaluatePostfix(string postfix){
    stack<int> s;
    for (char c : postfix){
        if (isdigit(c)){
            s.push(c-'0');
        }   
        else{
            int digit2 = s.top();s.pop();
            int digit1 = s.top(); s.pop();
            int eval;
            if (c == '+'){eval = digit1+digit2;}
            if (c == '-'){eval = digit1-digit2;}
            if (c == '/'){eval = digit1/digit2;}
            if (c == '*'){eval = digit1*digit2;}

            s.push(eval);
        }

    }
    return s.top();
}

int main(){
    string mathProblem = "3+(4*2)-6/2"; 
    
    cout << "Original Math: " << mathProblem << "\n";

    if (checkBrackets(mathProblem)) {
        cout << "Brackets are good!\n\n";
        
        string postfix = infixtopostfix(mathProblem);
        cout << "Computer Math (Postfix): " << postfix << "\n";
        
        int answer = evaluatePostfix(postfix);
        cout << "Final Answer: " << answer << "\n";
    } else {
        cout << "Error: Brackets are messed up.\n";
    }

    return 0;
}




