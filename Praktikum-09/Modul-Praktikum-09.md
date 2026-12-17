<p align="right"><b>Laboratorium Teknik Komputer</b></p>

# Praktikum 9 — Multi Linked List

## 9.1 Tujuan Praktikum

- Memahami konsep struktur data *Multi Linked List*.
- Memahami konsep operasi-operasi pada *Multi Linked List*.
- Membuat program dengan menggunakan *Multi Linked List*.

## 9.2 Teori Singkat

**Multi linked list** adalah struktur data untuk menyimpan dan menghubungkan elemen-elemen dalam beberapa tingkat.
Seperti linked list biasa, setiap elemen memiliki data dan pointer ke elemen berikutnya, tetapi pada multi linked
list setiap elemen dapat memiliki **pointer tambahan** ke elemen di tingkat lain. Dengan begitu struktur ini dapat
merepresentasikan hubungan antarelemen yang lebih kompleks.

Istilah yang dipakai: **parent** (tingkat atas) dan **child** (tingkat bawah).

### a. Multi Linked List Variasi 1 (1 – N)

Pada hubungan **1 – N**, setiap *child* hanya dimiliki oleh **satu** *parent*, sedangkan satu *parent* dapat
memiliki banyak *child*. Contoh: entitas **Kelas** (parent) dan **Mahasiswa** (child) — satu mahasiswa terdaftar
pada satu kelas, dan satu kelas berisi banyak mahasiswa.

```text
ListParent:  [Kelas A] ─► [Kelas B] ─► [Kelas C] ─► NULL
                │            │
                ▼            ▼
            [Mhs 1]      [Mhs 4]
                │            │
                ▼            ▼
            [Mhs 2]      [Mhs 5]
                │
                ▼
            [Mhs 3]
```

Gambar strukturnya. Setiap *parent* menyimpan satu `ListChild` miliknya sendiri (penunjuk panah ke bawah), dan
setiap *child* hanya berada di satu sub-list:

![Struktur 1 : N](gambar/p9-struktur1N.png)

Operasi yang tersedia:

- `insertChild` dan `insertParent`
- `deleteChild` dan `deleteParent`
- `setParent`
- `searchChild` dan `searchParent`
- `searchParentFromChild` dan `searchChildFromParent`
- `deleteRelation`

### b. Multi Linked List Variasi 1 (M – N)

Pada hubungan **M – N**, satu *child* dapat memiliki **lebih dari satu** *parent*, dan satu *parent* dapat memiliki
banyak *child*. Contoh: **Mata Kuliah** (parent) dan **Mahasiswa** (child) — satu mahasiswa dapat mengambil
beberapa mata kuliah, dan satu mata kuliah diikuti banyak mahasiswa.

Karena satu *child* dapat dimiliki banyak *parent*, *child* disimpan dalam list tersendiri, dan tiap *parent*
memiliki list **relasi** yang hanya berisi pointer ke *child* (bukan salinan data).

```text
ListParent:  [ASD] ─────► [BD] ─────► [JK] ─► NULL
               │            │           │
            relasi       relasi      relasi
               ▼            ▼           ▼
            ┌─►Andi◄──────┐ ┌►Cici◄─────┘
ListChild:  Andi ─► Budi ─► Cici ─► NULL   (satu data Andi dipakai bersama)
```

Gambar strukturnya. *Child* (Cici, Andi, Budi) hanya disimpan **sekali** di `ListChild`. Setiap *parent* memiliki
rantai node relasi; tiap node relasi menunjuk ke *child* yang sama, sehingga Andi dipakai bersama oleh ASD dan BD:

![Struktur M : N](gambar/p9-strukturMN.png)

Operasi yang tersedia:

- `insertChild` dan `insertParent`
- `searchChild` dan `searchParent`
- `addParentToOneChild`
- `searchParentFromChild` dan `searchChildFromParent`
- `deleteParentFromChild`
- `deleteChild` dan `deleteParent`

### c. Animasi operasi

Panah merah adalah penunjuk yang baru diubah pada langkah tersebut, dan kotak abu-abu adalah node yang sudah
dilepas dari list.

**1 : N (kode 1-N/multiList1N.cpp)**

`insertChild`, menambah anak di akhir sub-list milik parent:

![insertChild pada 1 : N](gambar/p9-insertChild.gif)

`setParent`, memindahkan anak ke parent lain (anak dilepas dari parent lama, lalu disisipkan ke parent baru):

![setParent pada 1 : N](gambar/p9-setParent.gif)

`deleteRelation`, melepas anak dari parent tanpa menghapusnya; anak yatim dikumpulkan di list lain:

![deleteRelation pada 1 : N](gambar/p9-deleteRelation.gif)

**M : N (kode M-N/multiListMN.cpp)**

`addParentToOneChild`, mendaftarkan satu *child* ke satu *parent* dengan membuat node relasi baru:

![addParentToOneChild pada M : N](gambar/p9-addParent.gif)

`deleteParentFromChild`, memutus relasi saja; data *child* tidak ikut terhapus:

![deleteParentFromChild pada M : N](gambar/p9-deleteParentFromChild.gif)

## 9.3 Pelaksanaan Praktikum

> Pada versi modul sebelumnya, kode untuk praktikum ini hanya diberikan sebagai tautan eksternal. Kode berikut
> disusun ulang agar modul dapat dipakai secara mandiri.

### a. Variasi 1 — hubungan 1 : N (Kelas → Mahasiswa)

**`multiList1N.h`**

```cpp
#ifndef MULTILIST1N_H_INCLUDED
#define MULTILIST1N_H_INCLUDED

#include <string>
using namespace std;

// ---------- Child (Mahasiswa) ----------
typedef struct ElmChild *addressChild;
struct ElmChild {
    int nim;
    string nama;
    addressChild next;
};
struct ListChild {
    addressChild first;
};

// ---------- Parent (Kelas) ----------
typedef struct ElmParent *addressParent;
struct ElmParent {
    int kode;
    string nama;
    ListChild child;          // sub-list: semua anak milik parent ini
    addressParent next;
};
struct ListParent {
    addressParent first;
};

// pembuatan
void createListParent(ListParent &L);
void createListChild(ListChild &L);
addressParent createElmParent(int kode, string nama);
addressChild createElmChild(int nim, string nama);

// insert
void insertParent(ListParent &L, addressParent p);                 // insert last
void insertChild(addressParent parent, addressChild c);            // insert last di sub-list parent

// search
addressParent searchParent(ListParent L, int kode);
addressChild searchChild(ListChild L, int nim);
addressChild searchChildFromParent(addressParent parent, int nim);
addressParent searchParentFromChild(ListParent L, int nim);

// delete & relasi
void setParent(ListParent &L, int nim, int kodeParentBaru);        // pindahkan anak ke parent lain
void deleteRelation(addressParent parent, int nim, ListChild &lepas); // lepas anak dari parent (anak tidak dihapus)
void deleteChild(addressParent parent, int nim);                   // hapus anak dari memori
void deleteParent(ListParent &L, int kode);                        // hapus parent beserta anak-anaknya

// tampilan
void viewChild(ListChild L);
void view(ListParent L);

#endif // MULTILIST1N_H_INCLUDED
```

**`multiList1N.cpp`**

```cpp
#include "multiList1N.h"
#include <iostream>

using namespace std;

void createListParent(ListParent &L) { L.first = NULL; }
void createListChild(ListChild &L) { L.first = NULL; }

addressParent createElmParent(int kode, string nama) {
    addressParent p = new ElmParent;
    p->kode = kode;
    p->nama = nama;
    p->next = NULL;
    createListChild(p->child);
    return p;
}

addressChild createElmChild(int nim, string nama) {
    addressChild c = new ElmChild;
    c->nim = nim;
    c->nama = nama;
    c->next = NULL;
    return c;
}

void insertParent(ListParent &L, addressParent p) {
    if (L.first == NULL) {
        L.first = p;
    } else {
        addressParent q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
}

void insertChild(addressParent parent, addressChild c) {
    if (parent->child.first == NULL) {
        parent->child.first = c;
    } else {
        addressChild q = parent->child.first;
        while (q->next != NULL) q = q->next;
        q->next = c;
    }
}

addressParent searchParent(ListParent L, int kode) {
    addressParent p = L.first;
    while (p != NULL && p->kode != kode) p = p->next;
    return p;
}

addressChild searchChild(ListChild L, int nim) {
    addressChild c = L.first;
    while (c != NULL && c->nim != nim) c = c->next;
    return c;
}

addressChild searchChildFromParent(addressParent parent, int nim) {
    return (parent == NULL) ? NULL : searchChild(parent->child, nim);
}

addressParent searchParentFromChild(ListParent L, int nim) {
    for (addressParent p = L.first; p != NULL; p = p->next) {
        if (searchChild(p->child, nim) != NULL) return p;
    }
    return NULL;
}

// melepas anak dari sub-list parent; mengembalikan alamatnya (NULL jika tidak ada)
static addressChild detachChild(addressParent parent, int nim) {
    addressChild c = parent->child.first;
    if (c == NULL) return NULL;
    if (c->nim == nim) {
        parent->child.first = c->next;
        c->next = NULL;
        return c;
    }
    while (c->next != NULL && c->next->nim != nim) c = c->next;
    if (c->next == NULL) return NULL;
    addressChild target = c->next;
    c->next = target->next;
    target->next = NULL;
    return target;
}

void deleteRelation(addressParent parent, int nim, ListChild &lepas) {
    addressChild c = detachChild(parent, nim);
    if (c != NULL) {
        c->next = lepas.first;       // anak yatim dikumpulkan di list lain
        lepas.first = c;
    }
}

void deleteChild(addressParent parent, int nim) {
    addressChild c = detachChild(parent, nim);
    if (c != NULL) delete c;
}

void setParent(ListParent &L, int nim, int kodeParentBaru) {
    addressParent lama = searchParentFromChild(L, nim);
    addressParent baru = searchParent(L, kodeParentBaru);
    if (lama == NULL || baru == NULL) {
        cout << "Anak atau parent tidak ditemukan" << endl;
        return;
    }
    addressChild c = detachChild(lama, nim);
    insertChild(baru, c);
}

void deleteParent(ListParent &L, int kode) {
    addressParent p = L.first;
    addressParent prec = NULL;
    while (p != NULL && p->kode != kode) {
        prec = p;
        p = p->next;
    }
    if (p == NULL) return;
    if (prec == NULL) L.first = p->next; else prec->next = p->next;
    while (p->child.first != NULL) {          // hapus semua anaknya
        addressChild c = p->child.first;
        p->child.first = c->next;
        delete c;
    }
    delete p;
}

void viewChild(ListChild L) {
    if (L.first == NULL) {
        cout << "(tidak ada anak)";
    } else {
        for (addressChild c = L.first; c != NULL; c = c->next) {
            cout << "[" << c->nim << ", " << c->nama << "] ";
        }
    }
    cout << endl;
}

void view(ListParent L) {
    for (addressParent p = L.first; p != NULL; p = p->next) {
        cout << p->kode << ", " << p->nama << " -> ";
        viewChild(p->child);
    }
}
```

**`main.cpp`**

```cpp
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
```

Keluaran:

```text
=== Data awal ===
1, IF-01 -> [1001, Andi] [1002, Budi]
2, IF-02 -> [2001, Cici]
3, IF-03 -> (tidak ada anak)

Cici berada di kelas IF-02

=== Setelah setParent & deleteRelation ===
1, IF-01 -> [1001, Andi]
2, IF-02 -> (tidak ada anak)
3, IF-03 -> [1002, Budi]
Tanpa parent : [2001, Cici]

=== Setelah deleteParent(1) ===
2, IF-02 -> (tidak ada anak)
3, IF-03 -> [1002, Budi]
```

### b. Variasi 1 — hubungan M : N (Mata Kuliah ↔ Mahasiswa)

**`multiListMN.h`**

```cpp
#ifndef MULTILISTMN_H_INCLUDED
#define MULTILISTMN_H_INCLUDED

#include <string>
using namespace std;

// ---------- Child (Mahasiswa) : list tersendiri ----------
typedef struct ElmChild *addressChild;
struct ElmChild {
    int nim;
    string nama;
    addressChild next;
};
struct ListChild {
    addressChild first;
};

// ---------- Relasi : penghubung parent -> child ----------
typedef struct ElmRelasi *addressRelasi;
struct ElmRelasi {
    addressChild child;       // menunjuk ke elemen di ListChild (bukan salinan)
    addressRelasi next;
};

// ---------- Parent (Mata Kuliah) ----------
typedef struct ElmParent *addressParent;
struct ElmParent {
    string kode;
    string nama;
    addressRelasi relasi;     // daftar mahasiswa yang mengambil mata kuliah ini
    addressParent next;
};
struct ListParent {
    addressParent first;
};

void createListParent(ListParent &L);
void createListChild(ListChild &L);
addressParent createElmParent(string kode, string nama);
addressChild createElmChild(int nim, string nama);

void insertParent(ListParent &L, addressParent p);
void insertChild(ListChild &L, addressChild c);

addressParent searchParent(ListParent L, string kode);
addressChild searchChild(ListChild L, int nim);

// menghubungkan satu child ke satu parent (relasi baru)
void addParentToOneChild(ListParent &L, addressChild c, string kodeParent);

void searchParentFromChild(ListParent L, int nim);       // menampilkan semua parent milik child
void searchChildFromParent(ListParent L, string kode);   // menampilkan semua child milik parent

void deleteParentFromChild(ListParent &L, int nim, string kodeParent);  // hapus relasi saja
void deleteChild(ListParent &L, ListChild &C, int nim);  // hapus child + semua relasinya
void deleteParent(ListParent &L, string kode);           // hapus parent + semua relasinya

void view(ListParent L);

#endif // MULTILISTMN_H_INCLUDED
```

**`multiListMN.cpp`**

```cpp
#include "multiListMN.h"
#include <iostream>

using namespace std;

void createListParent(ListParent &L) { L.first = NULL; }
void createListChild(ListChild &L) { L.first = NULL; }

addressParent createElmParent(string kode, string nama) {
    addressParent p = new ElmParent;
    p->kode = kode;
    p->nama = nama;
    p->relasi = NULL;
    p->next = NULL;
    return p;
}

addressChild createElmChild(int nim, string nama) {
    addressChild c = new ElmChild;
    c->nim = nim;
    c->nama = nama;
    c->next = NULL;
    return c;
}

void insertParent(ListParent &L, addressParent p) {
    if (L.first == NULL) {
        L.first = p;
    } else {
        addressParent q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
}

void insertChild(ListChild &L, addressChild c) {
    if (L.first == NULL) {
        L.first = c;
    } else {
        addressChild q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = c;
    }
}

addressParent searchParent(ListParent L, string kode) {
    addressParent p = L.first;
    while (p != NULL && p->kode != kode) p = p->next;
    return p;
}

addressChild searchChild(ListChild L, int nim) {
    addressChild c = L.first;
    while (c != NULL && c->nim != nim) c = c->next;
    return c;
}

// mencari relasi parent -> child tertentu
static addressRelasi searchRelasi(addressParent p, addressChild c) {
    addressRelasi r = p->relasi;
    while (r != NULL && r->child != c) r = r->next;
    return r;
}

// melepas relasi (r) dari sub-list milik parent p, lalu membebaskan memorinya
static void removeRelasi(addressParent p, addressChild c) {
    addressRelasi r = p->relasi;
    addressRelasi prec = NULL;
    while (r != NULL && r->child != c) {
        prec = r;
        r = r->next;
    }
    if (r == NULL) return;
    if (prec == NULL) p->relasi = r->next; else prec->next = r->next;
    delete r;
}

void addParentToOneChild(ListParent &L, addressChild c, string kodeParent) {
    addressParent p = searchParent(L, kodeParent);
    if (p == NULL || c == NULL) {
        cout << "Parent atau child tidak ditemukan" << endl;
        return;
    }
    if (searchRelasi(p, c) != NULL) {
        cout << c->nama << " sudah terdaftar di " << p->nama << endl;
        return;
    }
    addressRelasi r = new ElmRelasi;
    r->child = c;
    r->next = p->relasi;          // insert first pada sub-list relasi
    p->relasi = r;
}

void searchParentFromChild(ListParent L, int nim) {
    cout << "Mata kuliah milik NIM " << nim << " : ";
    bool ada = false;
    for (addressParent p = L.first; p != NULL; p = p->next) {
        for (addressRelasi r = p->relasi; r != NULL; r = r->next) {
            if (r->child->nim == nim) {
                cout << p->nama << "; ";
                ada = true;
            }
        }
    }
    if (!ada) cout << "(belum mengambil mata kuliah)";
    cout << endl;
}

void searchChildFromParent(ListParent L, string kode) {
    addressParent p = searchParent(L, kode);
    if (p == NULL) {
        cout << "Parent tidak ditemukan" << endl;
        return;
    }
    cout << "Peserta " << p->nama << " : ";
    if (p->relasi == NULL) cout << "(kosong)";
    for (addressRelasi r = p->relasi; r != NULL; r = r->next) {
        cout << r->child->nama << "; ";
    }
    cout << endl;
}

void deleteParentFromChild(ListParent &L, int nim, string kodeParent) {
    addressParent p = searchParent(L, kodeParent);
    if (p == NULL) return;
    for (addressRelasi r = p->relasi; r != NULL; r = r->next) {
        if (r->child->nim == nim) {
            removeRelasi(p, r->child);
            return;
        }
    }
}

void deleteChild(ListParent &L, ListChild &C, int nim) {
    addressChild c = searchChild(C, nim);
    if (c == NULL) return;
    for (addressParent p = L.first; p != NULL; p = p->next) {
        removeRelasi(p, c);        // putuskan semua relasi lebih dulu
    }
    if (C.first == c) {
        C.first = c->next;
    } else {
        addressChild q = C.first;
        while (q->next != c) q = q->next;
        q->next = c->next;
    }
    delete c;
}

void deleteParent(ListParent &L, string kode) {
    addressParent p = L.first;
    addressParent prec = NULL;
    while (p != NULL && p->kode != kode) {
        prec = p;
        p = p->next;
    }
    if (p == NULL) return;
    if (prec == NULL) L.first = p->next; else prec->next = p->next;
    while (p->relasi != NULL) {    // hapus relasi saja, child tetap ada
        addressRelasi r = p->relasi;
        p->relasi = r->next;
        delete r;
    }
    delete p;
}

void view(ListParent L) {
    for (addressParent p = L.first; p != NULL; p = p->next) {
        cout << p->kode << " - " << p->nama << " : ";
        if (p->relasi == NULL) cout << "(kosong)";
        for (addressRelasi r = p->relasi; r != NULL; r = r->next) {
            cout << "[" << r->child->nim << " " << r->child->nama << "] ";
        }
        cout << endl;
    }
}
```

**`main.cpp`**

```cpp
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
```

Keluaran:

```text
=== Data awal ===
ASD - Algoritma & Struktur Data : [1002 Budi] [1001 Andi]
BD - Basis Data : [1003 Cici] [1001 Andi]
JK - Jaringan Komputer : [1003 Cici]

Mata kuliah milik NIM 1001 : Algoritma & Struktur Data; Basis Data;
Peserta Algoritma & Struktur Data : Budi; Andi;

=== Setelah deleteParentFromChild(1001, BD) & deleteChild(1003) ===
ASD - Algoritma & Struktur Data : [1002 Budi] [1001 Andi]
BD - Basis Data : (kosong)
JK - Jaringan Komputer : (kosong)

=== Setelah deleteParent(JK) ===
ASD - Algoritma & Struktur Data : [1002 Budi] [1001 Andi]
BD - Basis Data : (kosong)
```

## 9.4 Latihan Soal

Buatlah program interaktif (menu) menggunakan kode **Variasi 1 (1 : N)** di atas dengan fitur: tambah kelas,
tambah mahasiswa ke kelas, tampilkan seluruh data, cari kelas dari NIM mahasiswa, pindahkan mahasiswa ke kelas lain
(`setParent`), dan hapus kelas. Tampilan keluaran mengikuti format pada bagian 9.3.a.

Setelah itu, lakukan hal serupa dengan kode **Variasi M : N**: daftarkan mahasiswa ke beberapa mata kuliah dan
tampilkan mata kuliah milik seorang mahasiswa.

## 9.5 Tugas Rumah

### 1. Multi list

Rahmat adalah seorang pegawai Dukcapil. Ia diberikan data 50 orang yang memiliki usia acak. Setiap data memiliki
`id`, `nama`, dan `usia`. Bantulah Rahmat mengelompokkan data tersebut dengan aturan:

1. **10 orang dengan usia tertua** menjadi orang tua (*parent*); sisanya adalah anak (*child*).
2. Setiap *parent* dapat memiliki anak dengan ketentuan **angka terakhir usia anak sama dengan angka terakhir
   usia orang tuanya**.

**Syarat:** wajib menggunakan **Multi List Variasi 1** (1 : N).

Kode untuk membuat data:

```cpp
#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

struct People {
    int id;
    string nama;
    int usia;
};

int main() {
    People childArr[50];

    for (int i = 0; i < 50; i++) {
        childArr[i].id = i + 1;
        childArr[i].nama = "People " + to_string(i + 1);
        childArr[i].usia = rand() % 59 + 2;   // angka acak 2 sampai 60
    }

    // Mengakses dan mencetak data
    for (int i = 0; i < 50; i++) {
        cout << childArr[i].id << ", ";
        cout << childArr[i].nama << ", ";
        cout << childArr[i].usia;
        cout << endl;
    }
    return 0;
}
```

Tampilkan setiap *parent* diikuti anak-anaknya.

### 2. Multi list

Dari hasil pengelompokan pada soal 1, tampilkan:

1. **anak yang tidak memiliki orang tua**, dan
2. **orang tua yang tidak memiliki anak**.

> **Petunjuk:** anak yang tidak mendapat *parent* disimpan pada sebuah `ListChild` tersendiri (lihat
> `deleteRelation` pada Variasi 1 : N).

## 9.6 Tugas Pendahuluan

**Sistem KRS dengan Batas SKS dan Bentrok Jadwal**

Rancang sistem pengisian KRS memakai **Multi Linked List M–N** (mahasiswa ↔ mata kuliah):

- Setiap mata kuliah memiliki kode, nama, SKS, hari, dan jam; memiliki **kuota** peserta.
- Mahasiswa maksimal mengambil **24 SKS**, tidak boleh mengambil dua mata kuliah dengan jadwal **bentrok**,
  dan tidak boleh mengambil mata kuliah yang kuotanya sudah penuh.
- Fitur: daftar/cabut mata kuliah, tampilkan jadwal seorang mahasiswa, tampilkan peserta suatu mata kuliah,
  serta hapus mata kuliah (otomatis memutus relasi semua mahasiswa).
