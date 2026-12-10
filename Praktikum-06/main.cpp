#include <iostream>
#include "doubleList.h"

using namespace std;

int main() {
    DoubleList l;
    createList(l);
    int isi, pilihan, cari;
    address p;
    bool stop = false;

    while (!stop) {
        cout << "=========== Program ============" << endl;
        view(l);
        cout << "1. Insert First" << endl;
        cout << "2. Insert Last" << endl;
        cout << "3. Insert After" << endl;
        cout << "4. Delete First" << endl;
        cout << "5. Delete Last" << endl;
        cout << "6. Delete After" << endl;
        cout << "7. Keluar" << endl;
        cout << "Masukkan pilihan anda : ";
        cin >> pilihan;

        if (pilihan == 1) {
            cout << "Masukkan angka : ";
            cin >> isi;
            insertFirst(l, createElm(isi));
        } else if (pilihan == 2) {
            cout << "Masukkan angka : ";
            cin >> isi;
            insertLast(l, createElm(isi));
        } else if (pilihan == 3) {
            cout << "Masukkan angka : ";
            cin >> isi;
            cout << "Masukkan angka sebelumnya : ";
            cin >> cari;
            insertAfter(l, createElm(isi), cari);
        } else if (pilihan == 4) {
            deleteFirst(l, p);
            if (p != NULL) {
                cout << "Angka " << p->info << " dihapus" << endl;
                delete p;
            } else {
                cout << "List kosong" << endl;
            }
        } else if (pilihan == 5) {
            deleteLast(l, p);
            if (p != NULL) {
                cout << "Angka " << p->info << " dihapus" << endl;
                delete p;
            } else {
                cout << "List kosong" << endl;
            }
        } else if (pilihan == 6) {
            cout << "Masukkan angka yang akan dihapus : ";
            cin >> cari;
            deleteAfter(l, p, cari);
            if (p != NULL) {
                cout << "Angka " << p->info << " dihapus" << endl;
                delete p;
            } else {
                cout << "Data yang dicari tidak ada" << endl;
            }
        } else if (pilihan == 7) {
            stop = true;
        }
        cout << endl;
    }
    return 0;
}
