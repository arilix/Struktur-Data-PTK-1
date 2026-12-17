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
