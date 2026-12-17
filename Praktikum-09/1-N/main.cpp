#include <iostream>
#include "multiList1N.h"

using namespace std;

int main() {
    ListParent kelas;
    createListParent(kelas);

    insertParent(kelas, createElmParent(1, "IF-01"));
    insertParent(kelas, createElmParent(2, "IF-02"));
    insertParent(kelas, createElmParent(3, "IF-03"));

    insertChild(searchParent(kelas, 1), createElmChild(1001, "Andi"));
    insertChild(searchParent(kelas, 1), createElmChild(1002, "Budi"));
    insertChild(searchParent(kelas, 2), createElmChild(2001, "Cici"));

    cout << "=== Data awal ===" << endl;
    view(kelas);

    addressParent p = searchParentFromChild(kelas, 2001);
    if (p != NULL) cout << "\nCici berada di kelas " << p->nama << endl;

    setParent(kelas, 1002, 3);                       // Budi pindah ke IF-03
    ListChild yatim;
    createListChild(yatim);
    deleteRelation(searchParent(kelas, 2), 2001, yatim);   // Cici dilepas dari IF-02

    cout << "\n=== Setelah setParent & deleteRelation ===" << endl;
    view(kelas);
    cout << "Tanpa parent : ";
    viewChild(yatim);

    deleteParent(kelas, 1);
    cout << "\n=== Setelah deleteParent(1) ===" << endl;
    view(kelas);
    return 0;
}
