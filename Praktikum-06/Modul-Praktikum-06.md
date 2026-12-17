<p align="right"><b>Laboratorium Teknik Komputer</b></p>

# Praktikum 6 — Variasi List Linear: Double Linked List

## 6.1 Tujuan Praktikum

- Memahami konsep struktur data *Double Linked List*.
- Memahami konsep operasi-operasi dasar pada *Double Linked List*.
- Membuat program dengan menggunakan *Double Linked List*.

## 6.2 Teori Singkat

**Double linked list** (daftar berantai ganda) adalah struktur data linear yang terdiri dari simpul-simpul yang
terhubung melalui **dua pointer**: `prev` (ke simpul sebelumnya) dan `next` (ke simpul berikutnya). Karena itu list
dapat ditelusuri **maju dan mundur**. List juga menyimpan dua penunjuk: `first` dan `last`.

```text
 first                                                   last
   │                                                       │
   ▼                                                       ▼
NULL ◄─ prev│info│next ◄──► prev│info│next ◄──► prev│info│next ─► NULL
```

### Tipe dan primitif (notasi algoritmik)

```text
Type infotype : integer
Type address  : pointer to elmlist
Type elmlist  : < info : infotype, prev : address, next : address >
Type List     : < first : address, last : address >
L : List
P : address
```

**Pembuatan list baru**

```text
Procedure CreateList(I/O L : List)
Algoritma
    first(L) ← NULL
    last(L)  ← NULL
```

**Pembuatan elemen baru**

```text
Function CreateElm(x : infotype) → address
Kamus Lokal
    P : address
Algoritma
    Allocate(P)
    next(P) ← NULL
    prev(P) ← NULL
    info(P) ← x
    → P
```

**Insert First**

```text
Procedure insertFirst(I/O L : List, I P : address)
Algoritma
    if (first(L) = Null) and (last(L) = Null) then
        first(L) ← P
        last(L)  ← P
    else
        next(P)        ← first(L)
        prev(first(L)) ← P
        first(L)       ← P
    { endif }
```

**Insert Last**

```text
Procedure insertLast(I/O L : List, I P : address)
Algoritma
    if (first(L) = Null) and (last(L) = Null) then
        first(L) ← P
        last(L)  ← P
    else
        prev(P)       ← last(L)
        next(last(L)) ← P
        last(L)       ← P
    { endif }
```

**Insert After**

```text
Procedure insertAfter(I/O L : List, I P : address, I cari : infotype)
Kamus Lokal
    prec : address
Algoritma
    if (first(L) = Null) and (last(L) = Null) then
        first(L) ← P
        last(L)  ← P
    else
        prec ← first(L)
        while (info(prec) ≠ cari) and (next(prec) ≠ Null) do
            prec ← next(prec)
        { endwhile }
        if (info(prec) = cari) then
            next(P)    ← next(prec)
            prev(P)    ← prec
            if (next(prec) ≠ Null) then
                prev(next(prec)) ← P
            else
                last(L) ← P
            { endif }
            next(prec) ← P
        { endif }
    { endif }
```

**Delete First**

```text
Procedure deleteFirst(I/O L : List, O P : address)
Algoritma
    if (first(L) = Null) and (last(L) = Null) then
        output("List Kosong")
    else
        P ← first(L)
        if (first(L) = last(L)) then
            first(L) ← Null
            last(L)  ← Null
        else
            first(L)       ← next(P)
            next(P)        ← Null
            prev(first(L)) ← Null
        { endif }
    { endif }
```

**Delete Last**

```text
Procedure deleteLast(I/O L : List, O P : address)
Algoritma
    if (first(L) = Null) and (last(L) = Null) then
        output("List Kosong")
    else
        P ← last(L)
        if (first(L) = last(L)) then
            first(L) ← Null
            last(L)  ← Null
        else
            last(L)       ← prev(P)
            prev(P)       ← Null
            next(last(L)) ← Null
        { endif }
    { endif }
```

**Delete After** (menghapus elemen yang berisi nilai `cari`)

```text
Procedure deleteAfter(I/O L : List, O P : address, I cari : infotype)
Kamus Lokal
    prec : address
Algoritma
    P ← first(L)
    while (P ≠ Null) and (info(P) ≠ cari) do
        P ← next(P)
    { endwhile }
    if (P = Null) then
        output("Data tidak ditemukan")
    else if (P = first(L)) then
        deleteFirst(L, P)
    else if (P = last(L)) then
        deleteLast(L, P)
    else
        prec ← prev(P)
        next(prec)       ← next(P)
        prev(next(P))    ← prec
        next(P) ← Null
        prev(P) ← Null
    { endif }
```

### Ilustrasi operasi insert dan delete

Notasi `[10]` adalah satu simpul dengan `info` = 10. Tanda `<-->` berarti simpul saling menunjuk lewat `next` dan `prev`. Pada fungsi delete di modul ini, node tidak dihapus dari memori, tetapi dilepas dari list dan alamatnya dikembalikan lewat `p`.

**insertFirst(l, p)  —  menyisipkan node p di awal list**

```text
Sebelum:   first --> [10] <--> [20] <-- last        p --> [ 5]

Langkah:   1. p->next = l.first          (p menunjuk node 10)
           2. l.first->prev = p          (node 10 menunjuk balik ke p)
           3. l.first = p                (first berpindah ke p)

Sesudah:   first --> [ 5] <--> [10] <--> [20] <-- last
```

**insertLast(l, p)  —  menyisipkan node p di akhir list**

```text
Sebelum:   first --> [10] <--> [20] <-- last        p --> [30]

Langkah:   1. p->prev = l.last           (p menunjuk node 20)
           2. l.last->next = p           (node 20 menunjuk p)
           3. l.last = p                 (last berpindah ke p)

Sesudah:   first --> [10] <--> [20] <--> [30] <-- last

Karena ada penunjuk last, tidak perlu menelusuri list dari awal.
```

**insertAfter(l, p, cari)  —  menyisipkan p setelah node bernilai cari (cari = 10)**

```text
Sebelum:   first --> [10] <--> [30] <-- last        p --> [20]

Langkah:   1. q = searching(l, cari)     (q menunjuk node 10)
           2. p->next = q->next          (p menunjuk node 30)
           3. p->prev = q                (p menunjuk balik ke node 10)
           4. q->next->prev = p          (node 30 menunjuk balik ke p)
           5. q->next = p                (node 10 menunjuk p)

Sesudah:   first --> [10] <--> [20] <--> [30] <-- last

Jika q adalah node terakhir, operasi dialihkan ke insertLast.
```

**deleteFirst(l, p)  —  melepas node pertama**

```text
Sebelum:   first --> [10] <--> [20] <--> [30] <-- last

Langkah:   1. p = l.first                (p menunjuk node 10)
           2. l.first = p->next          (first pindah ke node 20)
           3. p->next = NULL             (node 10 dilepas dari node 20)
           4. l.first->prev = NULL       (node 20 tidak lagi menunjuk node 10)

Sesudah:   first --> [20] <--> [30] <-- last          p --> [10]

Jika list hanya berisi satu node, first dan last keduanya menjadi NULL.
```

**deleteLast(l, p)  —  melepas node terakhir**

```text
Sebelum:   first --> [10] <--> [20] <--> [30] <-- last

Langkah:   1. p = l.last                 (p menunjuk node 30)
           2. l.last = p->prev           (last pindah ke node 20)
           3. p->prev = NULL             (node 30 dilepas dari node 20)
           4. l.last->next = NULL        (node 20 menjadi ujung list)

Sesudah:   first --> [10] <--> [20] <-- last          p --> [30]
```

**deleteAfter(l, p, cari)  —  melepas node bernilai cari (cari = 20)**

```text
Sebelum:   first --> [10] <--> [20] <--> [30] <-- last

Langkah:   1. p = searching(l, cari)     (p menunjuk node 20)
           2. p->prev->next = p->next    (node 10 melompati node 20, menunjuk node 30)
           3. p->next->prev = p->prev    (node 30 menunjuk balik ke node 10)
           4. p->next = NULL
              p->prev = NULL             (node 20 terlepas sepenuhnya)

Sesudah:   first --> [10] <--> [30] <-- last          p --> [20]

Jika node yang dicari adalah first atau last, operasi dialihkan ke
deleteFirst atau deleteLast.
```

### Perbedaan dengan single linked list

Struktur *double linked list* menambah `prev` pada setiap node dan `last` pada list:

```cpp
// single                          // double
struct ElmList {                   struct ElmDouble {
    int info;                          int info;
    address next;                      address next;
};                                     address prev;      // tambahan
struct LinkList {                  };
    address first;                 struct DoubleList {
};                                     address first;
                                       address last;      // tambahan
                                   };
```

Dengan `prev` dan `last`, sebagian operasi menjadi lebih singkat, tetapi setiap perubahan harus menjaga **dua arah** penunjuk.

| Operasi | Single linked list | Double linked list |
|---------|--------------------|--------------------|
| Mengakses node terakhir | ditelusuri dari `first` sampai `next == NULL` | langsung lewat `l.last` |
| `insertFirst` | `p->next = first; first = p;` | ditambah `l.first->prev = p;` |
| `insertLast` | telusuri list, lalu `q->next = p;` | `p->prev = l.last; l.last->next = p; l.last = p;` (tanpa telusuri) |
| `insertAfter` | 2 penunjuk: `p->next`, `q->next` | 4 penunjuk: `p->next`, `p->prev`, `q->next->prev`, `q->next` |
| `deleteLast` | cari `prec` (node sebelum terakhir) lewat perulangan | `l.last = p->prev; l.last->next = NULL;` (tanpa telusuri) |
| `deleteAfter` | cari `prec`, lalu `prec->next = p->next` | tanpa `prec`: `p->prev->next = p->next; p->next->prev = p->prev;` |
| Kondisi kosong | `first == NULL` | `first` dan `last` keduanya `NULL` |
| Kondisi satu node | `first->next == NULL` | `first == last` |
| Penelusuran | hanya maju | maju (`next`) dan mundur (`prev`) |
| Memori | satu pointer per node | dua pointer per node |

Kesalahan yang paling sering pada *double linked list*: lupa memperbarui `prev`, lupa memperbarui `last`, atau
mengakses `q->next->prev` ketika `q` adalah node terakhir (`q->next == NULL`). Karena itu `insertAfter` pada
node terakhir dialihkan ke `insertLast`.

## 6.3 Pelaksanaan Praktikum

### a. Header (`doubleList.h`)

```cpp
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
```

### b. Source (`doubleList.cpp`)

```cpp
#include "doubleList.h"
#include <iostream>

using namespace std;

void createList(DoubleList &l) {
    l.first = NULL;
    l.last = NULL;
}

address createElm(int isi) {
    address p = new ElmDouble;
    p->info = isi;
    p->next = NULL;
    p->prev = NULL;
    return p;
}

void insertFirst(DoubleList &l, address p) {
    if (l.first == NULL && l.last == NULL) {
        l.first = p;
        l.last = p;
    } else {
        p->next = l.first;
        l.first->prev = p;
        l.first = p;
    }
}

void insertLast(DoubleList &l, address p) {
    if (l.first == NULL && l.last == NULL) {
        l.first = p;
        l.last = p;
    } else {
        p->prev = l.last;
        l.last->next = p;
        l.last = p;
    }
}

// menyisipkan p setelah elemen yang berisi nilai "cari"
void insertAfter(DoubleList &l, address p, int cari) {
    address q = searching(l, cari);
    if (q == NULL) {
        cout << "Elemen " << cari << " tidak ditemukan" << endl;
        delete p;
    } else if (q == l.last) {
        insertLast(l, p);
    } else {
        p->next = q->next;
        p->prev = q;
        q->next->prev = p;
        q->next = p;
    }
}

void deleteFirst(DoubleList &l, address &p) {
    p = NULL;
    if (l.first != NULL) {
        p = l.first;
        if (l.first == l.last) {
            l.first = NULL;
            l.last = NULL;
        } else {
            l.first = p->next;
            p->next = NULL;
            l.first->prev = NULL;
        }
    }
}

void deleteLast(DoubleList &l, address &p) {
    p = NULL;
    if (l.last != NULL) {
        p = l.last;
        if (l.first == l.last) {
            l.first = NULL;
            l.last = NULL;
        } else {
            l.last = p->prev;
            p->prev = NULL;
            l.last->next = NULL;
        }
    }
}

// melepas elemen yang berisi nilai "cari"
void deleteAfter(DoubleList &l, address &p, int cari) {
    p = searching(l, cari);
    if (p == NULL) return;                 // tidak ditemukan
    if (p == l.first) {
        deleteFirst(l, p);
    } else if (p == l.last) {
        deleteLast(l, p);
    } else {
        p->prev->next = p->next;
        p->next->prev = p->prev;
        p->next = NULL;
        p->prev = NULL;
    }
}

address searching(DoubleList l, int x) {
    address p = l.first;
    while (p != NULL && p->info != x) {
        p = p->next;
    }
    return p;
}

void view(DoubleList l) {
    cout << "Isi list : ";
    if (l.first == NULL) {
        cout << "[ ]";
    } else {
        for (address p = l.first; p != NULL; p = p->next) {
            cout << "[" << p->info << "]";
        }
    }
    cout << endl;
}
```

### c. Program utama (`main.cpp`)

Parameter `address &p` pada prosedur *delete* berisi alamat elemen yang dilepas, atau `NULL` bila tidak ada.
Karena itu `main` selalu memeriksa `p != NULL` sebelum memakainya, lalu membebaskan memorinya dengan `delete p`.

```cpp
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
```

## 6.4 Latihan Soal

Buatlah program untuk mendata **Nama dan NIM** mahasiswa menggunakan **Double Linked List** dan **tipe data bentukan**.

Menu program:

```text
==DATA MAHASISWA==

1.Insert First
2.Insert Last
3.Insert After
4.Delete First
5.Delete Last
6.Delete After
7.View Data
8.Keluar
Masukkan pilihan :
```

## 6.5 Tugas Rumah

Buatlah program untuk mendata **tinggi badan**. Tampilan dikreasikan sendiri; menu mengikuti daftar berikut:

```text
==Program Pendataan Tinggi Badan==

1.Insert First
2.Insert Last
3.Insert After
4.Delete First
5.Delete Last
6.Delete After
7.Update Data
8.Data Tertinggi
9.Tinggi Rata-rata
10.Keluar
Masukkan pilihan :
```

## 6.6 Tugas Pendahuluan

**Riwayat Browser: Back, Forward, dan Batas Riwayat**

Buat simulasi riwayat halaman browser memakai **double linked list**:

- `buka(url)` — membuka halaman baru. Jika sebelumnya pengguna sudah menekan *back*, seluruh riwayat *forward* **dihapus**.
- `back()` dan `forward()` — berpindah halaman bila memungkinkan.
- Riwayat dibatasi **10 halaman**: halaman paling lama otomatis dihapus.
- `tampilkan()` — menampilkan riwayat dan menandai halaman yang sedang aktif.
