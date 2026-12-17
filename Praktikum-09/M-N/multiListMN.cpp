#include "multiListMN.h"
#include <iostream>

using namespace std;

void createListParent(ListParent &L) { L.first = NULL; }
void createListChild(ListChild &L) { L.first = NULL; }

addressParent createElmParent(string kode, string nama) {
    addressParent p = new ElmParent;
    p->kode = kode;
    p->nama = nama;
    p->relasi = NULL;
    p->next = NULL;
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

void insertChild(ListChild &L, addressChild c) {
    if (L.first == NULL) {
        L.first = c;
    } else {
        addressChild q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = c;
    }
}

addressParent searchParent(ListParent L, string kode) {
    addressParent p = L.first;
    while (p != NULL && p->kode != kode) p = p->next;
    return p;
}

addressChild searchChild(ListChild L, int nim) {
    addressChild c = L.first;
    while (c != NULL && c->nim != nim) c = c->next;
    return c;
}

// mencari relasi parent -> child tertentu
static addressRelasi searchRelasi(addressParent p, addressChild c) {
    addressRelasi r = p->relasi;
    while (r != NULL && r->child != c) r = r->next;
    return r;
}

// melepas relasi (r) dari sub-list milik parent p, lalu membebaskan memorinya
static void removeRelasi(addressParent p, addressChild c) {
    addressRelasi r = p->relasi;
    addressRelasi prec = NULL;
    while (r != NULL && r->child != c) {
        prec = r;
        r = r->next;
    }
    if (r == NULL) return;
    if (prec == NULL) p->relasi = r->next; else prec->next = r->next;
    delete r;
}

void addParentToOneChild(ListParent &L, addressChild c, string kodeParent) {
    addressParent p = searchParent(L, kodeParent);
    if (p == NULL || c == NULL) {
        cout << "Parent atau child tidak ditemukan" << endl;
        return;
    }
    if (searchRelasi(p, c) != NULL) {
        cout << c->nama << " sudah terdaftar di " << p->nama << endl;
        return;
    }
    addressRelasi r = new ElmRelasi;
    r->child = c;
    r->next = p->relasi;          // insert first pada sub-list relasi
    p->relasi = r;
}

void searchParentFromChild(ListParent L, int nim) {
    cout << "Mata kuliah milik NIM " << nim << " : ";
    bool ada = false;
    for (addressParent p = L.first; p != NULL; p = p->next) {
        for (addressRelasi r = p->relasi; r != NULL; r = r->next) {
            if (r->child->nim == nim) {
                cout << p->nama << "; ";
                ada = true;
            }
        }
    }
    if (!ada) cout << "(belum mengambil mata kuliah)";
    cout << endl;
}

void searchChildFromParent(ListParent L, string kode) {
    addressParent p = searchParent(L, kode);
    if (p == NULL) {
        cout << "Parent tidak ditemukan" << endl;
        return;
    }
    cout << "Peserta " << p->nama << " : ";
    if (p->relasi == NULL) cout << "(kosong)";
    for (addressRelasi r = p->relasi; r != NULL; r = r->next) {
        cout << r->child->nama << "; ";
    }
    cout << endl;
}

void deleteParentFromChild(ListParent &L, int nim, string kodeParent) {
    addressParent p = searchParent(L, kodeParent);
    if (p == NULL) return;
    for (addressRelasi r = p->relasi; r != NULL; r = r->next) {
        if (r->child->nim == nim) {
            removeRelasi(p, r->child);
            return;
        }
    }
}

void deleteChild(ListParent &L, ListChild &C, int nim) {
    addressChild c = searchChild(C, nim);
    if (c == NULL) return;
    for (addressParent p = L.first; p != NULL; p = p->next) {
        removeRelasi(p, c);        // putuskan semua relasi lebih dulu
    }
    if (C.first == c) {
        C.first = c->next;
    } else {
        addressChild q = C.first;
        while (q->next != c) q = q->next;
        q->next = c->next;
    }
    delete c;
}

void deleteParent(ListParent &L, string kode) {
    addressParent p = L.first;
    addressParent prec = NULL;
    while (p != NULL && p->kode != kode) {
        prec = p;
        p = p->next;
    }
    if (p == NULL) return;
    if (prec == NULL) L.first = p->next; else prec->next = p->next;
    while (p->relasi != NULL) {    // hapus relasi saja, child tetap ada
        addressRelasi r = p->relasi;
        p->relasi = r->next;
        delete r;
    }
    delete p;
}

void view(ListParent L) {
    for (addressParent p = L.first; p != NULL; p = p->next) {
        cout << p->kode << " - " << p->nama << " : ";
        if (p->relasi == NULL) cout << "(kosong)";
        for (addressRelasi r = p->relasi; r != NULL; r = r->next) {
            cout << "[" << r->child->nim << " " << r->child->nama << "] ";
        }
        cout << endl;
    }
}
