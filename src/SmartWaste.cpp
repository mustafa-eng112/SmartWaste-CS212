#include <iostream>
#include <string>
using namespace std;

struct Bin {
    int id;
    string zone;
    int fill;
    string status;
};

int readNum(int low, int high) {
    string s;
    while (true) {
        cin >> s;
        bool ok = true;
        int num = 0;
        int len = s.length();
        if (len > 9) ok = false;
        for (int i = 0; i < len && ok; i++) {
            if (s[i] < '0' || s[i] > '9')
                ok = false;
            else
                num = num * 10 + (s[i] - '0');
        }
        if (ok && num >= low && num <= high)
            return num;
        cout << "Invalid, enter number between " << low << " and " << high << ": ";
  }
}

struct node {
    Bin data;
    node* next;
};

class BinList {
public:
    node* head;

    BinList() {
        head = NULL;
    }

    void add(Bin b) {
        node* newnode = new node;
        newnode->data = b;
        newnode->next = NULL;

        if (head == NULL) {
            head = newnode;
            return;
        }
        node* temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newnode;
    }

    node* search(int id) {
        node* temp = head;
        while (temp != NULL) {
            if (temp->data.id == id)
                return temp;
            temp = temp->next;
      }
        return NULL;
    }

    node* searchFill(int f) {
        node* temp = head;
        while (temp != NULL) {
            if (temp->data.fill == f)
                return temp;
            temp = temp->next;
        }
        return NULL;
    }

    void update(int id, string z, int f) {
        node* p = search(id);
        if (p == NULL) {
            cout << "Bin not found" << endl;
            return;
        }
        p->data.zone = z;
        p->data.fill = f;
        if (f >= 80) p->data.status = "Urgent";
        else p->data.status = "Normal";
        cout << "Bin updated" << endl;
    }

    void del(int id) {
        if (head == NULL) {
            cout << "List is empty" << endl;
            return;
        }
        node* temp = head;
        node* prev = NULL;
        while (temp != NULL && temp->data.id != id) {
            prev = temp;
            temp = temp->next;
        }
        if (temp == NULL) {
            cout << "Bin not found" << endl;
            return;
        }
        if (prev == NULL)
            head = head->next;
        else
            prev->next = temp->next;
        delete temp;
        cout << "Bin deleted" << endl;
    }

    int count() {
        int c = 0;
        node* temp = head;
        while (temp != NULL) {
            c++;
            temp = temp->next;
        }
        return c;
    }

    void display() {
        if (head == NULL) {
            cout << "No bins yet" << endl;
            return;
        }
        node* temp = head;
        while (temp != NULL) {
            cout << "ID: " << temp->data.id << " | Zone: " << temp->data.zone
                << " | Fill: " << temp->data.fill << "% | Status: " << temp->data.status << endl;
            temp = temp->next;
  }
    }
};

class Queue {
public:
    node* front;
    node* rear;
    int count;

    Queue() {
        front = NULL;
        rear = NULL;
        count = 0;
    }

    bool isEmpty() {
        return front == NULL;
    }

    int size() {
        return count;
    }

    void enqueue(Bin b) {
        node* temp = new node;
        temp->data = b;
        temp->next = NULL;
        if (rear == NULL) {
            front = temp;
            rear = temp;
        }
        else {
            rear->next = temp;
            rear = temp;
        }
        count++;
    }

    bool dequeue(Bin& b) {
        if (isEmpty()) {
            return false;
        }
        node* temp = front;
        b = front->data;
        front = front->next;
        if (front == NULL)
            rear = NULL;
        delete temp;
        count--;
        return true;
    }

    bool peek(Bin& b) {
        if (isEmpty())
            return false;
        b = front->data;
        return true;
    }

    bool getRear(Bin& b) {
        if (isEmpty())
            return false;
        b = rear->data;
        return true;
    }

    void display() {
        if (isEmpty()) {
            cout << "Queue is empty" << endl;
            return;
        }
        node* temp = front;
        while (temp != NULL) {
            cout << "Bin " << temp->data.id << " (" << temp->data.zone << ") - " << temp->data.fill << "%" << endl;
            temp = temp->next;
 }
 }
};

bool inQueue(Queue& q, int id) {
    bool found = false;
    int n = q.size();
    Bin b;
    for (int i = 0; i < n; i++) {
        q.dequeue(b);
        if (b.id == id)
            found = true;
        q.enqueue(b);
    }
    return found;
}

void removeFromQueue(Queue& q, int id) {
    int n = q.size();
    Bin b;
    for (int i = 0; i < n; i++) {
        q.dequeue(b);
        if (b.id != id)
            q.enqueue(b);
    }
}

void updateInQueue(Queue& q, Bin nb) {
    int n = q.size();
    Bin b;
    for (int i = 0; i < n; i++) {
        q.dequeue(b);
        if (b.id == nb.id)
            b = nb;
        q.enqueue(b);
    }
}

class Stack {
public:
    node* top;

    Stack() {
        top = NULL;
    }

    bool isEmpty() {
        return top == NULL;
    }

    void push(Bin b) {
        node* newnode = new node;
        newnode->data = b;
        newnode->next = top;
        top = newnode;
    }

    bool pop(Bin& b) {
        if (isEmpty())
            return false;
        node* temp = top;
        b = top->data;
        top = top->next;
        delete temp;
        return true;
    }

    bool peek(Bin& b) {
        if (isEmpty())
            return false;
        b = top->data;
        return true;
    }

    void display() {
        if (isEmpty()) {
            cout << "Stack is empty" << endl;
            return;
        }
        node* temp = top;
        while (temp != NULL) {
            cout << "Bin " << temp->data.id << " (" << temp->data.zone << ") - " << temp->data.fill << "%" << endl;
            temp = temp->next;
 }
 }
};

struct TreeNode {
    int fill;
    int id;
    string zone;
    TreeNode* left;
    TreeNode* right;
};

class BST {
public:
    TreeNode* root;

    BST() {
        root = NULL;
    }

    TreeNode* insert(TreeNode* r, int f, int id, string z) {
        if (r == NULL) {
            TreeNode* t = new TreeNode;
            t->fill = f;
            t->id = id;
            t->zone = z;
            t->left = NULL;
            t->right = NULL;
            return t;
        }
        if (f < r->fill)
            r->left = insert(r->left, f, id, z);
        else
            r->right = insert(r->right, f, id, z);
        return r;
    }

    TreeNode* search(TreeNode* r, int f) {
        if (r == NULL || r->fill == f)
            return r;
        if (f < r->fill)
            return search(r->left, f);
        return search(r->right, f);
    }

    TreeNode* minNode(TreeNode* r) {
        while (r->left != NULL)
            r = r->left;
        return r;
    }

    TreeNode* remove(TreeNode* r, int f, int id) {
        if (r == NULL)
            return NULL;

        if (f < r->fill)
            r->left = remove(r->left, f, id);
        else if (f > r->fill || r->id != id)
            r->right = remove(r->right, f, id);
        else {

            if (r->left == NULL) {
                TreeNode* temp = r->right;
                delete r;
                return temp;
            }
            if (r->right == NULL) {
                TreeNode* temp = r->left;
                delete r;
                return temp;
            }

            TreeNode* m = minNode(r->right);
            r->fill = m->fill;
            r->id = m->id;
            r->zone = m->zone;
            r->right = remove(r->right, m->fill, m->id);
        }
        return r;
    }

    void inorder(TreeNode* r) {
        if (r == NULL) return;
        inorder(r->left);
        cout << r->fill << "% -> Bin " << r->id << " (" << r->zone << ")" << endl;
        inorder(r->right);
    }

    void preorder(TreeNode* r) {
        if (r == NULL) return;
        cout << "[" << r->id << ":" << r->fill << "%] ";
        preorder(r->left);
        preorder(r->right);
    }

    void postorder(TreeNode* r) {
        if (r == NULL) return;
        postorder(r->left);
        postorder(r->right);
        cout << "[" << r->id << ":" << r->fill << "%] ";
    }

    void alert(TreeNode* r, int limit) {
        if (r == NULL) return;
        alert(r->left, limit);
        if (r->fill >= limit)
            cout << "Bin " << r->id << " (" << r->zone << ") - " << r->fill << "%" << endl;
        alert(r->right, limit);
 }
};

void bubbleSort(Bin arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j].fill > arr[j + 1].fill) {
                Bin temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
     }
 }
  }
}

int main() {
    BinList list;
    Queue q;
    Stack st;
    BST tree;
    int ch;

    do {
        cout << "\n----- Smart Bins Menu -----" << endl;
        cout << "1) Add bin" << endl;
        cout << "2) Update bin" << endl;
        cout << "3) Delete bin" << endl;
        cout << "4) Search bin by ID" << endl;
        cout << "5) Display all bins" << endl;
        cout << "6) Dispatch urgent bin" << endl;
        cout << "7) Undo last dispatch" << endl;
        cout << "8) BST alert + traversals + sort & search" << endl;
        cout << "9) Show queue and stack" << endl;
        cout << "0) Exit" << endl;
        cout << "Enter your choice : ";
        ch = readNum(0, 9);

        switch (ch) {
        case 1: {
            Bin b;
            cout << "Enter id: ";
            b.id = readNum(1, 99999);
            if (list.search(b.id) != NULL) {
                cout << "This id already exists" << endl;
                break;
            }
            cout << "Enter zone (no spaces): ";
            cin >> b.zone;
            cout << "Enter fill % (0-100): ";
            b.fill = readNum(0, 100);

            if (b.fill >= 80) b.status = "Urgent";
            else b.status = "Normal";

            list.add(b);
            tree.root = tree.insert(tree.root, b.fill, b.id, b.zone);
            if (b.fill >= 80)
                q.enqueue(b);
            cout << "Bin added" << endl;
            break;
        }
        case 2: {
            int id, f;
            string z;
            cout << "Enter id: ";
            id = readNum(1, 99999);
            node* p = list.search(id);
            if (p == NULL) {
                cout << "Bin not found" << endl;
                break;
            }
            cout << "New zone (no spaces): ";
            cin >> z;
            cout << "New fill % (0-100): ";
            f = readNum(0, 100);
            tree.root = tree.remove(tree.root, p->data.fill, id);
            list.update(id, z, f);
            tree.root = tree.insert(tree.root, f, id, z);

            if (f >= 80) {
                if (!inQueue(q, id))
                    q.enqueue(p->data);
                else
                    updateInQueue(q, p->data);
            }
            else {
                removeFromQueue(q, id);
            }
            break;
        }
        case 3: {
            int id;
            cout << "Enter id: ";
            id = readNum(1, 99999);
            node* p = list.search(id);
            if (p != NULL) {
                tree.root = tree.remove(tree.root, p->data.fill, id);
                removeFromQueue(q, id);
            }
            list.del(id);
            break;
        }
        case 4: {
            int id;
            cout << "Enter id: ";
            id = readNum(1, 99999);
            node* p = list.search(id);
            if (p == NULL)
                cout << "Bin not found" << endl;
            else
                cout << "ID: " << p->data.id << " | Zone: " << p->data.zone
                << " | Fill: " << p->data.fill << "% | Status: " << p->data.status << endl;
            break;
        }
        case 5:
            list.display();
            break;
        case 6: {
            Bin b;
            if (!q.dequeue(b)) {
                cout << "No urgent bins" << endl;
                break;
            }
            node* p = list.search(b.id);
            if (p != NULL) {
                st.push(p->data);
                tree.root = tree.remove(tree.root, p->data.fill, b.id);
                p->data.fill = 0;
                p->data.status = "Collected";
                tree.root = tree.insert(tree.root, 0, b.id, p->data.zone);
            }
            cout << "Truck sent to bin " << b.id << endl;
            break;
        }
        case 7: {
            Bin b;
            if (!st.pop(b)) {
                cout << "Nothing to undo" << endl;
                break;
            }
            node* p = list.search(b.id);
            if (p == NULL) {
                cout << "Bin " << b.id << " was deleted, can't undo" << endl;
                break;
            }
            tree.root = tree.remove(tree.root, p->data.fill, b.id);
            p->data.fill = b.fill;
            p->data.status = b.status;
            tree.root = tree.insert(tree.root, b.fill, b.id, p->data.zone);
            if (b.fill >= 80 && !inQueue(q, b.id))
                q.enqueue(p->data);
            cout << "Undo done for bin " << b.id << endl;
            break;
        }
        case 8: {
            int n = list.count();
            if (n == 0) {
                cout << "No bins yet" << endl;
                break;
            }
            int limit;
            cout << "Enter alert level % (0-100): ";
            limit = readNum(0, 100);
            cout << "\nBins >= " << limit << "%:" << endl;
            tree.alert(tree.root, limit);

            cout << "\nInorder:" << endl;
            tree.inorder(tree.root);
            cout << "\nPreorder: ";
            tree.preorder(tree.root);
            cout << "\nPostorder: ";
            tree.postorder(tree.root);
            cout << endl;

            Bin arr[100];
            if (n > 100) n = 100;
            node* temp = list.head;
            for (int i = 0; i < n; i++) {
                arr[i] = temp->data;
                temp = temp->next;
            }

            bubbleSort(arr, n);
            cout << "\nAfter bubble sort:" << endl;
            for (int i = 0; i < n; i++)
                cout << arr[i].fill << "% - Bin " << arr[i].id << endl;

            int key;
            cout << "Enter fill % to search (0-100): ";
            key = readNum(0, 100);

            node* ln = list.searchFill(key);
            if (ln == NULL)
                cout << "List search: not found" << endl;
            else
                cout << "List search: found bin " << ln->data.id << " at " << ln->data.fill << "%" << endl;

            TreeNode* t = tree.search(tree.root, key);
            if (t == NULL)
                cout << "BST search: not found" << endl;
            else
                cout << "BST search: found bin " << t->id << " at " << t->fill << "%" << endl;
            break;
        }
        case 9: {
            Bin b;
            cout << "\nQueue:" << endl;
            q.display();
            if (q.peek(b))
                cout << "Next truck goes to bin " << b.id << endl;
            cout << "\nStack:" << endl;
            st.display();
            if (st.peek(b))
                cout << "Undo will restore bin " << b.id << endl;
            break;
        }
        case 0:
            cout << "Exit" << endl;
            break;
        }
    } while (ch != 0);

    return 0;
}
