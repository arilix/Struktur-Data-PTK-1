#include <iostream>
#include "multiListMN.h"

using namespace std;

int main() {
    ListParent mk;
    ListChild mhs;
    createListParent(mk);
    createListChild(mhs);

    insertParent(mk, createElmParent("ASD", "Algoritma & Struktur Data"));
    insertParent(mk, createElmParent("BD", "Basis Data"));
    insertParent(mk, createElmParent("JK", "Jaringan Komputer"));

    insertChild(mhs, createElmChild(1001, "Andi"));
    insertChild(mhs, createElmChild(1002, "Budi"));
    insertChild(mhs, createElmChild(1003, "Cici"));

    addParentToOneChild(mk, searchChild(mhs, 1001), "ASD");
    addParentToOneChild(mk, searchChild(mhs, 1001), "BD");
    addParentToOneChild(mk, searchChild(mhs, 1002), "ASD");
    addParentToOneChild(mk, searchChild(mhs, 1003), "BD");
    addParentToOneChild(mk, searchChild(mhs, 1003), "JK");

    cout << "=== Data awal ===" << endl;
    view(mk);
    cout << endl;
    searchParentFromChild(mk, 1001);
    searchChildFromParent(mk, "ASD");

    deleteParentFromChild(mk, 1001, "BD");
    deleteChild(mk, mhs, 1003);
    cout << "\n=== Setelah deleteParentFromChild(1001, BD) & deleteChild(1003) ===" << endl;
    view(mk);

    deleteParent(mk, "JK");
    cout << "\n=== Setelah deleteParent(JK) ===" << endl;
    view(mk);
    return 0;
}
