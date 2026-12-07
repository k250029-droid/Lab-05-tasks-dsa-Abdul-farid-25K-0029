#include <iostream>
#include <string>
#include <stack>
#include <vector>
using namespace std;

int priority(string op) {
    if (op == "^") return 3;
    if (op == "*" || op == "/") return 2;
    if (op == "+" || op == "-") return 1;
    return 0;
}

bool isOperator(string s) {
    return s == "+" || s == "-" || s == "*" ||
           s == "/" || s == "^";
}

vector<string> convertToPostfix(vector<string> infix) {
    stack<string> s;
    vector<string> postfix;

    for (int i = 0; i < infix.size(); i++) {
        string token = infix[i];

        if (token == "sin" || token == "cos" ||
            token == "sqrt") {
            s.push(token);
        }
        else if (token == "(") {
            s.push(token);
        }
        else if (token == ")") {
            while (!s.empty() && s.top() != "(") {
                postfix.push_back(s.top());
                s.pop();
            }

            if (!s.empty())
                s.pop();

            if (!s.empty() &&
                (s.top() == "sin" || s.top() == "cos" ||
                 s.top() == "sqrt")) {
                postfix.push_back(s.top());
                s.pop();
            }
        }
        else if (isOperator(token)) {
            while (!s.empty() && s.top() != "(" &&
                   priority(s.top()) >= priority(token)) {
                postfix.push_back(s.top());
                s.pop();
            }

            s.push(token);
        }
        else {
            postfix.push_back(token);
        }
    }

    while (!s.empty()) {
        postfix.push_back(s.top());
        s.pop();
    }

    return postfix;
}

vector<string> convertToPrefix(vector<string> postfix) {
    stack<string> s;

    for (int i = 0; i < postfix.size(); i++) {
        string token = postfix[i];

        if (isOperator(token)) {
            string b = s.top();
            s.pop();

            string a = s.top();
            s.pop();

            s.push(token + " " + a + " " + b);
        }
        else if (token == "sin" || token == "cos" ||
                 token == "sqrt") {
            string a = s.top();
            s.pop();

            s.push(token + " " + a);
        }
        else {
            s.push(token);
        }
    }

    vector<string> result;
    result.push_back(s.top());
    return result;
}

void display(vector<string> v) {
    for (int i = 0; i < v.size(); i++)
        cout << v[i] << " ";
    cout << endl;
}

int main() {
    vector<string> exp1 = {
        "sqrt", "(", "1", "-", "cos", "(", "theta", ")",
        ")", "/", "(", "1", "+", "cos", "(", "theta", ")", ")"
    };

    vector<string> exp2 = {
        "1", "-", "cos", "(", "theta", ")", "^", "2"
    };

    vector<string> exp3 = {
        "(", "1", "/", "2", ")", "*", "(", "cos", "(",
        "alpha", "-", "beta", ")", "-", "cos", "(",
        "alpha", "+", "beta", ")", ")"
    };

    vector<string> postfix;
    vector<string> prefix;

    cout << "Question 1 RHS:\n";
    postfix = convertToPostfix(exp1);
    cout << "Postfix: ";
    display(postfix);
    prefix = convertToPrefix(postfix);
    cout << "Prefix: ";
    display(prefix);

    cout << "\nQuestion 2 RHS:\n";
    postfix = convertToPostfix(exp2);
    cout << "Postfix: ";
    display(postfix);
    prefix = convertToPrefix(postfix);
    cout << "Prefix: ";
    display(prefix);

    cout << "\nQuestion 3 RHS:\n";
    postfix = convertToPostfix(exp3);
    cout << "Postfix: ";
    display(postfix);
    prefix = convertToPrefix(postfix);
    cout << "Prefix: ";
    display(prefix);

    cout << "\nNote: The +/- sign in Question 1 is written separately.\n";

    return 0;
}