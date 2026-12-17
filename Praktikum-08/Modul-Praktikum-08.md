<p align="right"><b>Laboratorium Teknik Komputer</b></p>

# Praktikum 8 — Stack dan Queue Menggunakan List

## 8.1 Tujuan Praktikum

- Memahami konsep Stack dan Queue menggunakan List.
- Memahami konsep operasi-operasi dasar pada Stack dan Queue menggunakan List.
- Membuat program dengan Stack dan Queue menggunakan List.

## 8.2 Teori Singkat

### a. Stack

**Stack** (tumpukan) adalah struktur penyimpanan data dengan operasi **LIFO** (*Last In First Out*): data yang
terakhir masuk adalah yang pertama diproses. Contoh: tumpukan buku atau barang. Stack dapat direpresentasikan dengan
array (Praktikum 3) atau list.

Stack berbasis **single linked list** memakai operasi:

| Operasi stack | Operasi list |
|---------------|--------------|
| `push` | *insert first* |
| `pop` | *delete first* |
| `First(L)` | diganti menjadi `TOP(S)` |

### b. Queue

**Queue** (antrian) adalah penyimpanan data dengan skema **FIFO** (*First In First Out*). Elemen dimasukkan di
**Tail** dan diproses dari **Head**. Queue berbasis **single atau double linked list** memakai operasi:

| Operasi queue | Operasi list |
|---------------|--------------|
| `add` / `enqueue` | *insert last* |
| `del` / `dequeue` | *delete first* |
| `First(L)` | diganti menjadi `HEAD(Q)` |
| `Last(L)` | diganti menjadi `TAIL(Q)` |

### c. Gambar cara kerja

Pada kedua struktur, data disimpan sebagai node berantai. Yang berbeda hanya **dari ujung mana node dimasukkan
dan dikeluarkan**. Panah merah adalah penunjuk yang baru diubah pada langkah tersebut, dan kotak abu-abu adalah
node yang sudah dilepas dari struktur (alamatnya dikembalikan lewat `p`).

**Stack (LIFO).** `push` dan `pop` sama-sama terjadi di `top`, yaitu node pertama list. Data yang terakhir masuk
adalah yang pertama keluar.

![Urutan LIFO pada stack](gambar/p8-lifo.gif)

`push(s, p)` = *insert first*:

![push pada stack list](gambar/p8-push.gif)

`pop(s)` = *delete first*:

![pop pada stack list](gambar/p8-pop.gif)

**Queue (FIFO).** `add` memasukkan node di belakang (`tail`), `del` mengeluarkan node dari depan (`head`). Data yang
pertama masuk adalah yang pertama keluar. Queue pada praktikum ini memakai *double linked list* (`prev` dan `next`).

![Urutan FIFO pada queue](gambar/p8-fifo.gif)

`add(q, p)` = *insert last*:

![add pada queue list](gambar/p8-add.gif)

`del(q)` = *delete first*:

![del pada queue list](gambar/p8-del.gif)

## 8.3 Pelaksanaan Praktikum — Stack

### a. `stackList.h`

```cpp
#ifndef STACKLIST_H_INCLUDED
#define STACKLIST_H_INCLUDED

typedef struct ElmStack *address;

struct ElmStack {
    int info;
    address next;
};

struct Stack {
    address top;
};

void createStack(Stack &s);
address createElm(int isi);
bool isEmpty(Stack s);
void push(Stack &s, address p);
address pop(Stack &s);      // mengembalikan elemen yang dilepas (NULL jika kosong)
int peek(Stack s);
void view(Stack s);

#endif // STACKLIST_H_INCLUDED
```

### b. `stackList.cpp`

```cpp
#include "stackList.h"
#include <iostream>

using namespace std;

void createStack(Stack &s) {
    s.top = NULL;
}

address createElm(int isi) {
    address p = new ElmStack;
    p->info = isi;
    p->next = NULL;
    return p;
}

bool isEmpty(Stack s) {
    return s.top == NULL;          // perhatikan: == (perbandingan), bukan =
}

// push = insert first
void push(Stack &s, address p) {
    p->next = s.top;
    s.top = p;
}

// pop = delete first
address pop(Stack &s) {
    address p = s.top;
    if (p != NULL) {
        s.top = p->next;
        p->next = NULL;
    }
    return p;
}

int peek(Stack s) {
    if (isEmpty(s)) {
        cout << "Stack Kosong" << endl;
        return -1;
    }
    return s.top->info;
}

void view(Stack s) {
    cout << "Isi Stack (top -> bawah) : ";
    if (isEmpty(s)) {
        cout << "[ ]";
    } else {
        for (address p = s.top; p != NULL; p = p->next) {
            cout << "[" << p->info << "]";
        }
    }
    cout << endl;
}
```

> **Perhatikan** `isEmpty`: gunakan `==` (perbandingan), bukan `=` (penugasan). Penulisan `return s.top = NULL;`
> akan mengosongkan stack setiap kali `isEmpty` dipanggil.

### c. `main.cpp`

```cpp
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
```

## 8.4 Pelaksanaan Praktikum — Queue

### a. `queueList.h`

```cpp
#ifndef QUEUELIST_H_INCLUDED
#define QUEUELIST_H_INCLUDED

typedef struct ElmQueue *address;

struct ElmQueue {
    int info;
    address next;
    address prev;
};

struct Queue {
    address head;
    address tail;
};

void createQueue(Queue &q);
address createElmQueue(int isi);
bool isEmpty(Queue q);
void add(Queue &q, address p);      // enqueue = insert last
address del(Queue &q);              // dequeue = delete first
void view(Queue q);

#endif // QUEUELIST_H_INCLUDED
```

### b. `queueList.cpp`

```cpp
#include "queueList.h"
#include <iostream>

using namespace std;

void createQueue(Queue &q) {
    q.head = NULL;
    q.tail = NULL;
}

address createElmQueue(int isi) {
    address p = new ElmQueue;
    p->info = isi;
    p->next = NULL;
    p->prev = NULL;
    return p;
}

bool isEmpty(Queue q) {
    return (q.head == NULL) && (q.tail == NULL);
}

void add(Queue &q, address p) {
    if (isEmpty(q)) {
        q.head = p;
        q.tail = p;
    } else {
        p->prev = q.tail;
        q.tail->next = p;
        q.tail = p;
    }
}

address del(Queue &q) {
    address p = q.head;
    if (p != NULL) {
        if (q.head == q.tail) {
            q.head = NULL;
            q.tail = NULL;
        } else {
            q.head = p->next;
            p->next = NULL;
            q.head->prev = NULL;
        }
    }
    return p;
}

void view(Queue q) {
    cout << "Isi Queue : ";
    if (isEmpty(q)) {
        cout << "[ ]";
    } else {
        for (address p = q.head; p != NULL; p = p->next) {
            cout << "[" << p->info << "]";
        }
    }
    cout << endl;
}
```

### c. `main.cpp`

```cpp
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
```

## 8.5 Latihan Soal

Ubah kode **Queue** di atas agar elemennya menyimpan informasi Mahasiswa berupa **Nama, NIM, dan Umur** (gunakan
tipe data bentukan). Menu program:

```text
=========== Program ============
1. ADD
2. DEL
3. EXIT
Masukkan pilihan anda :
```

Pada pilihan **ADD**, program meminta Nama, NIM, dan Umur, lalu menampilkan isi queue dari `head` sampai `tail`.

## 8.6 Tugas Rumah

Lakukan hal yang sama (data Mahasiswa: Nama, NIM, Umur) tetapi menggunakan kode **Stack**.

## 8.7 Tugas Pendahuluan

**Gudang Parkir Satu Pintu dan Pencucian Mobil**

Sebuah lahan parkir berupa **lorong sempit satu pintu**: mobil terakhir yang masuk berada paling dekat pintu.
Bila mobil di tengah ingin keluar, mobil-mobil di depannya harus **dikeluarkan sementara** lalu dimasukkan kembali
dengan urutan semula. Setiap mobil yang dikeluarkan sementara dihitung sebagai satu **manuver**.

Mobil yang keluar kemudian masuk ke **antrian pencucian mobil** (FIFO) dan dicuci sesuai urutan kedatangan.

Buat program (berbasis list) yang menyimpan jumlah manuver tiap mobil, dan melaporkan mobil dengan manuver terbanyak.
