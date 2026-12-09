#include <bits/stdc++.h>


using namespace std;

struct Node {
    int key;
    Node *pNext;
};

struct List {
    Node *pHead;
    Node *pTail;
};


bool add_pos(List*& L, int val, int pos){
    // check so 0 
    if(pos < 0 )
        return 0;
    if(L == nullptr){
        if(pos == 0){
            Node* p = new Node({val,nullptr});
            L = new List({p,p});
            return 1;
        }
        return 0;
    }
    if(pos == 0){
        Node* p = new Node({val, L->pHead});
        L->pHead = p;
        if(L->pTail == nullptr)
            L->pTail = p;
        return 1;
    }
    Node* p = L->pHead;
    for(int c = 0 ; c < pos - 1 && p != nullptr; ++c){
        p = p->pNext;
    }

    if(p == nullptr )
        return  0;
    Node* f = new Node({val,p->pNext});
    p->pNext = f;
    if(p->pNext->pNext == nullptr)
        L->pTail = f;
    return 1;
      
}

int random_int(int a, int b) {
    static mt19937 rng(random_device{}());
    uniform_int_distribution<int> dist(a, b);
    return dist(rng);
}

void print_test(List* L) {
    for (Node* p = L->pHead; p != nullptr; p = p->pNext)
        cout << p->key << ' ';
    cout << '\n';
}

void sinh_test(){
//freopen("main.inp","r",stdin);
    List* L = new List{nullptr, nullptr};
    int n,x,val,pos;
    n = random_int(1, 5);
    cout << n <<"\n";
     for (int i = 0; i < n; ++i) {
        x = random_int(1,99);
        cout << x <<" ";
        add_pos(L, x, i);
    }
    cout <<"\n";

    val = random_int(1,99);
    pos = random_int(0, n);
    cout << val <<" " << pos <<"\n";
    add_pos(L, val, pos);
    print_test(L);

    while (L->pHead != nullptr) {
        Node* p = L->pHead;
        L->pHead = p->pNext;
        delete p;
    }
    delete L;
}


int main() {
    // TODO 
    freopen("main.inp","r",stdin); 
    int m;
    cin >> m;
    for(int i = 0; i < m; ++i)
        sinh_test();  
    // END TODO
    return 0;
}
