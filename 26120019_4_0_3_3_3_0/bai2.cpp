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

// TODO: thêm node có giá trị x vào cuối danh sách
void addTail(List &l, int x) {
    Node *newNode = new Node{x, nullptr};
    if (l.head ==nullptr){
        l.head =newNode;
        return;
    }
    Node *p=l.head;
    while (p->next!=nullptr){
        p=p->next;
    }
    p->next = newNode;
}

// TODO: trả về giá trị của node ở giữa danh sách: danh sách có n node thì đó là node ở vị trí n / 2 (chia lấy phần nguyên), tức là khi n chẵn thì lấy node thứ hai trong hai node giữa; danh sách rỗng thì trả về -1.
int middleValue(List l) {
    if (l.head==nullptr){
        return -1;
    }
    int n=0;
    for (Node *p=l.head;p!=nullptr;p=p->next){
        n++;
    }
    Node *pc = l.head;
    int c=0;
    while (c!=n/2){
        pc=pc->next;
        c++;
    }
    return pc->data;  // giá trị tạm, sửa lại
}

// Giải phóng toàn bộ danh sách
void removeAll(List &l) {
    while (l.head != NULL) {
        Node *p = l.head;
        l.head = p->next;
        delete p;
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
    cout << middleValue(l) << endl;
    removeAll(l);
    return 0;
}
