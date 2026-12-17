#include "queueList.h"
#include <iostream>

using namespace std;

void createQueue(Queue &q) {
    q.head = NULL;
    q.tail = NULL;
}

address createElmQueue(int isi) {
    address p = new ElmQueue;
    p->info = isi;
    p->next = NULL;
    p->prev = NULL;
    return p;
}

bool isEmpty(Queue q) {
    return (q.head == NULL) && (q.tail == NULL);
}

void add(Queue &q, address p) {
    if (isEmpty(q)) {
        q.head = p;
        q.tail = p;
    } else {
        p->prev = q.tail;
        q.tail->next = p;
        q.tail = p;
    }
}

address del(Queue &q) {
    address p = q.head;
    if (p != NULL) {
        if (q.head == q.tail) {
            q.head = NULL;
            q.tail = NULL;
        } else {
            q.head = p->next;
            p->next = NULL;
            q.head->prev = NULL;
        }
    }
    return p;
}

void view(Queue q) {
    cout << "Isi Queue : ";
    if (isEmpty(q)) {
        cout << "[ ]";
    } else {
        for (address p = q.head; p != NULL; p = p->next) {
            cout << "[" << p->info << "]";
        }
    }
    cout << endl;
}
