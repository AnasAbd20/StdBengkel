#include "mll.h"
// List.
void createListMekanik(ListMekanik &L){
    L.first = nullptr;
}
void createListKendaraan(ListKendaraan &L){
    L.first = nullptr;
}
void createListServis(ListServis &L){
    L.first = nullptr;
    L.last = nullptr;
}
// Allocate
adrMekanik allocateMekanik(Mekanik x){
    adrMekanik p = new elmMekanik;
    p->info = x;
    p->next = nullptr;
    return p;
}
adrKendaraan allocateKendaraan(Kendaraan x){
    adrKendaraan p = new elmKendaraan;
    p->info = x;
    p->next = nullptr;
    return p;
}
adrServis allocateServis(Servis x, adrMekanik m, adrKendaraan k){
    adrServis p = new elmServis;
    p->info = x;
    p->next = nullptr;
    p->prev = nullptr;
    p->mekanik = m;
    p->kendaraan = k;
    return p;
}
// isEmpty
bool isEmptyMekanik(ListMekanik L){
    return (L.first == nullptr);
}
bool isEmptyKendaraan(ListKendaraan L){
    return (L.first == nullptr);
}
bool isEmptyServis(ListServis L){
    return (L.first == nullptr);
}

//isRelated
bool isMekanikKendaraanBerelasi(ListServis LS, string idMekanik, string platNomor){
    adrServis p = LS.first;
    bool found = false;
    while (p != nullptr && !found){
        if (p->mekanik != nullptr && p->kendaraan != nullptr
            && p->mekanik->info.id == idMekanik
            && p->kendaraan->info.platNomor == platNomor){
            found = true;
        } else {
            p = p->next;
        }
    }
    return found;
}

// insert functions
void insertFirstMekanik(ListMekanik &L, adrMekanik p){
    if(isEmptyMekanik(L)){
        L.first = p;
    } else {
        p->next = L.first;
        L.first = p;
    }
}
void insertLastKendaraan(ListKendaraan &L, adrKendaraan p){
    if(isEmptyKendaraan(L)){
        L.first = p;
    } else {
        adrKendaraan q = L.first;
        while(q->next != nullptr){
            q = q->next;
        }
        q->next = p;
    }
}
void insertLastServis(ListServis &L, adrServis p){
    if(isEmptyServis(L)){
        L.first = p;
        L.last = p;
    } else {
        L.last->next = p;
        p->prev = L.last;
        L.last = p;
    }
}

// delete functions
void deleteFirstMekanik(ListMekanik &L, adrMekanik &p){
    if (isEmptyMekanik(L)){
        p = nullptr;
    } else {
        p = L.first;
        L.first = L.first->next;
        p->next = nullptr;
    }
}
void deleteLastMekanik(ListMekanik &L, adrMekanik &p){
    if (isEmptyMekanik(L)){
        p = nullptr;
    } else if (L.first->next == nullptr){
        p = L.first;
        L.first = nullptr;
    } else {
        adrMekanik q = L.first;
        while(q->next->next != nullptr){
            q = q->next;
        }
        p = q->next;
        q->next = nullptr;
    }
}
void deleteAfterMekanik(ListMekanik &L, adrMekanik &p, adrMekanik prec){
    if (prec != nullptr && prec->next != nullptr){
        p = prec->next;
        prec->next = p->next;
        p->next = nullptr;
    } else {
        p = nullptr;
    }
}
void deleteFirstKendaraan(ListKendaraan &L, adrKendaraan &p){
    if (isEmptyKendaraan(L)){
        p = nullptr;
    } else {
        p = L.first;
        L.first = L.first->next;
        p->next = nullptr;
    }
}
void deleteLastKendaraan(ListKendaraan &L, adrKendaraan &p){
    if (isEmptyKendaraan(L)){
        p = nullptr;
    } else if (L.first->next == nullptr){
        p = L.first;
        L.first = nullptr;
    } else {
        adrKendaraan q = L.first;
        while(q->next->next != nullptr){
            q = q->next;
        }
        p = q->next;
        q->next = nullptr;
    }
}
void deleteAfterKendaraan(ListKendaraan &L, adrKendaraan &p, adrKendaraan prec){
    if (prec != nullptr && prec->next != nullptr){
        p = prec->next;
        prec->next = p->next;
        p->next = nullptr;
    } else {
        p = nullptr;
    }
}
void deleteFirstServis(ListServis &L, adrServis &p){
    if(isEmptyServis(L)){
        p = nullptr;
    }else if (L.first == L.last){
        p = L.first;
        L.first = nullptr;
        L.last = nullptr;
    }else{
        p = L.first;
        L.first = L.first->next;
        L.first->prev = nullptr;
        p->next = nullptr;
    }
}

void deleteLastServis(ListServis &L, adrServis &p){
    if(isEmptyServis(L)){
        p = nullptr;
    }else if (L.first == L.last){
        p = L.first;
        L.first = nullptr;
        L.last = nullptr;
    }else{
        p = L.last;
        L.last = L.last->prev;
        L.last->next = nullptr;
        p->prev = nullptr;
    }
}
void deleteAfterServis(ListServis &L, adrServis &p, adrServis prec){
    if(prec != nullptr && prec->next != nullptr){
        p = prec->next;
        if (p->next == nullptr){
            L.last = prec;
            prec->next = nullptr;
        }else{
            prec->next = p->next;
            p->next->prev = prec;
        }
        p->next = nullptr;
        p->prev = nullptr;
    } else {
        p = nullptr;
    }
}
void deleteServisByKendaraan(ListServis &L, string platNomor){
    adrServis cur = L.first;
    while (cur != nullptr){
        adrServis nextNode = cur->next;
        if (cur->kendaraan != nullptr && cur->kendaraan->info.platNomor == platNomor){
            adrServis del = nullptr;
            if (cur == L.first){
                deleteFirstServis(L, del);
            } else if (cur == L.last){
                deleteLastServis(L, del);
            } else {
                deleteAfterServis(L, del, cur->prev);
            }
            if (del != nullptr){
                delete del;
            }
        }
        cur = nextNode;
    }
}

// search find functions
adrKendaraan findKendaraanByPlatNomor(ListKendaraan L, string platNomor){
    adrKendaraan p = L.first;
    bool found = false;
    while(p != nullptr && !found){
        if(p->info.platNomor == platNomor){
            found = true;
        } else {
            p = p->next;
        }
    }
    return p; // return nullptr if not found
}

adrMekanik findMekanikBySpesialisasi(ListMekanik L, string spesialisasi){
    adrMekanik p = L.first;
    bool found = false;
    while(p != nullptr && !found){
        if(p->info.spesialisasi == spesialisasi){
            found = true;
        } else {
            p = p->next;
        }
    }
    return p; // return nullptr if not found
}

adrMekanik findMekanikById(ListMekanik L, string id){
    adrMekanik p = L.first;
    bool found = false;
    while(p != nullptr && !found){
        if(p->info.id == id){
            found = true;
        } else {
            p = p->next;
        }
    }
    return p; // return nullptr if not found
}

adrServis findServisByIdWO(ListServis L, int key){
    adrServis p = L.first;
    bool found = false;
    while (p != nullptr && !found){
        if (p->info.idWorkOrder == key){
            found = true;
        }else{
            p = p->next;
        }
    }
    return p;
}
adrServis lastServisByKendaraan(ListServis LS, string platNomor){
    adrServis p = LS.last;
    bool found = false;
    while (p != nullptr && !found){
        if (p->kendaraan != nullptr && p->kendaraan->info.platNomor == platNomor){
            found = true;
        } else {
            p = p->prev;
        }
    }
    return p;
}

adrServis lastServisSelesaiByKendaraan(ListServis LS, string platNomor){
    adrServis p = LS.last;
    bool found = false;
    while (p != nullptr && !found){
        if (p->kendaraan != nullptr && p->kendaraan->info.platNomor == platNomor
            && p->info.status == "SELESAI"){
            found = true;
        }else{
            p = p->prev;
        }
    }
    return p;
}

// counting functions

int countMekanik(ListMekanik L){
    int count = 0;
    adrMekanik p = L.first;
    while(p != nullptr){
        count++;
        p = p->next;
    }
    return count;
}
int countKendaraan(ListKendaraan L){
    int count = 0;
    adrKendaraan p = L.first;
    while(p != nullptr){
        count++;
        p = p->next;
    }
    return count;
}
int countServis(ListServis L){
    int count = 0;
    adrServis p = L.first;
    while(p != nullptr){
        count++;
        p = p->next;
    }
    return count;
}

int hitungBanyakServisByMekanik(ListServis LS, string idMekanik){
    int count = 0;
    adrServis p = LS.first;
    while(p != nullptr){
        if(p->mekanik->info.id == idMekanik){
            count++;
        }
        p = p->next;
    }
    return count;
}

int hitungBanyakServisByKendaraan(ListServis LS, string platNomor){
    int count = 0;
    adrServis p = LS.first;
    while (p != nullptr){
        if(p->kendaraan->info.platNomor == platNomor){
            count++;
        }
        p = p->next;
    }
    return count;
}

int hitungBanyakServisByJenis(ListServis LS, string jenisServis){
    int count = 0;
    adrServis p = LS.first;
    while (p != nullptr){
        if(p->info.jenis == jenisServis){
            count++;
        }
        p = p->next;
    }
    return count;
}
int countServisByStatus(ListServis LS, string status){
    int count = 0;
    adrServis p = LS.first;
    while (p != nullptr){
        if (p->info.status == status){
            count++;
        }
        p = p->next;
    }
    return count;
}

int countServisByBulan(ListServis LS, int bulan){
    int count = 0;
    adrServis p = LS.first;
    while (p != nullptr){
        if (getBulan(p->info.tanggalServis) == bulan){
            count++;
        }
        p = p->next;
    }
    return count;
}

// util hitung total
long long hitungTotalBiaya(adrServis p){
    return (long long) p->info.biayaJasa + p->info.biayaSukuCadang;
}

// util buat tanggal servis
string stringBulanServis(adrServis p){
    int bulan = getBulan(p->info.tanggalServis);
    return convertBulan(bulan);
}

int intBulanServis(adrServis p){
    return getBulan(p->info.tanggalServis);
}
