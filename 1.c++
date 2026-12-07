#include <iostream>
using namespace std;

int main() {
    int stack[100], n;
    int top = -1;

    cout << "Enter number of elements: ";
    cin >> n;

    if (n <= 0 || n > 100) {
        cout << "Invalid size";
        return 0;
    }

    cout << "Enter elements from bottom to top:\n";

    for (int i = 0; i < n; i++) {
        cin >> stack[i];
        top++;
    }

    int maximum = stack[0];
    int minimum = stack[0];

    for (int i = 0; i <= top; i++) {
        if (stack[i] > maximum)
            maximum = stack[i];

        if (stack[i] < minimum)
            minimum = stack[i];
    }

    cout << "Maximum: " << maximum << endl;
    cout << "Minimum: " << minimum << endl;

    if (n % 2 == 1) {
        cout << "Middle element: " << stack[n / 2] << endl;
    } else {
        cout << "Middle elements: ";
        cout << stack[n / 2 - 1] << " and ";
        cout << stack[n / 2] << endl;
    }

    return 0;
}