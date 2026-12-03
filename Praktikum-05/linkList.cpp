#include "linkList.h"
#include <iostream>

using namespace std;

void createList(LinkList &list) {
    list.first = NULL;
}

address createElm(int isi) {
    address p = new ElmList;   // alokasi memori secara dinamis
    p->info = isi;
    p->next = NULL;
    return p;
}

void insertFirst(LinkList &list, address p) {
    p->next = list.first;
    list.first = p;
}

void insertLast(LinkList &list, address p) {
    if (list.first == NULL) {
        list.first = p;
    } else {
        address q = list.first;
        while (q->next != NULL) {
            q = q->next;
        }
        q->next = p;
    }
}

// menyisipkan p setelah elemen yang berisi nilai "cari"
void insertAfter(LinkList &list, address p, int cari) {
    address q = searching(list, cari);
    if (q != NULL) {
        p->next = q->next;
        q->next = p;
    } else {
        cout << "Elemen " << cari << " tidak ditemukan" << endl;
        delete p;
    }
}

void deleteFirst(LinkList &list) {
    if (list.first != NULL) {
        address temp = list.first;
        list.first = temp->next;
        delete temp;
    }
}

void deleteLast(LinkList &list) {
    if (list.first != NULL) {
        if (list.first->next == NULL) {
            delete list.first;
            list.first = NULL;
        } else {
            address prec = list.first;
            while (prec->next->next != NULL) {
                prec = prec->next;
            }
            delete prec->next;
            prec->next = NULL;
        }
    }
}

// menghapus elemen yang berisi nilai "cari"
void deleteAfter(LinkList &list, int cari) {
    if (list.first == NULL) return;
    if (list.first->info == cari) {
        deleteFirst(list);
        return;
    }
    address prec = list.first;
    while (prec->next != NULL && prec->next->info != cari) {
        prec = prec->next;
    }
    if (prec->next != NULL) {
        address temp = prec->next;
        prec->next = temp->next;
        delete temp;
    } else {
        cout << "Elemen " << cari << " tidak ditemukan" << endl;
    }
}

// Skema sequential search: mengembalikan alamat elemen, atau NULL
address searching(LinkList list, int x) {
    address p = list.first;
    while (p != NULL && p->info != x) {
        p = p->next;
    }
    return p;
}

// Skema traversal
void view(LinkList list) {
    cout << "List : ";
    if (list.first == NULL) {
        cout << "kosong";
    } else {
        address p = list.first;
        while (p != NULL) {
            cout << p->info << " ";
            p = p->next;
        }
    }
    cout << endl;
}
