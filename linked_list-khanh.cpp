#include "linked_list.h"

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

bool add_before(List*& L, int data, int val){
    if (L == nullptr)
        return false;
    int n = 0;
    for( Node* p = L->pHead; p != nullptr; p = p->pNext){
        if(p->key == val){
            add_pos(L,data,n);
            return 1;
        }
        n++;
    }
    return 0;
}

bool add_after(List*& L, int data, int val){
    if (L == nullptr)
        return 0;
    int n = 0;
    for( Node* p = L->pHead; p != nullptr; p = p->pNext){
        n++;
        if(p->key == val){
            add_pos(L,data,n);
            return 1;
        }
    }
    return 0;
}

void remove_head(List*& L){
    if(L == nullptr || L->pHead == nullptr)
        return;
    Node* p = L->pHead;
    L ->pHead = p->pNext;
    delete p ;
    if(L->pHead == nullptr)
        L->pTail = nullptr;
    
}

void remove_tail(List*& L){
    if(L == nullptr || L->pHead == nullptr)
        return;
    Node* p = L->pHead;
    if(p->pNext == nullptr){
        L->pHead = nullptr;
        L->pTail = nullptr;
        delete p;
        return;
    }
    for(; p->pNext->pNext != nullptr; p = p->pNext);
    L->pTail = p;
    p = p->pNext;
    delete p;
    L->pTail->pNext = nullptr;
}

void remove_pos(List*& L, int pos){
    if(pos < 0 || L == nullptr)
        return;
    if(pos == 0){
        remove_head(L);
        return;
    }
    Node* p = L->pHead;
    
    for(int c = 0; c < pos -1 && p!= nullptr; c++)
        p = p->pNext;
    if(p == nullptr || p->pNext == nullptr)
        return;
    Node* temp = p->pNext;
    p->pNext = temp->pNext;
    delete temp;
    if(p->pNext == nullptr)
        L->pTail = p;
}

void remove_all(List*& L){
    if(L == nullptr)
        return;
    
    while (L->pHead != nullptr)
        remove_head(L);
    delete L;
    L = nullptr;
}

void remove_before(List* L, int val){
    if(L == nullptr || L->pHead == nullptr)
        return;
    Node* p = L->pHead;
    if(p->key == val)
        return;
    p=p->pNext;
    int n = 1;
    for(; p != nullptr; p = p->pNext){
        if(p->key == val){
            remove_pos(L,n-1);
            return;
        }
        n++;
    }
}

void remove_after(List* L, int val){
    if(L == nullptr || L->pHead == nullptr)
        return;
    
    int n = 0;
    for(Node* p = L->pHead; p != nullptr; p = p->pNext){
        n++;
        if(p->key == val && p->pNext != nullptr){
            remove_pos(L,n);
            return;
        }

    }
}

int count_elements(List* L){
    if(L == nullptr || L->pHead == nullptr)
        return 0;
    int n = 0;
    for(Node* p =L->pHead; p != nullptr; p = p->pNext)
        n++;
    return n;
}

List* reverse_list(List* L){
    if (L == nullptr || L->pHead == nullptr)
        return L;
    Node* p = L->pHead;
    Node* temp = p->pNext;
    Node* back = p;
    p->pNext =nullptr;
    p = temp;

    while(p != nullptr){
        Node* temp = p->pNext;
        p->pNext = back;
        back = p;
        p = temp;
    }
    temp  = L->pHead;
    L->pHead = L->pTail;
    L->pTail = temp;
    return L;
}

void remove_duplicate(List*& L){
    if(L == nullptr)
        return;
    Node* p =L->pHead;
    for(int i = 0; p != nullptr ; ++i){
        Node * q = p->pNext;
        int j = i+1;
        while (q != nullptr){
            Node* next = q->pNext;
            if(p->key == q->key)
                remove_pos(L,j);
            else 
                j++;
            q = next;
        }
        p = p->pNext;
    }
}

bool remove_element(List*& L, int val){
    if(L == nullptr)
        return 0;
    Node*p = L->pHead;
    int i = 0;
    bool check = 0;
    while(p != nullptr){
        Node* next = p->pNext;
        if(p->key == val){
            remove_pos(L,i);
            check = 1;
        }
        else
            i++;
        p = next;
    }
    return check;
}