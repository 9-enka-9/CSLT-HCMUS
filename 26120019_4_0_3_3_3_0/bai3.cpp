#include <iostream>
using namespace std;

struct Node {
    int   data;
    Node *next;
};

struct List {
    Node *head;
};

void init(List &l) {
    l.head = NULL;
}

// Thêm node có giá trị x vào cuối danh sách
void addTail(List &l, int x) {
    Node *p = new Node;
    p->data = x;
    p->next = NULL;
    if (l.head == NULL) {
        l.head = p;
        return;
    }
    Node *q = l.head;
    while (q->next != NULL)
        q = q->next;
    q->next = p;
}

// In danh sách: các giá trị cách nhau một khoảng trắng; rỗng thì in EMPTY
void printList(List l) {
    if (l.head == NULL) {
        cout << "EMPTY" << endl;
        return;
    }
    for (Node *p = l.head; p != NULL; p = p->next) {
        if (p != l.head) cout << " ";
        cout << p->data;
    }
    cout << endl;
}

// Giải phóng toàn bộ danh sách
void removeAll(List &l) {
    while (l.head != NULL) {
        Node *p = l.head;
        l.head = p->next;
        delete p;
    }
}

// TODO: xóa tất cả các node có giá trị là số lẻ.
// Các node bị xóa phải được giải phóng bằng delete.
void removeOdd(List &l) {
    if (l.head==nullptr) return;
    while (l.head->data%2!=0){
        Node *tmp = l.head; 
        l.head = tmp->next;
        delete tmp;
        tmp=nullptr;
    }
    if (l.head ==nullptr) return;
    Node *p = l.head;
    while (p->next!=nullptr){
        if (p->next->data%2!=0){
            Node *cur=p->next->next;
            delete p->next;
            p->next = cur;
        } else {
            p=p->next;
        }
    }
}

int main() {
    List l;
    init(l);
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        int v;
        cin >> v;
        addTail(l, v);
    }
    removeOdd(l);
    printList(l);
    removeAll(l);
    return 0;
}
