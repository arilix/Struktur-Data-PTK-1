#include <iostream>
#include "queueList.h"

using namespace std;

int main() {
    Queue q;
    createQueue(q);
    int isi, pil;
    bool stop = false;

    while (!stop) {
        cout << "=========== Program ============" << endl;
        view(q);
        cout << "1. ADD" << endl;
        cout << "2. DEL" << endl;
        cout << "3. EXIT" << endl;
        cout << "Masukkan pilihan anda : ";
        cin >> pil;

        if (pil == 1) {
            cout << "Masukkan angka : ";
            cin >> isi;
            add(q, createElmQueue(isi));
        } else if (pil == 2) {
            address p = del(q);
            if (p != NULL) {
                cout << "Angka " << p->info << " keluar dari antrian" << endl;
                delete p;
            } else {
                cout << "Queue Kosong" << endl;
            }
        } else {
            stop = true;
        }
        cout << endl;
    }
    return 0;
}
