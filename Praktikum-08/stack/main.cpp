#include <iostream>
#include "stackList.h"

using namespace std;

int main() {
    Stack stackInt;
    createStack(stackInt);
    int menu, angka;

    do {
        cout << "=========== Stack ============" << endl;
        view(stackInt);
        cout << "1. PUSH" << endl;
        cout << "2. POP" << endl;
        cout << "3. PEEK" << endl;
        cout << "0. EXIT" << endl;
        cout << "Pilih menu : ";
        cin >> menu;

        if (menu == 1) {
            cout << "Masukkan angka : ";
            cin >> angka;
            push(stackInt, createElm(angka));
        } else if (menu == 2) {
            address p = pop(stackInt);
            if (p != NULL) {
                cout << "Angka " << p->info << " dikeluarkan" << endl;
                delete p;
            } else {
                cout << "Stack Kosong" << endl;
            }
        } else if (menu == 3) {
            if (!isEmpty(stackInt)) {
                cout << "Top element : " << peek(stackInt) << endl;
            } else {
                cout << "Stack Kosong" << endl;
            }
        }
        cout << endl;
    } while (menu != 0);

    return 0;
}
