#include <iostream>
#include "circularList.h"

using namespace std;

int main() {
    CircularList l;
    createList(l);
    address p;

    insertLast(l, createElm(1));
    insertLast(l, createElm(2));
    insertLast(l, createElm(3));
    insertFirst(l, createElm(0));
    insertAfter(l, createElm(25), 2);
    view(l);

    deleteFirst(l, p);  cout << "hapus first : " << p->info << endl;  delete p;
    deleteLast(l, p);   cout << "hapus last  : " << p->info << endl;  delete p;
    deleteAfter(l, p, 25);
    if (p != NULL) { cout << "hapus 25    : " << p->info << endl; delete p; }
    view(l);

    return 0;
}
