#include "linked_list.h"
#include <iostream>
#include <sstream>
#include <string>
#include <initializer_list>
#include <climits>  

using namespace std;

Node* create_node(int data){
    Node *newNode = new Node;
    newNode->key=data;
    newNode->pNext = nullptr;
    return newNode;
}

List* create_list(Node* p_node){
    List *l = new List;
    if (p_node==nullptr){
        l->pHead = nullptr;
        l->pTail = nullptr;
        return l;
    }
    l->pHead = p_node;
    l->pTail = p_node;
    p_node->pNext = nullptr;
    return l;
}

bool add_head(List*& L, int data){
    Node *p = new Node;
    p->key = data;
    p->pNext = nullptr;
    if (L == nullptr){
        L = new List;
        L->pHead = p;
        L->pTail = p;
        return true;
    }
    if (L->pHead == nullptr){
        L->pHead = p;
        L->pTail = p;
    } else {
        p->pNext = L->pHead;
        L->pHead = p;
    }
    return true;
}

bool add_tail(List*& L, int data){
    Node *p = new Node;
    p->key = data;
    p->pNext = nullptr;
    if (L == nullptr){
        L = new List;
        L->pHead = p;
        L->pTail = p;
        return true;
    }
    if (L->pHead == nullptr){
        L->pHead = p;
        L->pTail = p;
    } else {
        L->pTail->pNext = p;
        L->pTail = p;
    }
    return true;
}

void print_list(List* L){
    if (L == nullptr || L->pHead == nullptr){
        return;
    }
    if (L->pHead == L->pTail){
        cout<<L->pHead->key;
    } else {
        Node *p = L->pHead;
        while(p->pNext!=nullptr){
            cout<<p->key<<" ";
            p=p->pNext;
        }
        cout<<p->key;
    }
}