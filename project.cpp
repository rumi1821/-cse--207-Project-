#include <iostream>
#include <string>
using namespace std;

struct Employee {
    int id, days;
    string name, reason, status;
};

struct Node {
    Employee e;
    Node *left, *right;
};

struct QNode {
    int id;
    QNode *next;
};

Node *root = NULL;
QNode *front = NULL, *rear = NULL;

Node* search(Node* r, int id) {
    if (!r || r->e.id == id) return r;
    if (id < r->e.id) return search(r->left, id);
    return search(r->right, id);
}

Node* insert(Node* r, Employee e) {
    if (!r) {
        Node* t = new Node{e, NULL, NULL};
        return t;
    }
    if (e.id < r->e.id) r->left = insert(r->left, e);
    else if (e.id > r->e.id) r->right = insert(r->right, e);
    return r;
}

void enqueue(int id) {
    QNode* t = new QNode{id, NULL};
    if (!rear) front = rear = t;
    else {
        rear->next = t;
        rear = t;
    }
}

void dequeue() {
    if (!front) return;
    QNode* t = front;
    front = front->next;
    if (!front) rear = NULL;
    delete t;
}

void add() {
    Employee e;

    cout << "Employee ID: ";
    cin >> e.id;

    if (search(root, e.id)) {
        cout << "ID already exists!\n";
        return;
    }

    cin.ignore();
    cout << "Name: ";
    getline(cin, e.name);

    cout << "Leave Days: ";
    cin >> e.days;

    if (e.days <= 0) {
        cout << "Invalid days!\n";
        return;
    }

    cin.ignore();
    cout << "Reason: ";
    getline(cin, e.reason);

    e.status = "Pending";
    root = insert(root, e);
    enqueue(e.id);

    cout << "Application Submitted!\n";
}

void findEmployee() {
    int id;
    cout << "Enter ID: ";
    cin >> id;

    Node* t = search(root, id);

    if (!t) cout << "Not Found!\n";
    else {
        cout << "Name: " << t->e.name
             << "\nDays: " << t->e.days
             << "\nReason: " << t->e.reason
             << "\nStatus: " << t->e.status << endl;
    }
}

void process() {
    if (!front) {
        cout << "No Pending Applications!\n";
        return;
    }

    Node* t = search(root, front->id);
    int c;

    cout << "Employee: " << t->e.name;
    cout << "\n1. Approve\n2. Reject\nChoice: ";
    cin >> c;

    if (c == 1) t->e.status = "Approved";
    else if (c == 2) t->e.status = "Rejected";
    else {
        cout << "Invalid Choice!\n";
        return;
    }

    cout << "Application Processed!\n";
    dequeue();
}

void pending() {
    QNode* q = front;

    if (!q) cout << "No Pending Applications!\n";

    while (q) {
        Node* t = search(root, q->id);
        cout << t->e.id << " - " << t->e.name << endl;
        q = q->next;
    }
}

void display(Node* r) {
    if (!r) return;

    display(r->left);
    cout << r->e.id << " " << r->e.name << " - " << r->e.status << endl;
    display(r->right);
}

int main() {
    int c;

    do {
        cout << "\n--- EMPLOYEE LEAVE MANAGER ---\n";
        cout << "1. Add Application\n";
        cout << "2. Search Application\n";
        cout << "3. Approve/Reject Application\n";
        cout << "4. Show Pending Applications\n";
        cout << "5. Show All Applications\n";
        cout << "0. Exit\nChoice: ";

        cin >> c;

        switch (c) {
            case 1: add(); break;
            case 2: findEmployee(); break;
            case 3: process(); break;
            case 4: pending(); break;
            case 5: display(root); break;
            case 0: cout << "Goodbye!\n"; break;
            default: cout << "Invalid Choice!\n";
        }

    } while (c != 0);

    return 0;
}