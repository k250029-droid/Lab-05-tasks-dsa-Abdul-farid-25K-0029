#include <iostream>
#include <stack>
using namespace std;

int main() {
    int n;
    int terms[100];

    cout << "Enter number of terms: ";
    cin >> n;

    if (n <= 0 || n > 100) {
        cout << "Invalid number of terms";
        return 0;
    }

    cout << "Series: ";

    for (int i = 1; i <= n; i++) {
        terms[i - 1] = 3 * i - 2;

        cout << terms[i - 1];

        if (i < n)
            cout << " + ";
    }

    cout << endl;

    stack<char> s;

    cout << "Postfix: ";

    for (int i = 0; i < n; i++) {
        cout << terms[i] << " ";

        if (i > 0) {
            s.push('+');
            cout << s.top() << " ";
            s.pop();
        }
    }

    cout << endl;

    cout << "Prefix: ";

    if (n == 1) {
        cout << terms[0];
    }
    else {
        for (int i = 1; i < n; i++)
            s.push('+');

        while (!s.empty()) {
            cout << s.top() << " ";
            s.pop();
        }

        for (int i = 0; i < n; i++)
            cout << terms[i] << " ";
    }

    cout << endl;

    return 0;
}