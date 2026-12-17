<p align="right"><b>Laboratorium Teknik Komputer</b></p>

# Praktikum 7 — Variasi List Linear: Circular Linked List

> **Praktikum ini ditambahkan** untuk melengkapi urutan materi (sebelumnya penomoran modul melompat dari
> Praktikum 6 ke 8). Circular Linked List adalah variasi list linear yang melengkapi *single* (Praktikum 5) dan
> *double* (Praktikum 6) *linked list*.

## 7.1 Tujuan Praktikum

- Memahami konsep struktur data *Circular Linked List*.
- Memahami perbedaan *circular linked list* dengan *single* dan *double linked list*.
- Mengimplementasikan operasi dasar *circular linked list* dan menerapkannya untuk menyelesaikan masalah.

## 7.2 Teori Singkat

**Circular linked list** adalah linked list yang elemen terakhirnya **tidak menunjuk `NULL`**, melainkan menunjuk
kembali ke **elemen pertama**. Dengan demikian list membentuk lingkaran: dari elemen mana pun, seluruh elemen dapat
dikunjungi dengan terus mengikuti `next`.

```text
         ┌────────────────────────────────────────┐
         ▼                                        │
       first                                      │
         │                                        │
         ▼                                        │
      ┌──────┬──────┐   ┌──────┬──────┐   ┌──────┬──────┐
      │ info │ next ├──►│ info │ next ├──►│ info │ next ├─┘
      └──────┴──────┘   └──────┴──────┘   └──────┴──────┘
```

Karakteristik:

- List **kosong** bila `first = NULL`.
- List dengan **satu elemen**: `next` elemen itu menunjuk dirinya sendiri (`first->next == first`).
- **Penanda akhir list** bukan lagi `NULL`, melainkan kembalinya penunjuk ke `first`. Akibatnya perulangan
  traversal harus memakai `do ... while (p != first)`; memakai `while (p != NULL)` akan berulang tanpa henti.

**Aplikasi:** penjadwalan *round-robin*, antrian giliran pemain/permainan, playlist yang berputar, dan buffer melingkar.

### Skema traversal

```text
Procedure TraversalCircular(input L : List)
Kamus
    P : Address
Algoritma
    if first(L) ≠ Null then
        P ← first(L)
        do
            Process(P)
            P ← Next(P)
        while P ≠ first(L)
    { endif }
```

### Primitif

```text
Insert First : jika list kosong → first ← P; next(P) ← P
               jika tidak       → next(P) ← first; next(last) ← P; first ← P
Insert Last  : jika list kosong → seperti Insert First
               jika tidak       → next(last) ← P; next(P) ← first
Insert After : next(P) ← next(prec); next(prec) ← P
Delete First : jika satu elemen → first ← Null
               jika tidak       → first ← next(first); next(last) ← first
Delete Last  : cari elemen sebelum last (prec); next(prec) ← first
Delete After : cari elemen prec yang next-nya berisi nilai dicari; next(prec) ← next(P)
```

`last` adalah elemen yang `next`-nya sama dengan `first`; dicari dengan menelusuri list.

### Animasi operasi insert dan delete

Panah merah adalah penunjuk `next` yang baru diubah pada langkah tersebut. Kotak abu-abu adalah node yang sudah dilepas dari list; alamatnya dikembalikan lewat `p`.

**`insertFirst`** — menyisipkan node p (5) di awal list

![Langkah insertFirst](gambar/p7-insertFirst.gif)

**`insertLast`** — menyisipkan node p (40) di akhir list

![Langkah insertLast](gambar/p7-insertLast.gif)

**`insertAfter`** — menyisipkan node p (20) setelah nilai 10

![Langkah insertAfter](gambar/p7-insertAfter.gif)

**`deleteFirst`** — melepas node pertama

![Langkah deleteFirst](gambar/p7-deleteFirst.gif)

**`deleteLast`** — melepas node terakhir

![Langkah deleteLast](gambar/p7-deleteLast.gif)

**`deleteAfter`** — melepas node bernilai 20

![Langkah deleteAfter](gambar/p7-deleteAfter.gif)

### Perbedaan single, double, dan circular linked list

Ketiganya memakai konsep node yang sama. Perbedaannya ada pada **penunjuk yang disimpan** dan pada **penanda akhir list**.

| | Single (Praktikum 5) | Double (Praktikum 6) | Circular (Praktikum 7) |
|---|---|---|---|
| Penunjuk di node | `next` | `next`, `prev` | `next` |
| Penunjuk di list | `first` | `first`, `last` | `first` |
| Akhir list | `next == NULL` | `next == NULL` | `next == first` |
| List kosong | `first == NULL` | `first` dan `last` `NULL` | `first == NULL` |
| Satu node | `first->next == NULL` | `first == last` | `first->next == first` |
| Akses node terakhir | ditelusuri | langsung (`last`) | ditelusuri (`lastElm`) |
| Bisa mundur | tidak | ya | tidak |
| Perulangan | `while (p != NULL)` | `while (p != NULL)` | `do { ... } while (p != first)` |

**Perbedaan pada kode.** Yang sama pada ketiganya adalah `createElm` dan `searching`/`view` (selain syarat berhenti).
Yang berubah ada di bawah ini.

*Perulangan.* Pada *circular*, `while (p != NULL)` tidak pernah berhenti karena tidak ada `NULL` di ujung list:

```cpp
// single / double                 // circular
while (p != NULL) {                do {
    ...                                ...
    p = p->next;                       p = p->next;
}                                  } while (p != l.first);
```

*`insertFirst`.*

```cpp
// single                    // double                        // circular
p->next = l.first;           p->next = l.first;               address last = lastElm(l);   // telusuri
l.first = p;                 l.first->prev = p;               p->next = l.first;
                             l.first = p;                     last->next = p;
                                                              l.first = p;
```

*`insertLast`.*

```cpp
// single: telusuri sampai q->next == NULL, lalu q->next = p;
// double: p->prev = l.last;  l.last->next = p;  l.last = p;        (tanpa telusuri)
// circular: last = lastElm(l);  last->next = p;  p->next = l.first; (p menutup lingkaran)
```

*`insertAfter`.* Pada *single* dan *circular* cukup dua baris (`p->next = q->next; q->next = p;`). Pada *double*
ditambah `p->prev = q;` dan `q->next->prev = p;`.

*`deleteFirst`.*

```cpp
// single:   l.first = p->next;
// double:   l.first = p->next;  l.first->prev = NULL;
// circular: l.first = p->next;  last->next = l.first;    (node terakhir ikut diarahkan ke first yang baru)
```

*`deleteLast`.* Pada *single* dan *circular* dicari dulu `prec` (node sebelum terakhir): `prec->next = NULL` pada
*single*, tetapi `prec->next = l.first` pada *circular*. Pada *double*: `l.last = p->prev; l.last->next = NULL;`.

*`deleteAfter`.* Pada *single* dan *circular* dicari `prec`, lalu `prec->next = p->next`. Pada *double* tidak perlu
`prec`: `p->prev->next = p->next; p->next->prev = p->prev;`.

**Ringkasnya:** setiap `NULL` penanda akhir pada *single* diganti `first` pada *circular*, sehingga operasi yang
mengubah `first` atau node terakhir harus ikut memperbarui penunjuk lingkarannya. *Double* menambah `prev` dan
`last` agar akses ke node terakhir dan penghapusan tidak perlu penelusuran, dengan konsekuensi penunjuk yang
dijaga lebih banyak.

## 7.3 Pelaksanaan Praktikum

### a. Header (`circularList.h`)

```cpp
#ifndef CIRCULARLIST_H_INCLUDED
#define CIRCULARLIST_H_INCLUDED

typedef struct ElmCircular *address;

struct ElmCircular {
    int info;
    address next;
};

struct CircularList {
    address first;
};

void createList(CircularList &l);
address createElm(int isi);

void insertFirst(CircularList &l, address p);
void insertLast(CircularList &l, address p);
void insertAfter(CircularList &l, address p, int cari);

void deleteFirst(CircularList &l, address &p);
void deleteLast(CircularList &l, address &p);
void deleteAfter(CircularList &l, address &p, int cari);

address searching(CircularList l, int x);
void view(CircularList l);

#endif // CIRCULARLIST_H_INCLUDED
```

### b. Source (`circularList.cpp`)

```cpp
#include "circularList.h"
#include <iostream>

using namespace std;

void createList(CircularList &l) {
    l.first = NULL;
}

address createElm(int isi) {
    address p = new ElmCircular;
    p->info = isi;
    p->next = NULL;
    return p;
}

// mencari elemen terakhir (elemen yang next-nya adalah first)
static address lastElm(CircularList l) {
    address q = l.first;
    while (q->next != l.first) {
        q = q->next;
    }
    return q;
}

void insertFirst(CircularList &l, address p) {
    if (l.first == NULL) {
        l.first = p;
        p->next = p;                 // menunjuk dirinya sendiri
    } else {
        address last = lastElm(l);
        p->next = l.first;
        last->next = p;
        l.first = p;
    }
}

void insertLast(CircularList &l, address p) {
    if (l.first == NULL) {
        l.first = p;
        p->next = p;
    } else {
        address last = lastElm(l);
        last->next = p;
        p->next = l.first;
    }
}

void insertAfter(CircularList &l, address p, int cari) {
    address q = searching(l, cari);
    if (q == NULL) {
        cout << "Elemen " << cari << " tidak ditemukan" << endl;
        delete p;
    } else {
        p->next = q->next;
        q->next = p;
    }
}

void deleteFirst(CircularList &l, address &p) {
    p = NULL;
    if (l.first != NULL) {
        p = l.first;
        if (p->next == p) {          // hanya satu elemen
            l.first = NULL;
        } else {
            address last = lastElm(l);
            l.first = p->next;
            last->next = l.first;
        }
        p->next = NULL;
    }
}

void deleteLast(CircularList &l, address &p) {
    p = NULL;
    if (l.first != NULL) {
        if (l.first->next == l.first) {
            p = l.first;
            l.first = NULL;
        } else {
            address prec = l.first;
            while (prec->next->next != l.first) {
                prec = prec->next;
            }
            p = prec->next;
            prec->next = l.first;
        }
        p->next = NULL;
    }
}

// melepas elemen yang berisi nilai "cari"
void deleteAfter(CircularList &l, address &p, int cari) {
    p = NULL;
    if (l.first == NULL) return;
    if (l.first->info == cari) {
        deleteFirst(l, p);
        return;
    }
    address prec = l.first;
    while (prec->next != l.first && prec->next->info != cari) {
        prec = prec->next;
    }
    if (prec->next != l.first) {
        p = prec->next;
        prec->next = p->next;
        p->next = NULL;
    }
}

address searching(CircularList l, int x) {
    if (l.first == NULL) return NULL;
    address p = l.first;
    do {
        if (p->info == x) return p;
        p = p->next;
    } while (p != l.first);
    return NULL;
}

void view(CircularList l) {
    cout << "Isi list : ";
    if (l.first == NULL) {
        cout << "[ ]";
    } else {
        address p = l.first;
        do {
            cout << "[" << p->info << "]->";
            p = p->next;
        } while (p != l.first);
        cout << "(kembali ke " << l.first->info << ")";
    }
    cout << endl;
}
```

### c. Program uji (`main.cpp`)

```cpp
#include <iostream>
#include "circularList.h"

using namespace std;

int main() {
    CircularList l;
    createList(l);
    address p;

    insertLast(l, createElm(1));
    insertLast(l, createElm(2));
    insertLast(l, createElm(3));
    insertFirst(l, createElm(0));
    insertAfter(l, createElm(25), 2);
    view(l);

    deleteFirst(l, p);  cout << "hapus first : " << p->info << endl;  delete p;
    deleteLast(l, p);   cout << "hapus last  : " << p->info << endl;  delete p;
    deleteAfter(l, p, 25);
    if (p != NULL) { cout << "hapus 25    : " << p->info << endl; delete p; }
    view(l);

    return 0;
}
```

Keluaran:

```text
Isi list : [0]->[1]->[2]->[25]->[3]->(kembali ke 0)
hapus first : 0
hapus last  : 3
hapus 25    : 25
Isi list : [1]->[2]->(kembali ke 1)
```

## 7.4 Latihan Soal

**Permainan Josephus.** *n* peserta duduk melingkar dan diberi nomor 1 sampai *n*. Dimulai dari peserta nomor 1,
setiap peserta ke-*k* yang dihitung akan **keluar** dari lingkaran. Hitungan dilanjutkan dari peserta di sebelahnya
sampai tersisa satu peserta (pemenang).

Buatlah program menggunakan **circular linked list**: bangun list berisi nomor peserta, lalu simulasikan
permainan dan tampilkan urutan peserta yang keluar serta pemenangnya.

## 7.5 Tugas Rumah

Buatlah program **pemutar playlist** menggunakan *circular linked list* dengan data lagu (judul dan artis).
Program menyediakan menu:

1. Tambah lagu (di akhir playlist)
2. Hapus lagu berdasarkan judul
3. Lagu berikutnya (*next*) — setelah lagu terakhir, kembali ke lagu pertama
4. Tampilkan seluruh playlist dan tandai lagu yang sedang diputar
5. Keluar

## 7.6 Tugas Pendahuluan

**Penjadwal CPU Round-Robin**

Simulasikan penjadwal proses **round-robin** memakai *circular linked list*. Setiap proses memiliki ID, sisa waktu
eksekusi, dan waktu kedatangan. Setiap giliran, proses dijalankan selama **kuantum** `q` satuan waktu; jika belum selesai
ia kembali ke belakang antrian, jika selesai ia dihapus dari list.

Proses baru dapat **datang di tengah simulasi** dan harus disisipkan tepat sebelum proses yang sedang berjalan
(agar mendapat giliran paling akhir pada putaran ini).
