#include "doubleList.h"
#include <iostream>

using namespace std;

void createList(DoubleList &l) {
    l.first = NULL;
    l.last = NULL;
}

address createElm(int isi) {
    address p = new ElmDouble;
    p->info = isi;
    p->next = NULL;
    p->prev = NULL;
    return p;
}

void insertFirst(DoubleList &l, address p) {
    if (l.first == NULL && l.last == NULL) {
        l.first = p;
        l.last = p;
    } else {
        p->next = l.first;
        l.first->prev = p;
        l.first = p;
    }
}

void insertLast(DoubleList &l, address p) {
    if (l.first == NULL && l.last == NULL) {
        l.first = p;
        l.last = p;
    } else {
        p->prev = l.last;
        l.last->next = p;
        l.last = p;
    }
}

// menyisipkan p setelah elemen yang berisi nilai "cari"
void insertAfter(DoubleList &l, address p, int cari) {
    address q = searching(l, cari);
    if (q == NULL) {
        cout << "Elemen " << cari << " tidak ditemukan" << endl;
        delete p;
    } else if (q == l.last) {
        insertLast(l, p);
    } else {
        p->next = q->next;
        p->prev = q;
        q->next->prev = p;
        q->next = p;
    }
}

void deleteFirst(DoubleList &l, address &p) {
    p = NULL;
    if (l.first != NULL) {
        p = l.first;
        if (l.first == l.last) {
            l.first = NULL;
            l.last = NULL;
        } else {
            l.first = p->next;
            p->next = NULL;
            l.first->prev = NULL;
        }
    }
}

void deleteLast(DoubleList &l, address &p) {
    p = NULL;
    if (l.last != NULL) {
        p = l.last;
        if (l.first == l.last) {
            l.first = NULL;
            l.last = NULL;
        } else {
            l.last = p->prev;
            p->prev = NULL;
            l.last->next = NULL;
        }
    }
}

// melepas elemen yang berisi nilai "cari"
void deleteAfter(DoubleList &l, address &p, int cari) {
    p = searching(l, cari);
    if (p == NULL) return;                 // tidak ditemukan
    if (p == l.first) {
        deleteFirst(l, p);
    } else if (p == l.last) {
        deleteLast(l, p);
    } else {
        p->prev->next = p->next;
        p->next->prev = p->prev;
        p->next = NULL;
        p->prev = NULL;
    }
}

address searching(DoubleList l, int x) {
    address p = l.first;
    while (p != NULL && p->info != x) {
        p = p->next;
    }
    return p;
}

void view(DoubleList l) {
    cout << "Isi list : ";
    if (l.first == NULL) {
        cout << "[ ]";
    } else {
        for (address p = l.first; p != NULL; p = p->next) {
            cout << "[" << p->info << "]";
        }
    }
    cout << endl;
}
