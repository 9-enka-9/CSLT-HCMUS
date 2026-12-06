#include<iostream>
using namespace std;

struct Stack{
    int *data;
    int size;
    int top;
};

void push(Stack *&st, int key){
    //top ban dau la -1
    if (st==nullptr){
        st = new Stack{nullptr, 0, -1};
        st->data = new int[1];
        st->data[0] = key;
        st->size++;
        st->top=key;
        return;
    }   
    if (st->size==0){
        st->data = new int[1];
        st->data[0] = key;
        st->size++;
        st->top = key;
    } else {
        int *arr = new int[st->size+1];
        for (int i=0;i<st->size;i++){
            arr[i] = st->data[i];
        }
        delete[] st->data;
        arr[st->size] = key;
        st->size++;
        st->top = key;
        st->data = arr;
    }
}

bool pop(Stack *&st, int &d){
    if (st == nullptr) {
        st = new Stack;
        st->data = nullptr;
        st->size=0;
        st->top = -1;
        return false;
    }
    if (st->size==0) return false;
    d = st->top;
    int *arr= new int[st->size-1];
    for (int i=0;i<st->size-1;i++){
        arr[i] = st->data[i];
    }
    delete[] st->data;
    st->data = arr;
    st->size--;
    st->top = st->data[st->size];
    return true;
}

int main(){
    Stack *st=new Stack;
    push(st, 5);
    for (int i=0;i<st->size;i++){
        cout<<st->data[i]<<" ";
    }
    cout<<endl;
    push(st,6);
    for (int i=0;i<st->size;i++){
        cout<<st->data[i]<<" ";
    }
    cout<<endl;
    int d;
    pop(st,d);
    for (int i=0;i<st->size;i++){
        cout<<st->data[i]<<" ";
    }
    delete st;
}