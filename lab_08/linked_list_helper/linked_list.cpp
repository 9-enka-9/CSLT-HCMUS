#include "linked_list.h"
#include <iostream>
#include <sstream>
#include <string>
#include <initializer_list>
#include <climits>  

using namespace std;

// bool add_pos(List*& L, int val, int pos){
//     if (L == nullptr){
//         if (pos !=0) return false;
//         L=new List{nullptr,nullptr};
//     }
    
//     int n = 0;
//     for (Node* cur = L->pHead; cur != nullptr; cur = cur->pNext) {
//         ++n;
//     }
//     if (pos>n) return false;
    
//     if (L->pHead == nullptr && pos != 0 ){
//         return false;
//     } else {
//         L->pHead = new Node{val,nullptr};
//         L->pTail = L->pHead;
//         return true;
//     }
    
//     Node *newNode = new Node{val, nullptr};
//     if (pos==0){
//         L->pHead = newNode;
//         if (n==0) L->pTail = newNode;
//         return true;
//     }
    
//     Node *p=L->pHead;
//     for (int i=0;i<pos;i++){
//         p=p->pNext;
//     }
//     if (pos==n){
//         L->pTail = newNode;
//         newNode -> pNext = nullptr;
//         p->pNext = newNode;
//         return true;
//     }
//     newNode -> pNext = p->pNext;
//     p->pNext = newNode;
//     return true;
// }

bool add_pos(List*& L, int val, int pos) {
    if (pos < 0) {
        return false;
    }

    if (L == nullptr) {
        if (pos != 0) {
            return false;
        }
        L = new List{nullptr, nullptr};
    }

    int n = 0;
    for (Node* cur = L->pHead; cur != nullptr; cur = cur->pNext) {
        ++n;
    }

    if (pos > n) {
        return false;
    }

    Node* newNode = new Node{val, nullptr};

    if (pos == 0) {
        newNode->pNext = L->pHead;
        L->pHead = newNode;
        if (L->pTail == nullptr) {
            L->pTail = newNode;
        }
        return true;
    }

    Node* prev = L->pHead;
    for (int i = 0; i < pos-1 ; ++i) {
        prev = prev->pNext;
    }

    newNode->pNext = prev->pNext;
    prev->pNext = newNode;

    if (newNode->pNext == nullptr) {
        L->pTail = newNode;
    }

    return true;
}

bool add_before(List*& L, int data, int val) {
    if (L == nullptr || L->pHead == nullptr) {
        return false;
    }

    if (L->pHead->key == val) {
        Node* newNode = new Node{data, L->pHead};
        L->pHead = newNode;
        return true;
    }

    Node* prev = L->pHead;
    while (prev->pNext != nullptr && prev->pNext->key != val) {
        prev = prev->pNext;
    }

    if (prev->pNext == nullptr) {
        return false;
    }

    Node* newNode = new Node{data, prev->pNext};
    prev->pNext = newNode;
    return true;
}

bool add_after(List*& L, int data, int val) {
    if (L == nullptr || L->pHead == nullptr) {
        return false;
    }

    Node* cur = L->pHead;
    while (cur != nullptr && cur->key != val) {
        cur = cur->pNext;
    }

    if (cur == nullptr) {
        return false;
    }

    Node* newNode = new Node{data, cur->pNext};
    cur->pNext = newNode;

    if (cur == L->pTail) {
        L->pTail = newNode;
    }

    return true;
}

void remove_head(List*& L) {
    if (L == nullptr || L->pHead == nullptr) {
        return;
    }

    Node* temp = L->pHead;
    L->pHead = L->pHead->pNext;
    delete temp;

    if (L->pHead == nullptr) {
        L->pTail = nullptr;
    }
}

void remove_tail(List*& L) {
    if (L == nullptr || L->pHead == nullptr) {
        return;
    }

    if (L->pHead == L->pTail) {
        delete L->pHead;
        L->pHead = nullptr;
        L->pTail = nullptr;
        return;
    }

    Node* prev = L->pHead;
    while (prev->pNext != L->pTail) {
        prev = prev->pNext;
    }

    delete L->pTail;
    prev->pNext = nullptr;
    L->pTail = prev;
}

void remove_pos(List*& L, int pos) {
    if (L == nullptr || L->pHead == nullptr || pos < 0) {
        return;
    }

    if (pos == 0) {
        remove_head(L);
        return;
    }

    Node* prev = L->pHead;
    for (int i = 0; i < pos - 1 && prev != nullptr; ++i) {
        prev = prev->pNext;
    }

    if (prev == nullptr || prev->pNext == nullptr) {
        return;
    }

    Node* target = prev->pNext;
    prev->pNext = target->pNext;

    if (target == L->pTail) {
        L->pTail = prev;
    }

    delete target;
}


void remove_all(List*& L) {
    if (L == nullptr) {
        return;
    }

    Node* cur = L->pHead;
    while (cur != nullptr) {
        Node* nextNode = cur->pNext;
        delete cur;
        cur = nextNode;
    }

    delete L;
    L = nullptr;
}


void remove_before(List* L, int val) {
    if (L == nullptr || L->pHead == nullptr || L->pHead->pNext == nullptr) {
        return;
    }

    if (L->pHead->key == val) {
        return;
    }

    if (L->pHead->pNext->key == val) {
        Node* temp = L->pHead;
        L->pHead = L->pHead->pNext;
        delete temp;
        return;
    }


    Node* prev = L->pHead;
    while (prev->pNext != nullptr && prev->pNext->pNext != nullptr) {
        if (prev->pNext->pNext->key == val) {
            Node* target = prev->pNext;
            prev->pNext = target->pNext;
            delete target;
            return;
        }
        prev = prev->pNext;
    }
}

void remove_after(List* L, int val) {
    if (L == nullptr || L->pHead == nullptr) {
        return;
    }

    Node* cur = L->pHead;
    while (cur != nullptr && cur->key != val) {
        cur = cur->pNext;
    }


    if (cur == nullptr || cur->pNext == nullptr) {
        return;
    }

    Node* target = cur->pNext;
    cur->pNext = target->pNext;

    if (target == L->pTail) {
        L->pTail = cur;
    }

    delete target;
}

int count_elements(List* L) {
    if (L == nullptr) {
        return 0;
    }

    int count = 0;
    for (Node* cur = L->pHead; cur != nullptr; cur = cur->pNext) {
        ++count;
    }
    return count;
}

List* reverse_list(List* L) {
    if (L == nullptr) {
        return nullptr;
    }

    if (L->pHead == nullptr || L->pHead == L->pTail) {
        return L;
    }

    Node* prev = nullptr;
    Node* cur = L->pHead;
    L->pTail = L->pHead; 

    while (cur != nullptr) {
        Node* nextNode = cur->pNext;
        cur->pNext = prev;
        prev = cur;
        cur = nextNode;
    }

    L->pHead = prev;
    return L;
}


void remove_duplicate(List*& L) {
    if (L == nullptr || L->pHead == nullptr) {
        return;
    }

    Node* cur = L->pHead;
    while (cur != nullptr) {
        Node* runner = cur;
        while (runner->pNext != nullptr) {
            if (runner->pNext->key == cur->key) {
                Node* dup = runner->pNext;
                runner->pNext = dup->pNext;
                if (dup == L->pTail) {
                    L->pTail = runner;
                }
                delete dup;
            } else {
                runner = runner->pNext;
            }
        }
        cur = cur->pNext;
    }
}


bool remove_element(List*& L, int val) {
    if (L == nullptr || L->pHead == nullptr) {
        return false;
    }

    bool removed = false;


    while (L->pHead != nullptr && L->pHead->key == val) {
        Node* temp = L->pHead;
        L->pHead = L->pHead->pNext;
        delete temp;
        removed = true;
    }
    
    if (L->pHead == nullptr) {
        L->pTail = nullptr;
        return removed;
    }

    Node* cur = L->pHead;
    while (cur->pNext != nullptr) {
        if (cur->pNext->key == val) {
            Node* temp = cur->pNext;
            cur->pNext = temp->pNext;
            if (temp == L->pTail) {
                L->pTail = cur;
            }
            delete temp;
            removed = true;
        } else {
            cur = cur->pNext;
        }
    }

    return removed;
}

// bool add_before(List*& L, int data, int val){
    
// }

// bool add_after(List*& L, int data, int val);
// void remove_head(List*& L);
// void remove_tail(List*& L);
// void remove_pos(List*& L, int pos);
// void remove_all(List*& L);
// void remove_before(List* L, int val);
// void remove_after(List* L, int val);
// int count_elements(List* L);
// List* reverse_list(List* L);
// void remove_duplicate(List*& L);
// bool remove_element(List*& L, int val);
















// Node* create_node(int data){
//     Node *newNode = new Node;
//     newNode->key=data;
//     newNode->pNext = nullptr;
//     return newNode;
// }

// List* create_list(Node* p_node){
//     List *l = new List;
//     if (p_node==nullptr){
//         l->pHead = nullptr;
//         l->pTail = nullptr;
//         return l;
//     }
//     l->pHead = p_node;
//     l->pTail = p_node;
//     p_node->pNext = nullptr;
//     return l;
// }

// bool add_head(List*& L, int data){
//     Node *p = new Node;
//     p->key = data;
//     p->pNext = nullptr;
//     if (L == nullptr){
//         L = new List;
//         L->pHead = p;
//         L->pTail = p;
//         return true;
//     }
//     if (L->pHead == nullptr){
//         L->pHead = p;
//         L->pTail = p;
//     } else {
//         p->pNext = L->pHead;
//         L->pHead = p;
//     }
//     return true;
// }

// bool add_tail(List*& L, int data){
//     Node *p = new Node;
//     p->key = data;
//     p->pNext = nullptr;
//     if (L == nullptr){
//         L = new List;
//         L->pHead = p;
//         L->pTail = p;
//         return true;
//     }
//     if (L->pHead == nullptr){
//         L->pHead = p;
//         L->pTail = p;
//     } else {
//         L->pTail->pNext = p;
//         L->pTail = p;
//     }
//     return true;
// }

// void print_list(List* L){
//     if (L == nullptr || L->pHead == nullptr){
//         return;
//     }
//     if (L->pHead == L->pTail){
//         cout<<L->pHead->key;
//     } else {
//         Node *p = L->pHead;
//         while(p->pNext!=nullptr){
//             cout<<p->key<<" ";
//             p=p->pNext;
//         }
//         cout<<p->key;
//     }
// }