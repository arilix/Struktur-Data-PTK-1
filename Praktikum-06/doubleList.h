#ifndef DOUBLELIST_H_INCLUDED
#define DOUBLELIST_H_INCLUDED

typedef struct ElmDouble *address;

struct ElmDouble {
    int info;
    address next;
    address prev;
};

struct DoubleList {
    address first;
    address last;
};

void createList(DoubleList &l);
address createElm(int isi);

void insertFirst(DoubleList &l, address p);
void insertLast(DoubleList &l, address p);
void insertAfter(DoubleList &l, address p, int cari);

// p diisi alamat elemen yang dilepas dari list (NULL jika tidak ada)
void deleteFirst(DoubleList &l, address &p);
void deleteLast(DoubleList &l, address &p);
void deleteAfter(DoubleList &l, address &p, int cari);

address searching(DoubleList l, int x);
void view(DoubleList l);

#endif // DOUBLELIST_H_INCLUDED
