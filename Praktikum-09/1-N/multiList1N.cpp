#include "multiList1N.h"
#include <iostream>

using namespace std;

void createListParent(ListParent &L) { L.first = NULL; }
void createListChild(ListChild &L) { L.first = NULL; }

addressParent createElmParent(int kode, string nama) {
    addressParent p = new ElmParent;
    p->kode = kode;
    p->nama = nama;
    p->next = NULL;
    createListChild(p->child);
    return p;
}

addressChild createElmChild(int nim, string nama) {
    addressChild c = new ElmChild;
    c->nim = nim;
    c->nama = nama;
    c->next = NULL;
    return c;
}

void insertParent(ListParent &L, addressParent p) {
    if (L.first == NULL) {
        L.first = p;
    } else {
        addressParent q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
}

void insertChild(addressParent parent, addressChild c) {
    if (parent->child.first == NULL) {
        parent->child.first = c;
    } else {
        addressChild q = parent->child.first;
        while (q->next != NULL) q = q->next;
        q->next = c;
    }
}

addressParent searchParent(ListParent L, int kode) {
    addressParent p = L.first;
    while (p != NULL && p->kode != kode) p = p->next;
    return p;
}

addressChild searchChild(ListChild L, int nim) {
    addressChild c = L.first;
    while (c != NULL && c->nim != nim) c = c->next;
    return c;
}

addressChild searchChildFromParent(addressParent parent, int nim) {
    return (parent == NULL) ? NULL : searchChild(parent->child, nim);
}

addressParent searchParentFromChild(ListParent L, int nim) {
    for (addressParent p = L.first; p != NULL; p = p->next) {
        if (searchChild(p->child, nim) != NULL) return p;
    }
    return NULL;
}

// melepas anak dari sub-list parent; mengembalikan alamatnya (NULL jika tidak ada)
static addressChild detachChild(addressParent parent, int nim) {
    addressChild c = parent->child.first;
    if (c == NULL) return NULL;
    if (c->nim == nim) {
        parent->child.first = c->next;
        c->next = NULL;
        return c;
    }
    while (c->next != NULL && c->next->nim != nim) c = c->next;
    if (c->next == NULL) return NULL;
    addressChild target = c->next;
    c->next = target->next;
    target->next = NULL;
    return target;
}

void deleteRelation(addressParent parent, int nim, ListChild &lepas) {
    addressChild c = detachChild(parent, nim);
    if (c != NULL) {
        c->next = lepas.first;       // anak yatim dikumpulkan di list lain
        lepas.first = c;
    }
}

void deleteChild(addressParent parent, int nim) {
    addressChild c = detachChild(parent, nim);
    if (c != NULL) delete c;
}

void setParent(ListParent &L, int nim, int kodeParentBaru) {
    addressParent lama = searchParentFromChild(L, nim);
    addressParent baru = searchParent(L, kodeParentBaru);
    if (lama == NULL || baru == NULL) {
        cout << "Anak atau parent tidak ditemukan" << endl;
        return;
    }
    addressChild c = detachChild(lama, nim);
    insertChild(baru, c);
}

void deleteParent(ListParent &L, int kode) {
    addressParent p = L.first;
    addressParent prec = NULL;
    while (p != NULL && p->kode != kode) {
        prec = p;
        p = p->next;
    }
    if (p == NULL) return;
    if (prec == NULL) L.first = p->next; else prec->next = p->next;
    while (p->child.first != NULL) {          // hapus semua anaknya
        addressChild c = p->child.first;
        p->child.first = c->next;
        delete c;
    }
    delete p;
}

void viewChild(ListChild L) {
    if (L.first == NULL) {
        cout << "(tidak ada anak)";
    } else {
        for (addressChild c = L.first; c != NULL; c = c->next) {
            cout << "[" << c->nim << ", " << c->nama << "] ";
        }
    }
    cout << endl;
}

void view(ListParent L) {
    for (addressParent p = L.first; p != NULL; p = p->next) {
        cout << p->kode << ", " << p->nama << " -> ";
        viewChild(p->child);
    }
}
