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
