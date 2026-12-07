#include <iostream>
using namespace std;

struct Node {
    int data;
    Node *next;
};

class Stack {
public:
    int arr[100];
    int top;

    Stack() {
        top = -1;
    }

    void push(int value) {
        if (top < 99) {
            top++;
            arr[top] = value;
        }
    }

    void display() {
        for (int i = 0; i <= top; i++)
            cout << arr[i] << " ";
        cout << endl;
    }
};

class LinkedStack {
public:
    Node *bottom;
    Node *top;

    LinkedStack() {
        bottom = top = NULL;
    }

    void push(int value) {
        Node *newNode = new Node;
        newNode->data = value;
        newNode->next = NULL;

        if (bottom == NULL) {
            bottom = top = newNode;
        } else {
            top->next = newNode;
            top = newNode;
        }
    }

    void display() {
        Node *temp = bottom;

        while (temp != NULL) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    void sortStack() {
        Node *i, *j;

        for (i = bottom; i != NULL; i = i->next) {
            for (j = i->next; j != NULL; j = j->next) {
                if (i->data > j->data) {
                    int temp = i->data;
                    i->data = j->data;
                    j->data = temp;
                }
            }
        }
    }
};

class CircularQueue {
public:
    int arr[200];
    int front, rear, size;

    CircularQueue() {
        front = 0;
        rear = -1;
        size = 0;
    }

    void enqueue(int value) {
        if (size == 200) {
            cout << "Queue is full";
            return;
        }

        rear = (rear + 1) % 200;
        arr[rear] = value;
        size++;
    }

    void display() {
        for (int i = 0; i < size; i++) {
            cout << arr[(front + i) % 200] << " ";
        }
        cout << endl;
    }
};

int main() {
    Stack s1, s2;
    LinkedStack s3;
    CircularQueue q;

    int n1, n2, value;

    cout << "Enter size of Stack 1: ";
    cin >> n1;

    cout << "Enter Stack 1 bottom-to-top:\n";
    for (int i = 0; i < n1; i++) {
        cin >> value;
        s1.push(value);
    }

    cout << "Enter size of Stack 2: ";
    cin >> n2;

    cout << "Enter Stack 2 bottom-to-top:\n";
    for (int i = 0; i < n2; i++) {
        cin >> value;
        s2.push(value);
    }

    int i = 0, j = 0;

    while (i <= s1.top && j <= s2.top) {
        s3.push(s1.arr[i]);
        i++;

        s3.push(s2.arr[j]);
        j++;
    }

    while (i <= s1.top) {
        s3.push(s1.arr[i]);
        i++;
    }

    while (j <= s2.top) {
        s3.push(s2.arr[j]);
        j++;
    }

    cout << "Third stack before sorting:\n";
    s3.display();

    s3.sortStack();

    cout << "Third stack after sorting:\n";
    s3.display();

    Node *temp = s3.bottom;

    while (temp != NULL) {
        q.enqueue(temp->data);
        temp = temp->next;
    }

    cout << "Circular Queue:\n";
    q.display();

    return 0;
}