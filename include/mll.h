#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED
#include <iostream>
using namespace std;

struct Mekanik{
    string id;
    string nama;
    string spesialisasi; // misal: "mesin", "body", "kelistrikan"
};
struct Kendaraan{
    string platNomor; // misal: "B1234XYZ"
    string merek;
    int tahun;
    string pemilik;
};
struct Servis{
    string jenis;
    int biayaJasa;
    int biayaSukuCadang;
    string status; // misal: "selesai", "proses"
};

typedef struct elmMekanik *adrMekanik;
struct elmMekanik{
    Mekanik info;
    adrMekanik next;
};
typedef struct elmKendaraan *adrKendaraan;
struct elmKendaraan{
    Kendaraan info;
    adrKendaraan next;
};
typedef struct elmServis *adrServis;
struct elmServis{
    Servis info;
    adrServis next;
    adrMekanik mekanik; // relasi ke mekanik yang menangani servis (bisa lebih dari 1 per servis)
    adrKendaraan kendaraan; // relasi ke kendaraan yang diservis (hanya 1 kendaraan per servis)
};

struct ListMekanik{
    adrMekanik first;
};
struct ListKendaraan{
    adrKendaraan first;
};
struct ListServis{
    adrServis first;
};

void createListMekanik(ListMekanik &L);
/*  IS: ...
    FS: ...
*/
void createListKendaraan(ListKendaraan &L);
void createListServis(ListServis &L);
adrMekanik allocateMekanik(Mekanik x);
adrKendaraan allocateKendaraan(Kendaraan x);
adrServis allocateServis(Servis x, adrMekanik m, adrKendaraan k);

bool isEmptyMekanik(ListMekanik L);
bool isEmptyKendaraan(ListKendaraan L);
bool isEmptyServis(ListServis L);

int countMekanik(ListMekanik L);
int countKendaraan(ListKendaraan L);
int countServis(ListServis L);

void insertFirstMekanik(ListMekanik &L, adrMekanik p);

void insertLastKendaraan(ListKendaraan &L, adrKendaraan p);

void insertFirstServis(ListServis &L, adrServis p);


#endif // MLL_H_INCLUDED
