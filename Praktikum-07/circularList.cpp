#include "circularList.h"
#include <iostream>

using namespace std;

void createList(CircularList &l) {
    l.first = NULL;
}

address createElm(int isi) {
    address p = new ElmCircular;
    p->info = isi;
    p->next = NULL;
    return p;
}

// mencari elemen terakhir (elemen yang next-nya adalah first)
static address lastElm(CircularList l) {
    address q = l.first;
    while (q->next != l.first) {
        q = q->next;
    }
    return q;
}

void insertFirst(CircularList &l, address p) {
    if (l.first == NULL) {
        l.first = p;
        p->next = p;                 // menunjuk dirinya sendiri
    } else {
        address last = lastElm(l);
        p->next = l.first;
        last->next = p;
        l.first = p;
    }
}

void insertLast(CircularList &l, address p) {
    if (l.first == NULL) {
        l.first = p;
        p->next = p;
    } else {
        address last = lastElm(l);
        last->next = p;
        p->next = l.first;
    }
}

void insertAfter(CircularList &l, address p, int cari) {
    address q = searching(l, cari);
    if (q == NULL) {
        cout << "Elemen " << cari << " tidak ditemukan" << endl;
        delete p;
    } else {
        p->next = q->next;
        q->next = p;
    }
}

void deleteFirst(CircularList &l, address &p) {
    p = NULL;
    if (l.first != NULL) {
        p = l.first;
        if (p->next == p) {          // hanya satu elemen
            l.first = NULL;
        } else {
            address last = lastElm(l);
            l.first = p->next;
            last->next = l.first;
        }
        p->next = NULL;
    }
}

void deleteLast(CircularList &l, address &p) {
    p = NULL;
    if (l.first != NULL) {
        if (l.first->next == l.first) {
            p = l.first;
            l.first = NULL;
        } else {
            address prec = l.first;
            while (prec->next->next != l.first) {
                prec = prec->next;
            }
            p = prec->next;
            prec->next = l.first;
        }
        p->next = NULL;
    }
}

// melepas elemen yang berisi nilai "cari"
void deleteAfter(CircularList &l, address &p, int cari) {
    p = NULL;
    if (l.first == NULL) return;
    if (l.first->info == cari) {
        deleteFirst(l, p);
        return;
    }
    address prec = l.first;
    while (prec->next != l.first && prec->next->info != cari) {
        prec = prec->next;
    }
    if (prec->next != l.first) {
        p = prec->next;
        prec->next = p->next;
        p->next = NULL;
    }
}

address searching(CircularList l, int x) {
    if (l.first == NULL) return NULL;
    address p = l.first;
    do {
        if (p->info == x) return p;
        p = p->next;
    } while (p != l.first);
    return NULL;
}

void view(CircularList l) {
    cout << "Isi list : ";
    if (l.first == NULL) {
        cout << "[ ]";
    } else {
        address p = l.first;
        do {
            cout << "[" << p->info << "]->";
            p = p->next;
        } while (p != l.first);
        cout << "(kembali ke " << l.first->info << ")";
    }
    cout << endl;
}
