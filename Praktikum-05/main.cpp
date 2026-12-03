#include "linkList.h"
#include <iostream>

using namespace std;

int main() {
    LinkList listInt;
    createList(listInt);
    int menu, angka, cari;

    do {
        view(listInt);
        cout << "1. Insert First" << endl;
        cout << "2. Insert Last" << endl;
        cout << "3. Insert After" << endl;
        cout << "4. Delete First" << endl;
        cout << "5. Delete Last" << endl;
        cout << "6. Delete After" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih menu : ";
        cin >> menu;

        if (menu >= 1 && menu <= 3) {
            cout << "Masukkan angka : ";
            cin >> angka;
            address elm = createElm(angka);
            if (menu == 1) {
                insertFirst(listInt, elm);
            } else if (menu == 2) {
                insertLast(listInt, elm);
            } else {
                cout << "Insert setelah angka? ";
                cin >> cari;
                insertAfter(listInt, elm, cari);
            }
        } else if (menu == 4) {
            deleteFirst(listInt);
        } else if (menu == 5) {
            deleteLast(listInt);
        } else if (menu == 6) {
            cout << "Hapus angka berapa? ";
            cin >> cari;
            deleteAfter(listInt, cari);
        }
        cout << endl;
    } while (menu != 0);

    return 0;
}
