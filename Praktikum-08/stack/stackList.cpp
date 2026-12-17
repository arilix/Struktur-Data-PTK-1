#include "stackList.h"
#include <iostream>

using namespace std;

void createStack(Stack &s) {
    s.top = NULL;
}

address createElm(int isi) {
    address p = new ElmStack;
    p->info = isi;
    p->next = NULL;
    return p;
}

bool isEmpty(Stack s) {
    return s.top == NULL;          // perhatikan: == (perbandingan), bukan =
}

// push = insert first
void push(Stack &s, address p) {
    p->next = s.top;
    s.top = p;
}

// pop = delete first
address pop(Stack &s) {
    address p = s.top;
    if (p != NULL) {
        s.top = p->next;
        p->next = NULL;
    }
    return p;
}

int peek(Stack s) {
    if (isEmpty(s)) {
        cout << "Stack Kosong" << endl;
        return -1;
    }
    return s.top->info;
}

void view(Stack s) {
    cout << "Isi Stack (top -> bawah) : ";
    if (isEmpty(s)) {
        cout << "[ ]";
    } else {
        for (address p = s.top; p != NULL; p = p->next) {
            cout << "[" << p->info << "]";
        }
    }
    cout << endl;
}
