#include<iostream>
using namespace std;


struct Stack{
    Node *top;
};


struct Node{
    int data;
    Node *pNext;
};

void push(Stack &st, int d){
    Node *newNode = new Node {d, nullptr};
    st.top->pNext = newNode;
    st.top = newNode;
}

bool pop(Stack &st) {
    if (st.top == nullptr) return false;
    Node *temp = st.top;
    st.top = st.top->pNext; // gan cho nullptr
    delete temp;
}