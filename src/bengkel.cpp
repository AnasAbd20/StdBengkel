#include "bengkel.h"

void printMenu(int bentuk){
    // Bentuk 1 : MLL
    // Bentuk 2 : BST
    switch (bentuk){
        case 1:
        // MLL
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
        case 2:
        // BST
        cout << BLUE;
        cout << "Menu:" << endl;
        cout << "1. " << endl;
        cout << RESET;
    }
}
void pilihMenu(int bentuk){
    bool exit = false;
    int option;
    switch (bentuk){
        case 1:
        while (!exit){
            printMenu(1);
            cout << "PILIH MENU: ";
            cin >> option;
            switch (option){
                case 0: exit = true;
                case 1: cout << "ORDER SERVIS" << endl;
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                default: cout << "TIDAK ADA MENU YANG DIPILIH. SILAHKAN ULANGI!" << endl; 
            }
        }
        case 2:
        while (!exit){
            printMenu(2);cout << "PILIH MENU: ";
            cin >> option;
            switch (option){
                case 0: exit = true;
                case 1: cout << "ORDER SERVIS" << endl;
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                default: cout << "TIDAK ADA MENU YANG DIPILIH. SILAHKAN ULANGI!" << endl; 
            }
        }
    }
    cout << "" << endl;
}

void printSubMenu(int menu){
    switch (menu){
        case 6:
        cout << "MENU: EDIT DATA" << endl;
        cout << "EDIT KENDARAAN" << endl;
        cout << "EDIT MEKANIK" << endl;
        cout << "EDIT SERVIS" << endl;
        case 7:
        cout << endl;
        case 8:
        cout << endl;
    }
}

void createListBengkel(ListMekanik &LM, ListKendaraan &LK, ListServis &LS){
    createListMekanik(LM);
    createListKendaraan(LK);
    createListServis(LS);
}

Servis inputServis(){
    Servis dataServis;
    cout << "Masukkan jenis servis (MESIN/BODY/KELISTRIKAN): ";
    cin >> dataServis.jenis;
    dataServis.jenis = convertStrToUpper(dataServis.jenis); // convert to uppercase for consistency
    cout << "Masukkan biaya jasa: ";
    cin >> dataServis.biayaJasa;
    cout << "Masukkan biaya suku cadang: ";
    cin >> dataServis.biayaSukuCadang;
    cout << "Masukkan tanggal servis (YYYY-MM-DD): ";
    cin >> dataServis.tanggalServis;
    dataServis.status = "PROSES"; // default status saat input
    return dataServis;
}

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