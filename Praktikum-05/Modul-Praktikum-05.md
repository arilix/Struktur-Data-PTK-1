<p align="right"><b>Laboratorium Teknik Komputer</b></p>

# Praktikum 5 — Konsep List Linear

## 5.1 Tujuan Praktikum

- Mahasiswa mampu memahami konsep List Linear.
- Mahasiswa mampu memahami skema *traversal* dan skema *sequential search* untuk List Linear.
- Mahasiswa mampu mengimplementasikan list linear.
- Mahasiswa mampu memecahkan masalah yang diberikan menggunakan list linear.

## 5.2 Teori Singkat

### a. List linear dan linked list

**List linear** adalah struktur data yang terdiri dari sekumpulan elemen bertipe sama dengan keterurutan tertentu.
Setiap elemen memiliki dua bagian: **info** (informasi elemen) dan **next** (alamat elemen suksesornya).
Representasi list linear dalam pemrograman memakai konsep *single linked list*.

**Linked list** terdiri dari simpul (*node*) yang terhubung melalui referensi. Setiap simpul menyimpan:

- **data (info)** — dapat berupa data tunggal (satu variabel) atau data majemuk (misalnya `Mahasiswa` dengan nama
  bertipe string dan umur bertipe integer);
- **referensi (link/alamat)** — penghubung ke simpul berikutnya.

```text
 first
   │
   ▼
┌──────┬──────┐   ┌──────┬──────┐   ┌──────┬──────┐
│ info │ next ├──►│ info │ next ├──►│ info │ next ├──► NULL
└──────┴──────┘   └──────┴──────┘   └──────┴──────┘
```

Setiap simpul (kecuali yang terakhir) menunjuk ke simpul berikutnya. Bagian *next* simpul terakhir bernilai `NULL`.

### b. Skema traversal

*Traversal* adalah proses mengunjungi setiap elemen list secara berurutan dari elemen pertama hingga terakhir,
dengan perlakuan yang sama pada tiap elemen.

```text
Procedure TraversalList(input L : List)
Kamus
    P : Address
    Procedure Process(input P : Address)
Algoritma
    P ← First(L)
    while P ≠ Null do
        Process(P)
        P ← Next(P)
    { endWhile }
```

### c. Skema sequential search

Pencarian pada list umumnya memakai pencarian sekuensial: menelusuri dari elemen pertama sampai nilai ditemukan
atau list habis. Hasilnya adalah **alamat** elemen yang sesuai (atau `Null` bila tidak ada).

```text
Procedure searching(input L : List, input x : InfoType, output P : Address)
Kamus
Algoritma
    P ← first(L)
    while (P ≠ Null) and (info(P) ≠ x) do
        P ← Next(P)
    { endWhile }

    if (P ≠ Null) then
        output("Yang dicari berhasil ditemukan")
    else
        output("Yang dicari tidak ditemukan")
    { endIf }
```

> Pemeriksaan `P ≠ Null` pada kondisi `while` harus ditulis **lebih dulu** agar `info(P)` tidak diakses saat `P` adalah `Null`.

### d. Ilustrasi operasi insert dan delete

Notasi `[10|*]` adalah satu simpul: `10` adalah `info`, `*` adalah penunjuk `next`.

**insertFirst(list, p)  —  menyisipkan node p di awal list**

```text
Sebelum:   first --> [10|*]--> [20|*]--> NULL
           p     --> [ 5|*]

Langkah:   1. p->next = list.first        (p menunjuk node pertama lama)
           2. list.first = p              (first berpindah ke p)

Sesudah:   first --> [ 5|*]--> [10|*]--> [20|*]--> NULL
```

**insertLast(list, p)  —  menyisipkan node p di akhir list**

```text
Sebelum:   first --> [10|*]--> [20|*]--> NULL
           p     --> [30|*]

Langkah:   1. q = list.first
           2. selama q->next != NULL:  q = q->next     (cari node terakhir)
           3. q->next = p                              (sambungkan p)

Sesudah:   first --> [10|*]--> [20|*]--> [30|*]--> NULL
```

**insertAfter(list, p, cari)  —  menyisipkan p setelah node bernilai cari (cari = 10)**

```text
Sebelum:   first --> [10|*]--> [30|*]--> NULL
           p     --> [20|*]

Langkah:   1. q = searching(list, cari)    (q menunjuk node 10)
           2. p->next = q->next            (p menunjuk node 30)
           3. q->next = p                  (node 10 menunjuk p)

Sesudah:   first --> [10|*]--> [20|*]--> [30|*]--> NULL

Urutan 2 lalu 3 tidak boleh terbalik. Jika q->next diubah lebih dulu,
alamat node 30 hilang dan sisa list tidak dapat dijangkau lagi.
```

**deleteFirst(list)  —  menghapus node pertama**

```text
Sebelum:   first --> [10|*]--> [20|*]--> [30|*]--> NULL

Langkah:   1. temp = list.first            (simpan alamat node 10)
           2. list.first = temp->next      (first pindah ke node 20)
           3. delete temp                  (bebaskan memori node 10)

Sesudah:   first --> [20|*]--> [30|*]--> NULL
```

**deleteLast(list)  —  menghapus node terakhir**

```text
Sebelum:   first --> [10|*]--> [20|*]--> [30|*]--> NULL

Langkah:   1. prec = list.first
           2. selama prec->next->next != NULL:  prec = prec->next
              (prec berhenti di node 20, sebelum node terakhir)
           3. delete prec->next            (bebaskan node 30)
           4. prec->next = NULL            (node 20 menjadi ujung list)

Sesudah:   first --> [10|*]--> [20|*]--> NULL
```

**deleteAfter(list, cari)  —  menghapus node bernilai cari (cari = 20)**

```text
Sebelum:   first --> [10|*]--> [20|*]--> [30|*]--> NULL

Langkah:   1. prec = node sebelum node 20  (prec menunjuk node 10)
           2. temp = prec->next            (temp menunjuk node 20)
           3. prec->next = temp->next      (node 10 melompati node 20)
           4. delete temp                  (bebaskan node 20)

Sesudah:   first --> [10|*]--> [30|*]--> NULL
```

## 5.3 Pelaksanaan Praktikum

### a. Header (`linkList.h`)

```cpp
#ifndef LINKLIST_H_INCLUDED
#define LINKLIST_H_INCLUDED

typedef struct ElmList *address;

struct ElmList {
    int info;
    address next;
};

struct LinkList {
    address first;
};

void createList(LinkList &list);
address createElm(int isi);

void insertFirst(LinkList &list, address p);
void insertLast(LinkList &list, address p);
void insertAfter(LinkList &list, address p, int cari);

void deleteFirst(LinkList &list);
void deleteLast(LinkList &list);
void deleteAfter(LinkList &list, int cari);

address searching(LinkList list, int x);
void view(LinkList list);

#endif // LINKLIST_H_INCLUDED
```

### b. Source (`linkList.cpp`)

```cpp
#include "linkList.h"
#include <iostream>

using namespace std;

void createList(LinkList &list) {
    list.first = NULL;
}

address createElm(int isi) {
    address p = new ElmList;   // alokasi memori secara dinamis
    p->info = isi;
    p->next = NULL;
    return p;
}

void insertFirst(LinkList &list, address p) {
    p->next = list.first;
    list.first = p;
}

void insertLast(LinkList &list, address p) {
    if (list.first == NULL) {
        list.first = p;
    } else {
        address q = list.first;
        while (q->next != NULL) {
            q = q->next;
        }
        q->next = p;
    }
}

// menyisipkan p setelah elemen yang berisi nilai "cari"
void insertAfter(LinkList &list, address p, int cari) {
    address q = searching(list, cari);
    if (q != NULL) {
        p->next = q->next;
        q->next = p;
    } else {
        cout << "Elemen " << cari << " tidak ditemukan" << endl;
        delete p;
    }
}

void deleteFirst(LinkList &list) {
    if (list.first != NULL) {
        address temp = list.first;
        list.first = temp->next;
        delete temp;
    }
}

void deleteLast(LinkList &list) {
    if (list.first != NULL) {
        if (list.first->next == NULL) {
            delete list.first;
            list.first = NULL;
        } else {
            address prec = list.first;
            while (prec->next->next != NULL) {
                prec = prec->next;
            }
            delete prec->next;
            prec->next = NULL;
        }
    }
}

// menghapus elemen yang berisi nilai "cari"
void deleteAfter(LinkList &list, int cari) {
    if (list.first == NULL) return;
    if (list.first->info == cari) {
        deleteFirst(list);
        return;
    }
    address prec = list.first;
    while (prec->next != NULL && prec->next->info != cari) {
        prec = prec->next;
    }
    if (prec->next != NULL) {
        address temp = prec->next;
        prec->next = temp->next;
        delete temp;
    } else {
        cout << "Elemen " << cari << " tidak ditemukan" << endl;
    }
}

// Skema sequential search: mengembalikan alamat elemen, atau NULL
address searching(LinkList list, int x) {
    address p = list.first;
    while (p != NULL && p->info != x) {
        p = p->next;
    }
    return p;
}

// Skema traversal
void view(LinkList list) {
    cout << "List : ";
    if (list.first == NULL) {
        cout << "kosong";
    } else {
        address p = list.first;
        while (p != NULL) {
            cout << p->info << " ";
            p = p->next;
        }
    }
    cout << endl;
}
```

> **Catatan:**
> - `new` pada `createElm` adalah operator C++ untuk mengalokasikan memori secara dinamis. Setiap elemen yang
>   dilepas dari list dibebaskan dengan `delete`.
> - `deleteAfter(list, cari)` pada modul ini menghapus **elemen yang berisi nilai `cari`** (bukan elemen sesudahnya).
> - `view` memakai skema traversal, sedangkan `searching` memakai skema sequential search.

### c. Program utama (`main.cpp`)

```cpp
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
```

## 5.4 Latihan Soal

Ubah kode di atas agar elemen list menyimpan informasi **Mahasiswa** berupa **Nama, NIM, dan Umur** (gunakan tipe
data bentukan). Tampilan yang diharapkan:

**Menu utama:**

```text
1. Insert First
2. Insert Last
3. Insert After
4. Delete First
5. Delete Last
6. Delete After
7. View Mahasiswa
Pilih menu :
```

## 5.5 Tugas Rumah

Seorang pegawai SSC (*Student Service Center*) bernama Joni merekap data mahasiswa menggunakan kertas, namun ia
merasa teknik tersebut tidak efektif. Bantulah Joni membuat program yang dapat menginputkan **nama, NIM, dan umur**.
Program harus mendukung **CRUD** (*create, read, update, delete*).

**Ketentuan:**

- Wajib dibuat menggunakan **Linked List**.
- Tampilan dibebaskan sesuai kreativitas.
- Insert boleh di depan (`insertFirst`) atau di belakang (`insertLast`).

## 5.6 Tugas Pendahuluan

**Rekap Penjualan: Gabung, Balik, dan Bersihkan Duplikat**

Dua cabang toko mengirim data penjualan berupa list bilangan (total harian) yang sudah **terurut naik** dalam bentuk
*single linked list*. Buat program yang:

1. **Menggabungkan** kedua list menjadi satu list terurut (tanpa membuat ulang elemen: cukup menyambung pointer).
2. **Menghapus duplikat** pada hasil gabungan.
3. **Membalik** urutan list (dari besar ke kecil) **tanpa** memakai array atau list tambahan.
4. Menemukan **elemen tengah** list dalam **satu kali penelusuran** saja.
