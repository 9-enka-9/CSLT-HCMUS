#include <iostream>
#include <iostream>
#include <sstream>
#include <string>
#include <initializer_list>
#include <climits>
#include "linked_list_helper/linked_list.h"
#include "double_linked_list_helper/double_linked_list.h"
#include "stack_queue_helper/stack_queue.h"

using namespace std;

void printList(List* L) {
    if (L == nullptr || L->pHead == nullptr) {
        cout << "[Rong]\n";
        return;
    }
    Node* cur = L->pHead;
    while (cur != nullptr) {
        cout << cur->key;
        if (cur->pNext != nullptr) cout << " -> ";
        cur = cur->pNext;
    }
    cout << " | pHead: " << L->pHead->key
         << ", pTail: " << L->pTail->key << "\n";
}

// Hàm tiện ích tạo nhanh danh sách từ initializer_list để test
List* makeList(initializer_list<int> vals) {
    List* L = new List{nullptr, nullptr};
    for (int v : vals) {
        Node* n = new Node{v, nullptr};
        if (L->pHead == nullptr) {
            L->pHead = L->pTail = n;
        } else {
            L->pTail->pNext = n;
            L->pTail = n;
        }
    }
    return L;
}

int main() {
    cout << boolalpha;

    // 1. Test add_pos
    cout << "=== 1. add_pos ===\n";
    List* L = nullptr;
    cout << "L=null, pos=1 (false): " << add_pos(L, 10, 1) << " -> "; printList(L);
    cout << "L=null, pos=0 (true):  " << add_pos(L, 10, 0) << " -> "; printList(L);
    cout << "pos=0 (dau):           " << add_pos(L, 5, 0)  << " -> "; printList(L);
    cout << "pos=2 (cuoi):          " << add_pos(L, 20, 2) << " -> "; printList(L);
    cout << "pos=2 (giua):          " << add_pos(L, 15, 2) << " -> "; printList(L);
    cout << "pos=99 (sai):          " << add_pos(L, 99, 99)<< " -> "; printList(L);

    // 2. Test add_before
    cout << "\n=== 2. add_before ===\n";
    cout << "Truoc 5 (dau):         " << add_before(L, 1, 5)  << " -> "; printList(L);
    cout << "Truoc 15 (giua):       " << add_before(L, 12, 15)<< " -> "; printList(L);
    cout << "Truoc 100 (khong co):  " << add_before(L, 77, 100)<< " -> "; printList(L);

    // 3. Test add_after
    cout << "\n=== 3. add_after ===\n";
    cout << "Sau 20 (cuoi):         " << add_after(L, 25, 20) << " -> "; printList(L);
    cout << "Sau 10 (giua):         " << add_after(L, 11, 10) << " -> "; printList(L);
    cout << "Sau 100 (khong co):    " << add_after(L, 88, 100)<< " -> "; printList(L);

    // 4. Test remove_head
    cout << "\n=== 4. remove_head ===\n";
    remove_head(L);
    printList(L);

    // 5. Test remove_tail
    cout << "\n=== 5. remove_tail ===\n";
    remove_tail(L);
    printList(L);

    // 6. Test remove_pos
    cout << "\n=== 6. remove_pos ===\n";
    remove_pos(L, 2);
    printList(L);
    remove_pos(L, -1); // khong hop le
    printList(L);

    // 8. Test remove_before
    cout << "\n=== 8. remove_before ===\n";
    remove_before(L, 5);  // o dau -> giu nguyen
    printList(L);
    remove_before(L, 12); // xoa node truoc 12
    printList(L);

    // 9. Test remove_after
    cout << "\n=== 9. remove_after ===\n";
    remove_after(L, 20); // o cuoi -> giu nguyen
    printList(L);
    remove_after(L, 10); // xoa node sau 10
    printList(L);

    // 10. Test count_elements
    cout << "\n=== 10. count_elements ===\n";
    cout << "So phan tu: " << count_elements(L) << "\n";

    // 11. Test reverse_list
    cout << "\n=== 11. reverse_list ===\n";
    L = reverse_list(L);
    printList(L);

    // 12. Test remove_duplicate
    cout << "\n=== 12. remove_duplicate ===\n";
    remove_all(L);
    L = makeList({3, 1, 3, 2, 1, 4, 2, 3});
    cout << "Truoc xoa trung: "; printList(L);
    remove_duplicate(L);
    cout << "Sau xoa trung:   "; printList(L);

    // 13. Test remove_element
    cout << "\n=== 13. remove_element ===\n";
    cout << "Xoa tat ca 3 (true): " << remove_element(L, 3) << " -> "; printList(L);
    cout << "Xoa tat ca 9 (false):" << remove_element(L, 9) << " -> "; printList(L);

    // 7. Test remove_all
    cout << "\n=== 7. remove_all ===\n";
    remove_all(L);
    printList(L);
    cout << "count sau remove_all: " << count_elements(L) << "\n";

    return 0;
}
