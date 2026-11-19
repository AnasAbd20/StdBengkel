#include "bengkel.h"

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
    if (k == nullptr && m == nullptr) {
        cout << "Kendaraan dan mekanik dengan spesialisasi tersebut tidak ditemukan." << endl;
    }else if (k == nullptr) {
        cout << "Kendaraan dengan plat nomor tersebut tidak ditemukan." << endl;
    }else if (m == nullptr) {
        cout << "Mekanik dengan spesialisasi tersebut tidak ditemukan." << endl;
    } else {
        p = allocateServis(dataServis, m, k);
        insertLastServis(LS, p);
        cout << "Servis berhasil ditambahkan." << endl;
    }
}

void dummy(ListMekanik &LM, ListKendaraan &LK){
    Mekanik m1 = {"M001", "Budi", "MESIN"};
    Mekanik m2 = {"M002", "Andi", "BODY"};
    Mekanik m3 = {"M003", "Siti", "KELISTRIKAN"};
    Kendaraan k1 = {"B1234XYZ", "Toyota", 2020, "John"};
    Kendaraan k2 = {"B5678ABC", "Honda", 2019, "Doe"};
    Kendaraan k3 = {"B9876DEF", "Suzuki", 2021, "Jane"};
    adrMekanik p1 = allocateMekanik(m1);
    adrMekanik p2 = allocateMekanik(m2);
    adrMekanik p3 = allocateMekanik(m3);
    adrKendaraan q1 = allocateKendaraan(k1);
    adrKendaraan q2 = allocateKendaraan(k2);
    adrKendaraan q3 = allocateKendaraan(k3);
    insertFirstMekanik(LM, p1);
    insertFirstMekanik(LM, p2);
    insertFirstMekanik(LM, p3);
    insertLastKendaraan(LK, q1);
    insertLastKendaraan(LK, q2);
    insertLastKendaraan(LK, q3);
}