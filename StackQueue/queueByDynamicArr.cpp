#include<iostream>
using namespace std;

struct Queue
{
    int  *data;
    int   size;
    int   in;
    int   out;
    int   count;
};

Queue initQueue(int initialSize = 10){
    Queue q;
    q.size = initialSize;
    q.data = new int[q.size];
    q.in = 0;
    q.out = 0;
    q.count = 0;
}

bool push(Queue &q, int d){
    if (q.count == q.size)  return false;
    q.data[q.in] = d;
    q.in = (q.in+1)%q.size;
    q.count++;
    return true;
}

bool pop(Queue &q, int &d){
    if (q.count == 0) return false;
    d = q.data[q.out];
    q.out = (q.out+1)%q.size;
    q.count--;
    return true;
}
