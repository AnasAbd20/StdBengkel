#include "mll.h"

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
    p->mekanik = m;
    p->kendaraan = k;
    return p;
}
bool isEmptyMekanik(ListMekanik L){
    return (L.first == nullptr);
}
bool isEmptyKendaraan(ListKendaraan L){
    return (L.first == nullptr);
}
bool isEmptyServis(ListServis L){
    return (L.first == nullptr);
}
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
        L.last = p;
    }
}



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

int hitungBanyakServisMekanik(ListServis LS, string idMekanik){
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

string convertStrToUpper(string str){
    for(int i = 0; i < str.length(); i++){
        str[i] = toupper(str[i]);
    }
    return str;
}