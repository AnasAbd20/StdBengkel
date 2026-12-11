#include "bengkel.h"

void printMenu(){
    cout << BLUE;
    cout << "MENU:" << endl;
    cout << "1. ORDER SERVIS" << endl;
    cout << "2. CHECK SERVIS" << endl;
    cout << "3. COMPLETE SERVIS" << endl;
    cout << "4. RIWAYAT SERVIS" << endl;
    cout << "5. DAFTAR KENDARAAN" << endl;
    cout << "6. EDIT DATA" << endl;
    cout << "7. PRINT INFO" << endl;
    cout << "8. PRINT STATISTICS" << endl;
    cout << "0. EXIT" << endl;
    cout << RESET;
}
void pilihMenu(int bentuk){
    bool exit = false;
    int option;
    while (!exit){
        printMenu();
        cout << "PILIH MENU: ";
        cin >> option;
        if (option == 0){
            exit = true;
            cout << << endl;
        }else if (option == 1){
            
        }else if (option == 2){
            
        }else if (option == 3){
            
        }else if (option == 4){
            
        }else if (option == 5){
            
        }else if (option == 6){
            
        }else if (option == 7){
            
        }else if (option == 8){
            
        }
    }
    cout << "" << endl;
}

void printSubMenu(int menu){
    switch (menu){
        case 6:
        cout << "MENU: EDIT DATA" << endl;
        cout << "1. TAMBAH KENDARAAN" << endl;
        cout << "2. TAMBAH MEKANIK" << endl;
        cout << "3. EDIT DATA KENDARAAN" << endl;
        cout << "4. EDIT DATA MEKANIK" << endl;
        cout << "5. EDIT DATA SERVIS" << endl;
        cout << "6. HAPUS DATA SERVIS" << endl;
        cout << "0. KEMBALI" << endl;
        case 7:
        cout << "MENU: PRINT INFO"<< endl;
        cout << "1. INFO SEMUA MEKANIK" << endl;
        cout << "2. INFO SEMUA KENDARAAN" << endl;
        cout << "3. INFO SEMUA WORK ORDER SERVIS" << endl;
        cout << "4. " << endl;
        cout << "0. KEMBALI" << endl;
        case 8:
        cout << "MENU: PRINT SSTATISTICS" << endl;
        cout << "1. " << endl;
        cout << "2. " << endl;
        cout << "0. KEMBALI" << endl;
    }
}

void pilihSubMenu(int menu){
    int subOption = -1;
    while (subOption != 0){
        printSubMenu(menu);
        cout << "PILIH SUBMENU: ";
        cin >> subOption;

        switch (subOption){
        case 6:
            
        default:
            cout << "" << endl;
        }
    }
}

void createListBengkel(ListMekanik &LM, ListKendaraan &LK, ListServis &LS){
    createListMekanik(LM);
    createListKendaraan(LK);
    createListServis(LS);
}

void createBSTBengkel(BSTWorkOrder root){
    createBST(root);
}

Servis inputServis(int idWO){
    Servis dataServis;
    dataServis.idWorkOrder = idWO;
    cout << "ID WORK ORDER (AUTO): " << dataServis.idWorkOrder << endl;
    cout << "MASUKKAN JENIS SERVIS (MESIN/BODY/KELISTRIKAN): ";
    cin >> dataServis.jenis;
    dataServis.jenis = convertStrToUpper(dataServis.jenis); // convert to uppercase for consistency
    cout << "MASUKKAN BIAYA JASA: ";
    cin >> dataServis.biayaJasa;
    cout << "MASUKKAN BIAYA SUKU CADANG: ";
    cin >> dataServis.biayaSukuCadang;
    cout << "MASUKKAN TANGGAL SERVIS (YYYY-MM-DD): ";
    cin >> dataServis.tanggalServis;
    dataServis.status = "PROSES"; // default status saat input
    return dataServis;
}

// menu funcs

void orderServis(ListServis &LS, ListKendaraan LK, ListMekanik LM, string platnomor){
    Servis dataServis = inputServis();
    adrServis p;
    string jenis = dataServis.jenis;
    adrKendaraan k = findKendaraanByPlatNomor(LK, platnomor);
    adrMekanik m = findMekanikBySpesialisasi(LM, dataServis.jenis);
    if (k == nullptr && m == nullptr){
        cout << "KENDARAAN DAN MEKANIK DENGAN SPESIALISASI TERSEBUT TIDAK DITEMUKAN." << endl;
    }else if (k == nullptr){
        cout << "Kendaraan dengan plat nomor tersebut tidak ditemukan." << endl;
    }else if (m == nullptr){
        cout << "Mekanik dengan spesialisasi tersebut tidak ditemukan." << endl;
    } else{
        p = allocateServis(dataServis, m, k);
        insertLastServis(LS, p);
        cout << "Servis berhasil ditambahkan." << endl;
    }
}

void checkServis(ListServis LS){

    if (!isEmptyServis(LS)){
        cout << "BELUM ADA DATA SERVIS." << endl;
        return;
    }
    int idWO;
    cout << "MASUKKAN ID WORK ORDER: ";
    cin >> idWO;
    adrServis p = findServisByIdWO(LS,idWO);
    if (p == nullptr){
        cout << "WORK ORDER #" << idWO << " TIDAK DITEMUKAN" << endl;
    }else{
        int total = hitungTotalBiaya(p);
        cout << "ID Work Order   : " << p->info.idWorkOrder << endl;
        cout << "Tanggal Servis  : " << p->info.tanggalServis << endl;
        cout << "Kendaraan       : " << p->kendaraan->info.platNomor << " (" << p->kendaraan->info.merek << " - " << p->kendaraan->info.pemilik << ")" << endl;
        cout << "Mekanik         : " << p->mekanik->info.nama << " (" << p->mekanik->info.id << " - " << p->mekanik->info.spesialisasi << ")" << endl;
        cout << "Jenis Servis    : " << p->info.jenis << endl;
        cout << "Biaya Jasa      : Rp " << p->info.biayaJasa << endl;
        cout << "Biaya Suku Cad. : Rp " << p->info.biayaSukuCadang << endl;
        cout << "Total Biaya     : Rp " << total << endl;
        cout << "Status          : " << p->info.status << endl;
    }
}

void completeServis(ListServis &LS){
    if (isEmptyServis(LS)){
        cout << "BELUM ADA DATA SERVIS" << endl;
        return;
    }
    adrServis p = LS.first;
    int jumlahProses = 0;
    while (p != nullptr){
        if (p->info.status == "PROSES"){
            cout << "- WO #" << p->info.idWorkOrder << " | Plat: " << p->kendaraan->info.platNomor << " | Jenis: " << p->info.jenis << " | Mekanik: " << p->mekanik->info.nama << endl;
            jumlahProses++;
        }
        p = p->next;
    }
    if (jumlahProses == 0){
        cout << "SEMUA SERVIS SUDAH BERTATUS 'SELESAI'" << endl;
        return;
    }
    
    //
    int idWO;
    cout << "MASUKKAN ID WORK ORDER YANG INGIN DISELESAIKAN: ";
    cin >> idWO;
    adrServis target = findServisByIdWO(LS, idWO);
    if (target == nullptr){
        cout << "WORK ORDER #" << idWO << " TIDAK DITEMUKAN." << endl;
    }else if (target->info.status == "SELESAI"){
        cout << "WORK ORDER #" << idWO << " SUDAH BERSTATUS 'SELESAI'.";
    }else{
        target->info.status = "SELESAI";
        int total = hitungTotalBiaya(target);
        cout << "WORK ORDER #" <<idWO << " BERHASIL DISELESAIKAN!" << endl;
        cout << "TOTAL TAGIHAN (JASA + SUKU CADANG): RP "<< total << endl;
    }
}

// find mekanik bess 
adrMekanik findMekanikTerbaik(ListMekanik LM, ListServis LS, string spesialisasi){
    adrMekanik p = LM.first;
    adrMekanik best = nullptr;
    adrServis s;
    int minBeban = 0;
    while (p != nullptr){
        if (convertStrToUpper(p->info.spesialisasi) == spesialisasi){
            int beban = 0;
            s = LS.first;
            while (s != nullptr){
                if (s->mekanik == p && s->info.status == "PROSES"){
                    beban++;
                }
                s = s->next;
            }
            if (best == nullptr || beban < minBeban){
                best = p;
                minBeban = beban;
            }
        }
        p = p->next;
    }
    return best;
}

// Generate ID
int generateIdWO(ListServis LS){
    int maxID = 1000;
    adrServis p = LS.first;
    while (p != nullptr){
        if (p->info.idWorkOrder > maxID){
            maxID = p->info.idWorkOrder;
        }
        p = p->next;
    }
    return maxID + 1;
}

// Data Dummy
void dummy(ListMekanik &LM, ListKendaraan &LK){
    Mekanik m1 ={"M001", "Budi", "MESIN"};
    Mekanik m2 ={"M002", "Andi", "BODY"};
    Mekanik m3 ={"M003", "Siti", "KELISTRIKAN"};
    Mekanik m4 ={"M004", "Rina", "MESIN"};
    Mekanik m5 ={"M005", "Dewi", "BODY"};
    Kendaraan k1 ={"B1234XYZ", "Toyota", 2020, "John"};
    Kendaraan k2 ={"B5678ABC", "Honda", 2019, "Doe"};
    Kendaraan k3 ={"B9876DEF", "Suzuki", 2021, "Jane"};
    Kendaraan k4 ={"B4321GHI", "Mitsubishi", 2022, "Alice"};
    Kendaraan k5 ={"B8765JKL", "Daihatsu", 2023, "Bob"};
    adrMekanik p1 = allocateMekanik(m1);
    adrMekanik p2 = allocateMekanik(m2);
    adrMekanik p3 = allocateMekanik(m3);
    adrMekanik p4 = allocateMekanik(m4);
    adrMekanik p5 = allocateMekanik(m5);
    adrKendaraan q1 = allocateKendaraan(k1);
    adrKendaraan q2 = allocateKendaraan(k2);
    adrKendaraan q3 = allocateKendaraan(k3);
    adrKendaraan q4 = allocateKendaraan(k4);
    adrKendaraan q5 = allocateKendaraan(k5);
    insertFirstMekanik(LM, p1);
    insertFirstMekanik(LM, p2);
    insertFirstMekanik(LM, p3);
    insertFirstMekanik(LM, p4);
    insertFirstMekanik(LM, p5);
    insertLastKendaraan(LK, q1);
    insertLastKendaraan(LK, q2);
    insertLastKendaraan(LK, q3);
    insertLastKendaraan(LK, q4);
    insertLastKendaraan(LK, q5);
}