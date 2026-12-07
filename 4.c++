#include <iostream>
#include <string>
#include <stack>
#include <vector>
#include <cmath>
#include <cctype>
using namespace std;

int priority(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

vector<string> toPostfix(string expression) {
    stack<char> s;
    vector<string> postfix;

    for (int i = 0; i < expression.length(); i++) {
        char ch = expression[i];

        if (ch == ' ')
            continue;

        if (isdigit(ch)) {
            string number;

            while (i < expression.length() &&
                   (isdigit(expression[i]) ||
                    expression[i] == '.')) {
                number += expression[i];
                i++;
            }

            i--;
            postfix.push_back(number);
        }
        else if (ch == 'x') {
            postfix.push_back("x");
        }
        else if (ch == '(') {
            s.push(ch);
        }
        else if (ch == ')') {
            while (!s.empty() && s.top() != '(') {
                postfix.push_back(string(1, s.top()));
                s.pop();
            }

            if (!s.empty())
                s.pop();
        }
        else {
            while (!s.empty() && s.top() != '(' &&
                   priority(s.top()) >= priority(ch)) {
                postfix.push_back(string(1, s.top()));
                s.pop();
            }

            s.push(ch);
        }
    }

    while (!s.empty()) {
        postfix.push_back(string(1, s.top()));
        s.pop();
    }

    return postfix;
}

double evaluate(vector<string> postfix, double x) {
    stack<double> s;

    for (int i = 0; i < postfix.size(); i++) {
        string token = postfix[i];

        if (token == "x") {
            s.push(x);
        }
        else if (token == "+" || token == "-" ||
                 token == "*" || token == "/" ||
                 token == "^") {
            double b = s.top();
            s.pop();

            double a = s.top();
            s.pop();

            if (token == "+")
                s.push(a + b);
            else if (token == "-")
                s.push(a - b);
            else if (token == "*")
                s.push(a * b);
            else if (token == "/")
                s.push(a / b);
            else
                s.push(pow(a, b));
        }
        else {
            s.push(stod(token));
        }
    }

    return s.top();
}

bool checkCondition(string condition, double x) {
    if (condition.find(">=") != string::npos) {
        double value = stod(condition.substr(
            condition.find(">=") + 2));
        return x >= value;
    }

    if (condition.find("<=") != string::npos) {
        double value = stod(condition.substr(
            condition.find("<=") + 2));
        return x <= value;
    }

    if (condition.find(">") != string::npos) {
        double value = stod(condition.substr(
            condition.find(">") + 1));
        return x > value;
    }

    if (condition.find("<") != string::npos) {
        double value = stod(condition.substr(
            condition.find("<") + 1));
        return x < value;
    }

    return false;
}

int main() {
    string exp1, exp2, cond1, cond2;
    double x;

    cout << "Enter Expression 1: ";
    getline(cin, exp1);

    cout << "Enter Condition 1: ";
    getline(cin, cond1);

    cout << "Enter Expression 2: ";
    getline(cin, exp2);

    cout << "Enter Condition 2: ";
    getline(cin, cond2);

    cout << "Enter x: ";
    cin >> x;

    string selectedExpression;
    string selectedCondition;

    if (checkCondition(cond1, x)) {
        selectedExpression = exp1;
        selectedCondition = cond1;
    }
    else if (checkCondition(cond2, x)) {
        selectedExpression = exp2;
        selectedCondition = cond2;
    }
    else {
        cout << "No condition is satisfied";
        return 0;
    }

    vector<string> postfix = toPostfix(selectedExpression);

    cout << "\nSelected Condition: "
         << selectedCondition << endl;

    cout << "Selected Expression: "
         << selectedExpression << endl;

    cout << "Postfix Expression: ";
    for (int i = 0; i < postfix.size(); i++)
        cout << postfix[i] << " ";

    cout << endl;

    cout << "Calculated Value: "
         << evaluate(postfix, x) << endl;

    return 0;
}