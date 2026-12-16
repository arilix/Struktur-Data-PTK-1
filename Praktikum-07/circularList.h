#ifndef CIRCULARLIST_H_INCLUDED
#define CIRCULARLIST_H_INCLUDED

typedef struct ElmCircular *address;

struct ElmCircular {
    int info;
    address next;
};

struct CircularList {
    address first;
};

void createList(CircularList &l);
address createElm(int isi);

void insertFirst(CircularList &l, address p);
void insertLast(CircularList &l, address p);
void insertAfter(CircularList &l, address p, int cari);

void deleteFirst(CircularList &l, address &p);
void deleteLast(CircularList &l, address &p);
void deleteAfter(CircularList &l, address &p, int cari);

address searching(CircularList l, int x);
void view(CircularList l);

#endif // CIRCULARLIST_H_INCLUDED
