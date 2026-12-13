#include <iostream>
#include <string>
using namespace std;
const int n = 50;
int stack[n];
int top = -1;
bool isempty() {
    if (top == -1)
        return true;
    else
        return false;
}
int size() {
    return top + 1;
}
void push(int id) {
    if (top >= n - 1) {
        cout << "stack overflow" << endl;
        return;
    }
    else {
        top++;
        stack[top] = id;
    }
}
int pop() {
    if (top <= -1)
        return -1;
    return stack[top--];
}
int peek() {
    if (top == -1) {
        cout << "stack is empty" << endl;
        return -1;
    }
    return stack[top];
}
void display() {
    if (isempty()) {
        cout << "no undo history" << endl;
        return;
    }
    cout << "appointment undo history: " << endl;
    for (int i = top; i >= 0; i--) {
        cout << stack[i] << endl;
    }
}
void removeFromStack(int id) {
    int temp[n];
    int count = 0;
    while (!isempty()) {
        int val = pop();
        if (val != id) {
            temp[count] = val;
            count++;
        }
    }
    while (count > 0) {
        count--;
        push(temp[count]);
    }
}
const int siz = 100;
string queuearr[siz];
int front = -1;
int rear = -1;
bool qisempty() {
    if (front == -1 && rear == -1) {
        return true;
    }
    return false;
}
int qsize() {
    if (qisempty())
        return 0;
    if (rear >= front)
        return rear - front + 1;
    return (siz - front) + (rear + 1);
}
string getfront() {
    if (qisempty())
        return "";
    return queuearr[front];
}
void enqueue(string patient) {
    if ((rear + 1) % siz == front) {
        cout << "waiting room is full" << endl;
        return;
    }
    if (qisempty()) {
        front = 0;
        rear = 0;
    }
    else {
        rear = (rear + 1) % siz;
    }
    queuearr[rear] = patient;
    cout << patient << " :is waiting" << endl;
}
void dequeue() {
    if (qisempty()) {
        cout << "there is no patient in the waiting room" << endl;
        return;
    }
    cout << "the next patient is :" << getfront() << endl;
    if (front == rear) {
        front = -1;
        rear = -1;
    }
    else {
        front = (front + 1) % siz;
    }
}
void showqueue() {
    if (qisempty()) {
        cout << "no patient are waiting " << endl;
        return;
    }
    cout << "the patient/s that are/is waiting :" << qsize() << endl;
    int i = front;
    for (; ; i = (i + 1) % siz) {
        cout << queuearr[i] << " ";

        if (i == rear)
            break;
    }
    cout << endl;
}
struct record {
    string patient;
    string treatment;
    record* next;
};
record* head = NULL;
void addrecord(string patient, string treatment) {
    record* r = new record{ patient, treatment, NULL };
    if (head == NULL) {
        head = r;
        return;
    }
    record* t = head;
    while (t->next != NULL) {
        t = t->next;
    }
    t->next = r;
}
void showrecord() {
    if (head == NULL) {
        cout << "its empty \n";
        return;
    }
    record* t = head;
    while (t != NULL) {
        cout << t->patient << " - " << t->treatment << endl;
        t = t->next;
    }
}
void searchrecord(string name) {
    record* t = head;

    while (t != NULL) {
        if (t->patient == name) {
            cout << t->patient << " - " << t->treatment << endl;
            return;
        }
        t = t->next;
    }
    cout << "record is not found \n";
}
void deleterecord(string name) {
    if (head == NULL) {
        cout << "No records" << endl;
        return;
    }
    if (head->patient == name) {
        record* temp = head;
        head = head->next;
        delete temp;
        cout << "Record deleted\n";
        return;
    }
    record* t = head;
    while (t->next != NULL && t->next->patient != name) {
        t = t->next;
    }

    if (t->next == NULL) {
        cout << "Record not found\n";
        return;
    }
    record* temp = t->next;
    t->next = temp->next;
    delete temp;
    cout << "Record deleted\n";
}
struct Node {
    int AppointmentID;
    string PatientName;
    Node* left, * right;
    Node(int id, string Name) {
        AppointmentID = id;
        PatientName = Name;
        left = right = NULL;
    }
};
Node* root = NULL;
Node* insert(Node* root, int key, string Name) {
    if (root == nullptr)
        return new Node(key, Name);
    if (key < root->AppointmentID)
        root->left = insert(root->left, key, Name);
    else if (key > root->AppointmentID)
        root->right = insert(root->right, key, Name);
    else {
        cout << "Duplicated AppointmentID!" << endl;
    }
    return root;
}
Node* search(Node* root, int key) {
    if (root == nullptr)
        return nullptr;
    if (root->AppointmentID == key)
        return root;
    if (key > root->AppointmentID)
        return search(root->right, key);
    else
        return search(root->left, key);
}
void Preorder(Node* root) {
    if (root == NULL)
        return;
    cout << root->AppointmentID << " : " << root->PatientName << "  ";
    Preorder(root->left);
    Preorder(root->right);
}
void INorder(Node* root) {
    if (root == NULL)
        return;
    INorder(root->left);
    cout << root->AppointmentID << " : " << root->PatientName << " ";
    INorder(root->right);
}
Node* Findmax(Node* root) {
    if (root == NULL)
        return NULL;
    else if (root->right == NULL)
        return root;
    else
        return Findmax(root->right);
}
Node* Delete(Node* root, int ID) {
    if (root == NULL)
        return NULL;
    if (ID < root->AppointmentID)
        root->left = Delete(root->left, ID);
    else if (ID > root->AppointmentID)
        root->right = Delete(root->right, ID);
    else {
        if (root->left == NULL && root->right == NULL) {
            delete root;
            return NULL;
        }
        else if (root->right == NULL) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        else if (root->left == NULL) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        else {
            Node* max = Findmax(root->left);
            root->AppointmentID = max->AppointmentID;
            root->PatientName = max->PatientName;
            root->left = Delete(root->left, max->AppointmentID);
        }
    }
    return root;
}
int main() {
    int choice, id;
    string name, treatment;
    do {
        cout << "\n===== Dental Clinic =====\n";
        cout << "1. Book an appointment \n";
        cout << "2. Search appointment by id \n";
        cout << "3. Show appointments preorder \n";
        cout << "4. Show appointment inorder \n";
        cout << "5. Delete appointment by id \n";
        cout << "6. Undo last appointment \n";
        cout << "7. View last appointment \n";
        cout << "8. Display undo history \n";
        cout << "9. Patient arrives \n";
        cout << "10. View next patient \n";
        cout << "11. Call next patient \n";
        cout << "12. Show waiting patients \n";
        cout << "13. Add treatment record \n";
        cout << "14. Search treatment record \n";
        cout << "15. Show treatment records \n";
        cout << "16. Delete treatment record \n";
        cout << "0. Exit \n";
        cout << "Choice: ";

        cin >> choice;
        if (choice == 1) {
            cout << "enter appointment id: ";
            cin >> id;
            if (search(root, id) != NULL) {
                cout << "duplicated appointment id \n";
            }
            else {
                cout << "Enter patient name: ";
                cin.ignore();
                getline(cin, name);
                root = insert(root, id, name);
                push(id);
                cout << "appointment is booked \n";
            }
        }
        else if (choice == 2) {
            cout << "Enter appointment id to search: ";
            cin >> id;
            Node* result = search(root, id);
            if (result != NULL)
                cout << "appointment found, patient name: " << result->PatientName << endl;
            else
                cout << "appointment not found \n";
        }
        else if (choice == 3) {
            if (root == NULL)
                cout << "Empty \n";
            else
                Preorder(root);
        }
        else if (choice == 4) {
            if (root == NULL)
                cout << "Empty \n";
            else
                INorder(root);
        }
        else if (choice == 5) {
            cout << "Enter appointment id to delete: ";
            cin >> id;
            if (search(root, id) != NULL) {
                root = Delete(root, id);
                removeFromStack(id);
                cout << "Appointment is deleted \n";
            }
            else {
                cout << "Appointment id does not exist\n";
            }
        }
        else if (choice == 6) {
            int id = pop();
            if (id == -1)
                cout << "no appointment to undo \n";
            else if (search(root, id) != NULL) {
                root = Delete(root, id);
                cout << "last appointment id undone: " << id << endl;
            }
            else {
                cout << "appointment already deleted\n";
            }
        }
        else if (choice == 7) {
            if (isempty())
                cout << "stack is empty \n";
            else
                cout << "last appointment id: " << peek() << endl;
        }
        else if (choice == 8) {
            display();
        }
        else if (choice == 9) {
            cout << "patient name: ";
            cin.ignore();
            getline(cin, name);
            enqueue(name);
        }
        else if (choice == 10) {
            if (qisempty())
                cout << "no patient are waiting" << endl;
            else
                cout << "the current patient: " << getfront() << endl;
        }
        else if (choice == 11) {
            dequeue();
        }
        else if (choice == 12) {
            showqueue();
        }
        else if (choice == 13) {
            cout << "patient name: ";
            cin.ignore();
            getline(cin, name);
            cout << "treatment: ";
            getline(cin, treatment);
            addrecord(name, treatment);
            cout << "record added \n";
        }
        else if (choice == 14) {
            cout << "patient name: ";
            cin.ignore();
            getline(cin, name);
            searchrecord(name);
        }
        else if (choice == 15) {
            showrecord();
        }
        else if (choice == 16) {
            cout << "patient name: ";
            cin.ignore();
            getline(cin, name);

            deleterecord(name);
        }
        else if (choice == 0) {
            cout << "Bye\n";
        }
        else {
            cout << "Invalid Choice\n";
        }
    } while (choice != 0);
    return 0;
}