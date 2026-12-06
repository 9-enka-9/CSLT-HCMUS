#include<iostream>
using namespace std;

struct Node{
    int data;
    Node *pNext;
};

struct Queue
{
    Node  *head;
    Node  *tail;
    int size; 
};

Queue initQueue(){
    Queue q;
    q.head = nullptr;
    q.tail = nullptr;
    q.size = 0;
    return q;
}   

bool push(Queue &q, int x){
    Node *n = new Node{x, nullptr};
    if (q.size==0 || q.head == nullptr){
        q.head = n;
        q.tail = n;
        q.size++;
        return true;
    }
    q.tail->pNext = n;
    q.tail = n;
    q.size++;
    return true;
}

bool pop(Queue &q, int &x){
    if (q.head == nullptr) return false;
    if (q.size==1) {
        q.tail = nullptr;
    }
    Node *p = q.head;
    x = q.head->data;
    q.head = p->pNext;
    delete p;
    p = nullptr;
    q.size--;
    return true;
}

