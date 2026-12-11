#include "bengkel.h"
#include <climits>
#include <limits>

bool parseNumber(const string &input, int &number){
    int result = 0;
    bool valid = !input.empty();
    for (size_t i = 0; i < input.length() && valid; i++){
        int digit = input[i] - '0';
        if (digit < 0 || digit > 9 || result > (INT_MAX - digit) / 10){
            valid = false;
        } else {
            result = result * 10 + digit;
        }
    }
    if (valid){
        number = result;
    }
    return valid;
}

bool readNumber(int &number){
    string input;
    if (!(cin >> input)){
        return false;
    }
    if (!parseNumber(input, number)){
        cout << RED << "Input tidak valid! Masukkan angka bulat nonnegatif." << RESET << endl;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return false;
    }
    return true;
}

bool readDate(string &date){
    cin >> date;
    while (cin && !isValidTanggal(date)){
        cout << RED << "Tanggal tidak valid! Gunakan YYYY-MM-DD: " << RESET;
        cin >> date;
    }
    return !cin.fail();
}

bool isValidServiceType(const string &type){
    return type == "MESIN" || type == "BODY" || type == "KELISTRIKAN";
}

void createListBengkel(ListMekanik &LM, ListKendaraan &LK, ListServis &LS, BSTWorkOrder &treeWO){
    createListMekanik(LM);
    createListKendaraan(LK);
    createListServis(LS);
    createBST(treeWO);
}

void clearBengkel(ListMekanik &LM, ListKendaraan &LK, ListServis &LS, BSTWorkOrder &treeWO){
    while (!isEmptyServis(LS)){
        adrServis service;
        deleteFirstServis(LS, service);
        deleteWorkOrder(treeWO, service->info.idWorkOrder);
        delete service;
    }
    while (!isEmptyMekanik(LM)){
        adrMekanik mechanic;
        deleteFirstMekanik(LM, mechanic);
        delete mechanic;
    }
    while (!isEmptyKendaraan(LK)){
        adrKendaraan vehicle;
        deleteFirstKendaraan(LK, vehicle);
        delete vehicle;
    }
}

void printMenu(){
    cout << GREEN;
    cout << "\n========================================" << endl;
    cout << "        SISTEM MANAJEMEN BENGKEL        " << endl;
    cout << "========================================" << endl;
    cout << "1. ORDER SERVIS" << endl;
    cout << "2. CHECK SERVIS (Nomor WO atau Plat Nomor)" << endl;
    cout << "3. COMPLETE SERVIS" << endl;
    cout << "4. RIWAYAT SERVIS KENDARAAN" << endl;
    cout << "5. DAFTAR KENDARAAN & MEKANIK" << endl;
    cout << "6. EDIT & HAPUS DATA" << endl;
    cout << "7. PRINT INFO & REMINDER" << endl;
    cout << "8. PRINT STATISTICS" << endl;
    cout << "9. INSPEKSI BST (Traversal & Tree Info)" << endl;
    cout << "0. EXIT" << endl;
    cout << "========================================" << endl;
    cout << RESET;
}

void printSubMenu(int menu){
    cout << BLUE;
    if (menu == 5){
        cout << "\n--- SUBMENU: DAFTAR MASTER ---" << endl;
        cout << "1. Daftar Semua Kendaraan" << endl;
        cout << "2. Daftar Semua Mekanik" << endl;
        cout << "0. Kembali" << endl;
    } else if (menu == 6){
        cout << "\n--- SUBMENU: EDIT & HAPUS DATA ---" << endl;
        cout << "1. Tambah Kendaraan Baru" << endl;
        cout << "2. Tambah Mekanik Baru" << endl;
        cout << "3. Edit Data Kendaraan" << endl;
        cout << "4. Edit Data Mekanik" << endl;
        cout << "5. Edit Data Servis" << endl;
        cout << "6. Hapus Work Order Servis" << endl;
        cout << "7. Hapus Data Kendaraan (Beserta Servisnya)" << endl;
        cout << "8. Hapus Data Mekanik (Beserta Servisnya)" << endl;
        cout << "0. Kembali" << endl;
    } else if (menu == 7){
        cout << "\n--- SUBMENU: PRINT INFO & REMINDER ---" << endl;
        cout << "1. Info Semua Mekanik & Servisnya" << endl;
        cout << "2. Info Semua Kendaraan" << endl;
        cout << "3. Info Semua Work Order Servis" << endl;
        cout << "4. Reminder Servis Berkala" << endl;
        cout << "0. Kembali" << endl;
    } else if (menu == 8){
        cout << "\n--- SUBMENU: PRINT STATISTICS ---" << endl;
        cout << "1. Ringkasan Statistik Bengkel" << endl;
        cout << "2. Beban Kerja & Pendapatan Mekanik" << endl;
        cout << "3. Statistik Servis per Bulan" << endl;
        cout << "0. Kembali" << endl;
    } else if (menu == 9){
        cout << "\n--- SUBMENU: INSPEKSI BST WORK ORDER ---" << endl;
        cout << "1. Traversal In-Order" << endl;
        cout << "2. Traversal Pre-Order" << endl;
        cout << "3. Traversal Post-Order" << endl;
        cout << "4. Info Struktur BST (Min, Max, Height, Count)" << endl;
        cout << "0. Kembali" << endl;
    }
    cout << RESET;
}

void pilihSubMenu(int menu, ListMekanik &LM, ListKendaraan &LK, ListServis &LS, BSTWorkOrder &treeWO){
    int subOption = -1;
    while (subOption != 0 && cin){
        printSubMenu(menu);
        cout << "PILIH SUBMENU: ";

        if (!readNumber(subOption)){
            subOption = -1;
        } else if (menu == 5){
            if (subOption == 1){
                tampilDaftarKendaraan(LK, LS);
            } else if (subOption == 2){
                tampilDaftarMekanik(LM, LS);
            } else if (subOption != 0){
                cout << RED << "Submenu tidak tersedia. Silakan ulangi!" << RESET << endl;
            }
        } else if (menu == 6){
            if (subOption == 1){
                tambahKendaraanBaru(LK);
            } else if (subOption == 2){
                tambahMekanikBaru(LM);
            } else if (subOption == 3){
                editKendaraan(LK);
            } else if (subOption == 4){
                editMekanik(LM);
            } else if (subOption == 5){
                editServis(LS, LM, treeWO);
            } else if (subOption == 6){
                int idWO;
                cout << "Masukkan ID Work Order yang akan dihapus: ";
                if (readNumber(idWO)){
                    hapusServisByIdWO(LS, treeWO, idWO);
                }
            } else if (subOption == 7){
                string plat;
                cout << "Masukkan Plat Nomor Kendaraan yang akan dihapus: ";
                if (cin >> plat){
                    hapusKendaraanByPlat(LK, LS, treeWO, convertStrToUpper(plat));
                }
            } else if (subOption == 8){
                string idMek;
                cout << "Masukkan ID Mekanik yang akan dihapus: ";
                if (cin >> idMek){
                    hapusMekanikById(LM, LS, treeWO, convertStrToUpper(idMek));
                }
            } else if (subOption != 0){
                cout << RED << "Submenu tidak tersedia. Silakan ulangi!" << RESET << endl;
            }
        } else if (menu == 7){
            if (subOption == 1){
                tampilDaftarMekanik(LM, LS);
            } else if (subOption == 2){
                tampilDaftarKendaraan(LK, LS);
            } else if (subOption == 3){
                tampilSemuaServis(LS);
            } else if (subOption == 4){
                reminderServis(LK, LS);
            } else if (subOption != 0){
                cout << RED << "Submenu tidak tersedia. Silakan ulangi!" << RESET << endl;
            }
        } else if (menu == 8){
            if (subOption == 1){
                printStatistik(LM, LK, LS);
            } else if (subOption == 2){
                tampilDaftarMekanik(LM, LS);
            } else if (subOption == 3){
                printStatistikBulanan(LS);
            } else if (subOption != 0){
                cout << RED << "Submenu tidak tersedia. Silakan ulangi!" << RESET << endl;
            }
        } else if (menu == 9){
            if (subOption == 1){
                cout << "In-Order BST   : ";
                if (treeWO.root == nullptr){
                    cout << "(kosong)";
                } else {
                    inOrderWorkOrder(treeWO.root);
                }
                cout << endl;
            } else if (subOption == 2){
                cout << "Pre-Order BST  : ";
                if (treeWO.root == nullptr){
                    cout << "(kosong)";
                } else {
                    preOrderWorkOrder(treeWO.root);
                }
                cout << endl;
            } else if (subOption == 3){
                cout << "Post-Order BST : ";
                if (treeWO.root == nullptr){
                    cout << "(kosong)";
                } else {
                    postOrderWorkOrder(treeWO.root);
                }
                cout << endl;
            } else if (subOption == 4){
                printInfoBST(treeWO);
            } else if (subOption != 0){
                cout << RED << "Submenu tidak tersedia. Silakan ulangi!" << RESET << endl;
            }
        } else {
            subOption = 0;
        }
    }
}

void pilihMenu(ListMekanik &LM, ListKendaraan &LK, ListServis &LS, BSTWorkOrder &treeWO){
    bool exitMenu = false;
    int option;

    while (!exitMenu && cin){
        printMenu();
        cout << "PILIH MENU: ";

        if (readNumber(option)){
            if (option == 0){
                exitMenu = true;
                cout << GREEN << "Keluar dari program..." << RESET << endl;
            } else if (option == 1){
                string plat;
                cout << "\n--- ORDER SERVIS ---" << endl;
                cout << "Masukkan Plat Nomor Kendaraan: ";
                if (cin >> plat){
                    orderServis(LS, LK, LM, treeWO, plat);
                }
            } else if (option == 2){
                checkServis(treeWO, LS);
            } else if (option == 3){
                completeServis(LS, treeWO);
            } else if (option == 4){
                tampilRiwayatServis(LS, LK);
            } else if (option >= 5 && option <= 9){
                pilihSubMenu(option, LM, LK, LS, treeWO);
            } else {
                cout << RED << "TIDAK ADA MENU YANG DIPILIH. SILAHKAN ULANGI!" << RESET << endl;
            }
        }
    }
}

int generateNextIdWO(ListServis LS){
    int maxId = 1000;
    adrServis p = LS.first;
    while (p != nullptr){
        if (p->info.idWorkOrder > maxId){
            maxId = p->info.idWorkOrder;
        }
        p = p->next;
    }
    if (maxId == INT_MAX){
        return 0;
    }
    return maxId + 1;
}

adrMekanik findMekanikTerbaik(ListMekanik LM, ListServis LS, string spesialisasi){
    adrMekanik p = LM.first;
    adrMekanik best = nullptr;
    int minBeban = 0;

    while (p != nullptr){
        if (convertStrToUpper(p->info.spesialisasi) == spesialisasi){
            int bebanAktif = 0;
            adrServis s = LS.first;
            while (s != nullptr){
                if (s->mekanik == p && s->info.status == "PROSES"){
                    bebanAktif++;
                }
                s = s->next;
            }
            if (best == nullptr || bebanAktif < minBeban){
                best = p;
                minBeban = bebanAktif;
            }
        }
        p = p->next;
    }
    return best;
}

Servis inputServis(int idWO){
    Servis dataServis = {};
    cout << "ID Work Order (Auto): " << idWO << endl;
    cout << "Masukkan jenis servis (MESIN/BODY/KELISTRIKAN): ";
    if (!(cin >> dataServis.jenis)){
        return dataServis;
    }
    dataServis.jenis = convertStrToUpper(dataServis.jenis);
    if (!isValidServiceType(dataServis.jenis)){
        cout << RED << "Jenis servis tidak valid." << RESET << endl;
        return dataServis;
    }

    cout << "Masukkan biaya jasa: ";
    if (!readNumber(dataServis.biayaJasa)){
        return dataServis;
    }
    cout << "Masukkan biaya suku cadang: ";
    if (!readNumber(dataServis.biayaSukuCadang)){
        return dataServis;
    }

    cout << "Masukkan tanggal servis (YYYY-MM-DD): ";
    if (!readDate(dataServis.tanggalServis)){
        return dataServis;
    }

    dataServis.idWorkOrder = idWO;
    dataServis.status = "PROSES";
    return dataServis;
}

void orderServis(ListServis &LS, ListKendaraan &LK, ListMekanik LM, BSTWorkOrder &treeWO, string platnomor){
    platnomor = convertStrToUpper(platnomor);
    adrKendaraan k = findKendaraanByPlatNomor(LK, platnomor);

    if (k == nullptr){
        cout << RED << "Kendaraan dengan plat nomor " << platnomor << " belum terdaftar." << RESET << endl;
        string daftar;
        cout << "Daftarkan kendaraan baru sekarang? (y/n): ";
        if (cin >> daftar && convertStrToUpper(daftar) == "Y"){
            Kendaraan baru;
            baru.platNomor = platnomor;
            cout << "Masukkan merek kendaraan: ";
            if (!getline(cin >> ws, baru.merek)){
                return;
            }
            cout << "Masukkan tahun kendaraan: ";
            if (!readNumber(baru.tahun)){
                return;
            }
            cout << "Masukkan nama pemilik: ";
            if (!getline(cin >> ws, baru.pemilik)){
                return;
            }
            k = allocateKendaraan(baru);
            insertLastKendaraan(LK, k);
            cout << GREEN << "Kendaraan berhasil didaftarkan." << RESET << endl;
        } else {
            return;
        }
    }

    int nextId = generateNextIdWO(LS);
    if (nextId == 0){
        cout << RED << "Nomor Work Order sudah mencapai batas." << RESET << endl;
        return;
    }
    Servis dataServis = inputServis(nextId);
    if (dataServis.idWorkOrder == 0){
        return;
    }
    adrMekanik m = findMekanikTerbaik(LM, LS, dataServis.jenis);

    if (m == nullptr){
        cout << RED << "Mekanik dengan spesialisasi " << dataServis.jenis << " tidak ditemukan." << RESET << endl;
    } else {
        adrServis p = allocateServis(dataServis, m, k);
        if (!insertWorkOrder(treeWO, p->info.idWorkOrder, p)){
            delete p;
            cout << RED << "Nomor Work Order sudah terdaftar. Servis batal ditambahkan." << RESET << endl;
            return;
        }
        insertLastServis(LS, p);

        cout << GREEN << "Servis berhasil ditambahkan ke MLL & BST!" << RESET << endl;
        cout << "Work Order #" << p->info.idWorkOrder
             << " | Kendaraan: " << k->info.platNomor << " (" << k->info.merek << ")"
             << " | Mekanik: " << m->info.nama << " [" << m->info.id << "]"
             << " | Status: " << p->info.status << endl;
    }
}

void printServiceDetails(adrServis p){
    cout << "ID Work Order   : " << p->info.idWorkOrder << endl;
    cout << "Tanggal Servis  : " << p->info.tanggalServis
         << " (" << stringBulanServis(p) << ")" << endl;
    cout << "Kendaraan       : " << p->kendaraan->info.platNomor
         << " (" << p->kendaraan->info.merek << " - " << p->kendaraan->info.pemilik << ")" << endl;
    cout << "Mekanik         : " << p->mekanik->info.nama
         << " (" << p->mekanik->info.id << " - " << p->mekanik->info.spesialisasi << ")" << endl;
    cout << "Jenis Servis    : " << p->info.jenis << endl;
    cout << "Biaya Jasa      : Rp " << p->info.biayaJasa << endl;
    cout << "Biaya Suku Cad. : Rp " << p->info.biayaSukuCadang << endl;
    cout << "Total Biaya     : Rp " << hitungTotalBiaya(p) << endl;
    cout << "Status          : " << p->info.status << endl;
}

void checkServis(BSTWorkOrder treeWO, ListServis LS){
    cout << "\n--- CHECK SERVIS ---" << endl;
    if (isEmptyServis(LS)){
        cout << "Belum ada data work order." << endl;
        return;
    }
    string query;
    cout << "Masukkan ID Work Order atau Plat Nomor: ";
    if (!(cin >> query)){
        return;
    }
    int idWO;
    if (parseNumber(query, idWO)){
        adrWorkOrder node = searchWorkOrder(treeWO, idWO);
        if (node != nullptr && node->service != nullptr){
            printServiceDetails(node->service);
        } else {
            cout << RED << "Work Order #" << idWO << " tidak ditemukan di BST." << RESET << endl;
        }
        return;
    }

    string plat = convertStrToUpper(query);
    bool found = false;
    adrServis p = LS.first;
    while (p != nullptr){
        if (p->kendaraan->info.platNomor == plat && p->info.status == "PROSES"){
            cout << endl;
            printServiceDetails(p);
            found = true;
        }
        p = p->next;
    }
    if (!found){
        cout << "Tidak ada servis berstatus PROSES untuk plat " << plat << "." << endl;
    }
}

void completeServis(ListServis &LS, BSTWorkOrder treeWO){
    cout << "\n--- COMPLETE SERVIS ---" << endl;
    if (isEmptyServis(LS)){
        cout << "Belum ada data servis." << endl;
        return;
    }

    adrServis p = LS.first;
    int jumlahProses = 0;
    while (p != nullptr){
        if (p->info.status == "PROSES"){
            cout << "- WO #" << p->info.idWorkOrder
                 << " | Plat: " << p->kendaraan->info.platNomor
                 << " | Jenis: " << p->info.jenis
                 << " | Mekanik: " << p->mekanik->info.nama << endl;
            jumlahProses++;
        }
        p = p->next;
    }

    if (jumlahProses == 0){
        cout << "Semua servis sudah berstatus SELESAI." << endl;
        return;
    }

    int idWO;
    cout << "Masukkan ID Work Order yang selesai: ";
    if (!readNumber(idWO)){
        return;
    }

    adrWorkOrder node = searchWorkOrder(treeWO, idWO);
    if (node == nullptr || node->service == nullptr){
        cout << RED << "Work Order #" << idWO << " tidak ditemukan." << RESET << endl;
    } else if (node->service->info.status == "SELESAI"){
        cout << "Work Order #" << idWO << " sudah berstatus SELESAI sebelumnya." << endl;
    } else {
        long long total = hitungTotalBiaya(node->service);
        node->service->info.status = "SELESAI";
        cout << GREEN << "Work Order #" << idWO << " berhasil diselesaikan!" << RESET << endl;
        cout << "Total Tagihan (Jasa + Suku Cadang): Rp " << total << endl;
    }
}

void tampilRiwayatServis(ListServis LS, ListKendaraan LK){
    cout << "\n--- RIWAYAT SERVIS KENDARAAN ---" << endl;
    if (isEmptyKendaraan(LK)){
        cout << "Belum ada kendaraan terdaftar." << endl;
        return;
    }
    string plat;
    cout << "Masukkan Plat Nomor Kendaraan: ";
    if (!(cin >> plat)){
        return;
    }
    plat = convertStrToUpper(plat);

    adrKendaraan k = findKendaraanByPlatNomor(LK, plat);
    if (k == nullptr){
        cout << RED << "Kendaraan dengan plat " << plat << " tidak ditemukan." << RESET << endl;
        return;
    }

    cout << "Kendaraan: " << k->info.platNomor << " | " << k->info.merek
         << " (" << k->info.tahun << ") | Pemilik: " << k->info.pemilik << endl;

    adrServis p = LS.first;
    int count = 0;
    long long totalPengeluaran = 0;
    while (p != nullptr){
        if (p->kendaraan == k){
            long long biaya = hitungTotalBiaya(p);
            totalPengeluaran += biaya;
            count++;
            cout << count << ". WO #" << p->info.idWorkOrder
                 << " | Tgl: " << p->info.tanggalServis
                 << " | Jenis: " << p->info.jenis
                 << " | Mekanik: " << p->mekanik->info.nama
                 << " | Total: Rp " << biaya
                 << " | Status: " << p->info.status << endl;
        }
        p = p->next;
    }

    if (count == 0){
        cout << "Belum ada riwayat servis untuk kendaraan ini." << endl;
    } else {
        cout << "Total Servis: " << count << " | Total Biaya: Rp " << totalPengeluaran << endl;
    }
}

void tampilDaftarKendaraan(ListKendaraan LK, ListServis LS){
    cout << "\n--- DAFTAR KENDARAAN ---" << endl;
    if (isEmptyKendaraan(LK)){
        cout << "Daftar kendaraan kosong." << endl;
        return;
    }
    adrKendaraan k = LK.first;
    int no = 1;
    while (k != nullptr){
        int jmlServis = hitungBanyakServisByKendaraan(LS, k->info.platNomor);
        adrServis terakhir = lastServisByKendaraan(LS, k->info.platNomor);
        string tglTerakhir = "-";
        if (terakhir != nullptr){
            tglTerakhir = terakhir->info.tanggalServis;
        }

        cout << no << ". " << k->info.platNomor
             << " | Merek: " << k->info.merek
             << " | Tahun: " << k->info.tahun
             << " | Pemilik: " << k->info.pemilik
             << " | Jml Servis: " << jmlServis
             << " | Servis Selesai Terakhir: " << tglTerakhir << endl;
        k = k->next;
        no++;
    }
}

void tampilDaftarMekanik(ListMekanik LM, ListServis LS){
    cout << "\n--- DAFTAR MEKANIK & BEBAN KERJA ---" << endl;
    if (isEmptyMekanik(LM)){
        cout << "Daftar mekanik kosong." << endl;
        return;
    }
    adrMekanik m = LM.first;
    int no = 1;
    while (m != nullptr){
        int totalServis = hitungBanyakServisByMekanik(LS, m->info.id);
        int aktif = 0;
        long long pendapatan = 0;
        adrServis s = LS.first;
        while (s != nullptr){
            if (s->mekanik == m){
                if (s->info.status == "PROSES"){
                    aktif++;
                } else if (s->info.status == "SELESAI"){
                    pendapatan += s->info.biayaJasa;
                }
            }
            s = s->next;
        }
        cout << no << ". [" << m->info.id << "] " << m->info.nama
             << " | Spesialisasi: " << m->info.spesialisasi
             << " | Aktif: " << aktif
             << " | Total Servis: " << totalServis
             << " | Pendapatan Jasa Selesai: Rp " << pendapatan << endl;
        m = m->next;
        no++;
    }
}

void tampilSemuaServis(ListServis LS){
    cout << "\n--- SEMUA WORK ORDER SERVIS ---" << endl;
    if (isEmptyServis(LS)){
        cout << "Belum ada work order servis." << endl;
        return;
    }
    adrServis p = LS.first;
    while (p != nullptr){
        long long total = hitungTotalBiaya(p);
        cout << "WO #" << p->info.idWorkOrder
             << " | Tgl: " << p->info.tanggalServis
             << " | Plat: " << p->kendaraan->info.platNomor
             << " | Jenis: " << p->info.jenis
             << " | Mekanik: " << p->mekanik->info.nama
             << " | Total: Rp " << total
             << " | Status: " << p->info.status << endl;
        p = p->next;
    }
}

void printStatistik(ListMekanik LM, ListKendaraan LK, ListServis LS){
    cout << "\n--- STATISTIK BENGKEL ---" << endl;
    cout << "Total Mekanik   : " << countMekanik(LM) << endl;
    cout << "Total Kendaraan : " << countKendaraan(LK) << endl;
    cout << "Total Servis    : " << countServis(LS) << endl;

    int cntMesin = hitungBanyakServisByJenis(LS, "MESIN");
    int cntBody = hitungBanyakServisByJenis(LS, "BODY");
    int cntListrik = hitungBanyakServisByJenis(LS, "KELISTRIKAN");
    cout << "  - MESIN       : " << cntMesin << endl;
    cout << "  - BODY        : " << cntBody << endl;
    cout << "  - KELISTRIKAN : " << cntListrik << endl;

    int proses = countServisByStatus(LS, "PROSES");
    int selesai = countServisByStatus(LS, "SELESAI");
    long long totalPendapatan = 0;
    adrServis s = LS.first;
    while (s != nullptr){
        if (s->info.status == "SELESAI"){
            totalPendapatan += hitungTotalBiaya(s);
        }
        s = s->next;
    }
    cout << "Status PROSES   : " << proses << endl;
    cout << "Status SELESAI  : " << selesai << endl;
    cout << "Total Pendapatan: Rp " << totalPendapatan << endl;

    // Jenis servis terbanyak
    if (countServis(LS) > 0){
        string topJenis = "MESIN";
        int maxJenis = cntMesin;
        if (cntBody > maxJenis){
            maxJenis = cntBody;
            topJenis = "BODY";
        }
        if (cntListrik > maxJenis){
            maxJenis = cntListrik;
            topJenis = "KELISTRIKAN";
        }
        cout << "Jenis Servis Terbanyak      : " << topJenis << " (" << maxJenis << " kali)" << endl;
    }

    // Mekanik pendapatan tertinggi
    // Pendapatan ()
    adrMekanik m = LM.first;
    adrMekanik topMekanik = nullptr;
    long long maxPendapatan = -1;
    while (m != nullptr){
        long long sum = 0;
        bool hasCompletedService = false;
        adrServis cur = LS.first;
        while (cur != nullptr){
            if (cur->mekanik == m && cur->info.status == "SELESAI"){
                sum += cur->info.biayaJasa;
                hasCompletedService = true;
            }
            cur = cur->next;
        }
        if (hasCompletedService && sum > maxPendapatan){
            maxPendapatan = sum;
            topMekanik = m;
        }
        m = m->next;
    }
    if (topMekanik != nullptr){
        cout << "Mekanik Pendapatan Jasa Tertinggi: " << topMekanik->info.nama
             << " [" << topMekanik->info.id << "] (Rp " << maxPendapatan << ")" << endl;
    }
}

void printStatistikBulanan(ListServis LS){
    cout << "\n--- STATISTIK SERVIS PER BULAN ---" << endl;
    if (isEmptyServis(LS)){
        cout << "Belum ada data servis." << endl;
        return;
    }
    for (int b = 1; b <= 12; b++){
        int jml = countServisByBulan(LS, b);
        if (jml > 0){
            cout << "- " << convertBulan(b) << ": " << jml << " servis" << endl;
        }
    }
}

void reminderServis(ListKendaraan LK, ListServis LS){
    cout << "\n--- REMINDER SERVIS BERKALA ---" << endl;
    if (isEmptyKendaraan(LK)){
        cout << "Belum ada kendaraan terdaftar." << endl;
        return;
    }
    const int intervalBulan = 6;
    string tglSekarang;
    cout << "Masukkan tanggal hari ini (YYYY-MM-DD): ";
    if (!readDate(tglSekarang)){
        return;
    }
    cout << "Interval pengingat: " << intervalBulan << " bulan" << endl;

    int thnNow = getTahun(tglSekarang);
    int blnNow = getBulan(tglSekarang);
    int hariNow = getHari(tglSekarang);
    int hariTerakhirBulan = daysInMonth(thnNow, blnNow);

    adrKendaraan k = LK.first;
    while (k != nullptr){
        adrServis lastS = lastServisByKendaraan(LS, k->info.platNomor);
        if (lastS == nullptr){
            cout << "- " << k->info.platNomor << " (" << k->info.pemilik << "): Belum ada servis selesai." << endl;
        } else {
            int selisihBulan = (thnNow - getTahun(lastS->info.tanggalServis)) * 12
                             + (blnNow - getBulan(lastS->info.tanggalServis));
            int hariJatuhTempo = getHari(lastS->info.tanggalServis);
            if (hariJatuhTempo > hariTerakhirBulan){
                hariJatuhTempo = hariTerakhirBulan;
            }
            if (selisihBulan > intervalBulan
                || (selisihBulan == intervalBulan && hariNow >= hariJatuhTempo)){
                cout << RED << "- " << k->info.platNomor << " (" << k->info.pemilik
                     << "): PERLU SERVIS BERKALA (Terakhir: " << lastS->info.tanggalServis << ")" << RESET << endl;
            } else {
                cout << GREEN << "- " << k->info.platNomor << " (" << k->info.pemilik
                     << "): Belum jatuh tempo (Terakhir: " << lastS->info.tanggalServis << ")" << RESET << endl;
            }
        }
        k = k->next;
    }
}

void printInfoBST(BSTWorkOrder treeWO){
    cout << "\n--- INFO STRUKTUR BST WORK ORDER ---" << endl;
    int totalNode = countNodesBST(treeWO.root);
    int tinggi = heightBST(treeWO.root);
    adrWorkOrder minNode = findMinWorkOrder(treeWO.root);
    adrWorkOrder maxNode = findMaxWorkOrder(treeWO.root);

    cout << "Total Node BST : " << totalNode << endl;
    cout << "Height BST     : " << tinggi << endl;
    if (minNode != nullptr){
        cout << "Min Work Order : #" << minNode->workOrderNumber << endl;
    } else {
        cout << "Min Work Order : -" << endl;
    }
    if (maxNode != nullptr){
        cout << "Max Work Order : #" << maxNode->workOrderNumber << endl;
    } else {
        cout << "Max Work Order : -" << endl;
    }
}

void tambahKendaraanBaru(ListKendaraan &LK){
    Kendaraan baru;
    cout << "Masukkan Plat Nomor: ";
    if (!(cin >> baru.platNomor)){
        return;
    }
    baru.platNomor = convertStrToUpper(baru.platNomor);
    if (findKendaraanByPlatNomor(LK, baru.platNomor) != nullptr){
        cout << RED << "Plat nomor sudah terdaftar!" << RESET << endl;
        return;
    }
    cout << "Masukkan Merek: ";
    if (!getline(cin >> ws, baru.merek)){
        return;
    }
    cout << "Masukkan Tahun: ";
    if (!readNumber(baru.tahun)){
        return;
    }
    cout << "Masukkan Nama Pemilik: ";
    if (!getline(cin >> ws, baru.pemilik)){
        return;
    }
    insertLastKendaraan(LK, allocateKendaraan(baru));
    cout << GREEN << "Kendaraan berhasil ditambahkan." << RESET << endl;
}

void tambahMekanikBaru(ListMekanik &LM){
    Mekanik baru;
    cout << "Masukkan ID Mekanik (misal M006): ";
    if (!(cin >> baru.id)){
        return;
    }
    baru.id = convertStrToUpper(baru.id);
    if (findMekanikById(LM, baru.id) != nullptr){
        cout << RED << "ID Mekanik sudah terdaftar!" << RESET << endl;
        return;
    }
    cout << "Masukkan Nama Mekanik: ";
    if (!getline(cin >> ws, baru.nama)){
        return;
    }
    cout << "Masukkan Spesialisasi (MESIN/BODY/KELISTRIKAN): ";
    if (!(cin >> baru.spesialisasi)){
        return;
    }
    baru.spesialisasi = convertStrToUpper(baru.spesialisasi);
    if (!isValidServiceType(baru.spesialisasi)){
        cout << RED << "Spesialisasi mekanik tidak valid." << RESET << endl;
        return;
    }
    insertFirstMekanik(LM, allocateMekanik(baru));
    cout << GREEN << "Mekanik berhasil ditambahkan." << RESET << endl;
}

void editKendaraan(ListKendaraan &LK){
    string plat;
    cout << "Masukkan Plat Nomor kendaraan yang akan diedit: ";
    if (!(cin >> plat)){
        return;
    }
    plat = convertStrToUpper(plat);
    adrKendaraan k = findKendaraanByPlatNomor(LK, plat);
    if (k == nullptr){
        cout << RED << "Kendaraan tidak ditemukan." << RESET << endl;
        return;
    }
    Kendaraan updated = k->info;
    cout << "Merek baru (" << updated.merek << "): ";
    if (!getline(cin >> ws, updated.merek)){
        return;
    }
    cout << "Tahun baru (" << updated.tahun << "): ";
    if (!readNumber(updated.tahun)){
        return;
    }
    cout << "Pemilik baru (" << updated.pemilik << "): ";
    if (!getline(cin >> ws, updated.pemilik)){
        return;
    }
    k->info = updated;
    cout << GREEN << "Data kendaraan berhasil diperbarui." << RESET << endl;
}

void editMekanik(ListMekanik &LM){
    string id;
    cout << "Masukkan ID Mekanik yang akan diedit: ";
    if (!(cin >> id)){
        return;
    }
    id = convertStrToUpper(id);
    adrMekanik m = findMekanikById(LM, id);
    if (m == nullptr){
        cout << RED << "Mekanik tidak ditemukan." << RESET << endl;
        return;
    }
    Mekanik updated = m->info;
    cout << "Nama baru (" << updated.nama << "): ";
    if (!getline(cin >> ws, updated.nama)){
        return;
    }
    cout << "Spesialisasi baru (" << updated.spesialisasi << "): ";
    if (!(cin >> updated.spesialisasi)){
        return;
    }
    updated.spesialisasi = convertStrToUpper(updated.spesialisasi);
    if (!isValidServiceType(updated.spesialisasi)){
        cout << RED << "Spesialisasi mekanik tidak valid." << RESET << endl;
        return;
    }
    m->info = updated;
    cout << GREEN << "Data mekanik berhasil diperbarui." << RESET << endl;
}

void editServis(ListServis &LS, ListMekanik LM, BSTWorkOrder treeWO){
    int idWO;
    cout << "Masukkan ID Work Order yang akan diedit: ";
    if (!readNumber(idWO)){
        return;
    }
    adrWorkOrder node = searchWorkOrder(treeWO, idWO);
    if (node == nullptr || node->service == nullptr){
        cout << RED << "Work Order tidak ditemukan." << RESET << endl;
        return;
    }
    adrServis s = node->service;
    Servis updated = s->info;
    cout << "Biaya jasa baru (" << updated.biayaJasa << "): ";
    if (!readNumber(updated.biayaJasa)){
        return;
    }
    cout << "Biaya suku cadang baru (" << updated.biayaSukuCadang << "): ";
    if (!readNumber(updated.biayaSukuCadang)){
        return;
    }
    cout << "Tanggal servis baru (" << updated.tanggalServis << "): ";
    if (!readDate(updated.tanggalServis)){
        return;
    }
    cout << "Status baru (PROSES/SELESAI) [" << updated.status << "]: ";
    if (!(cin >> updated.status)){
        return;
    }
    updated.status = convertStrToUpper(updated.status);
    if (updated.status != "PROSES" && updated.status != "SELESAI"){
        cout << RED << "Status servis tidak valid." << RESET << endl;
        return;
    }

    adrMekanik mechanic = s->mekanik;
    if (mechanic == nullptr){
        mechanic = findMekanikTerbaik(LM, LS, updated.jenis);
        if (mechanic == nullptr){
            cout << RED << "Mekanik yang sesuai tidak ditemukan." << RESET << endl;
            return;
        }
    }
    s->info = updated;
    s->mekanik = mechanic;
    cout << GREEN << "Data servis berhasil diperbarui." << RESET << endl;
}

void removeIndexedService(ListServis &LS, BSTWorkOrder &treeWO, adrServis target){
    // Remove the BST reference before releasing the service node.
    deleteWorkOrder(treeWO, target->info.idWorkOrder);
    adrServis removed = nullptr;
    if (target == LS.first){
        deleteFirstServis(LS, removed);
    } else if (target == LS.last){
        deleteLastServis(LS, removed);
    } else {
        deleteAfterServis(LS, removed, target->prev);
    }
    delete removed;
}

void hapusServisByIdWO(ListServis &LS, BSTWorkOrder &treeWO, int idWO){
    adrWorkOrder node = searchWorkOrder(treeWO, idWO);
    if (node == nullptr || node->service == nullptr){
        cout << RED << "Work Order #" << idWO << " tidak ditemukan." << RESET << endl;
        return;
    }
    removeIndexedService(LS, treeWO, node->service);
    cout << GREEN << "Work Order #" << idWO << " berhasil dihapus dari BST dan MLL." << RESET << endl;
}

void hapusKendaraanByPlat(ListKendaraan &LK, ListServis &LS, BSTWorkOrder &treeWO, string platNomor){
    adrKendaraan target = findKendaraanByPlatNomor(LK, platNomor);
    if (target == nullptr){
        cout << RED << "Kendaraan dengan plat " << platNomor << " tidak ditemukan." << RESET << endl;
        return;
    }

    // Hapus semua servis milik kendaraan ini dari BST dan MLL
    adrServis cur = LS.first;
    while (cur != nullptr){
        adrServis nextNode = cur->next;
        if (cur->kendaraan == target){
            removeIndexedService(LS, treeWO, cur);
        }
        cur = nextNode;
    }

    // Hapus kendaraan dari ListKendaraan
    adrKendaraan delK = nullptr;
    if (target == LK.first){
        deleteFirstKendaraan(LK, delK);
    } else {
        adrKendaraan prec = LK.first;
        while (prec != nullptr && prec->next != target){
            prec = prec->next;
        }
        deleteAfterKendaraan(LK, delK, prec);
    }
    if (delK != nullptr){
        delete delK;
    }
    cout << GREEN << "Kendaraan " << platNomor << " beserta riwayat servisnya berhasil dihapus." << RESET << endl;
}

void hapusMekanikById(ListMekanik &LM, ListServis &LS, BSTWorkOrder &treeWO, string idMekanik){
    adrMekanik target = findMekanikById(LM, idMekanik);
    if (target == nullptr){
        cout << RED << "Mekanik dengan ID " << idMekanik << " tidak ditemukan." << RESET << endl;
        return;
    }

    // Lepas relasi servis milik mekanik dari MLL dan BST sebelum menghapus node mekanik.
    adrServis cur = LS.first;
    while (cur != nullptr){
        adrServis nextNode = cur->next;
        if (cur->mekanik == target){
            removeIndexedService(LS, treeWO, cur);
        }
        cur = nextNode;
    }

    adrMekanik delM = nullptr;
    if (target == LM.first){
        deleteFirstMekanik(LM, delM);
    } else {
        adrMekanik prec = LM.first;
        while (prec != nullptr && prec->next != target){
            prec = prec->next;
        }
        deleteAfterMekanik(LM, delM, prec);
    }
    if (delM != nullptr){
        delete delM;
    }
    cout << GREEN << "Mekanik " << idMekanik << " beserta riwayat servisnya berhasil dihapus." << RESET << endl;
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

// Data Dummy (MLL + BST)
void dummy(ListMekanik &LM, ListKendaraan &LK, ListServis &LS, BSTWorkOrder &treeWO){
    // 10 Data Dummy Mekanik
    Mekanik dataMekanik[10] = {
        {"M001", "Budi Santoso",    "MESIN"},
        {"M002", "Andi Pratama",    "BODY"},
        {"M003", "Siti Rahmawati",  "KELISTRIKAN"},
        {"M004", "Rina Marlina",    "MESIN"},
        {"M005", "Dewi Lestari",    "BODY"},
        {"M006", "Fajar Nugroho",   "KELISTRIKAN"},
        {"M007", "Hendra Wijaya",   "MESIN"},
        {"M008", "Gilang Ramadhan", "BODY"},
        {"M009", "Nadia Putri",     "KELISTRIKAN"},
        {"M010", "Rizky Fauzan",    "MESIN"}
    };

    adrMekanik pm[10];
    for (int i = 0; i < 10; i++){
        pm[i] = allocateMekanik(dataMekanik[i]);
        insertFirstMekanik(LM, pm[i]);
    }

    // 10 Data Dummy Kendaraan
    Kendaraan dataKendaraan[10] = {
        {"B1234XYZ", "Toyota Avanza",      2020, "John Doe"},
        {"B5678ABC", "Honda Brio",         2019, "Jane Smith"},
        {"D9876DEF", "Suzuki Ertiga",      2021, "Ahmad Fauzi"},
        {"D4321GHI", "Mitsubishi Xpander", 2022, "Alice Tan"},
        {"B8765JKL", "Daihatsu Terios",    2023, "Bob Santoso"},
        {"D1122MNO", "Toyota Innova",      2021, "Citra Kirana"},
        {"B3344PQR", "Honda HR-V",         2022, "Dimas Anggara"},
        {"D5566STU", "Hyundai Stargazer",  2023, "Eka Saputra"},
        {"B7788VWX", "Mazda CX-5",         2020, "Farhan Hakim"},
        {"D9900YZA", "Nissan Livina",      2018, "Gita Gutawa"}
    };

    adrKendaraan pk[10];
    for (int i = 0; i < 10; i++){
        pk[i] = allocateKendaraan(dataKendaraan[i]);
        insertLastKendaraan(LK, pk[i]);
    }

    // 20 Data Dummy Servis (urutan tanggal kronologis, ID WO seimbang untuk BST)
    Servis dataServis[20] = {
        {1010, "MESIN",       250000, 180000, "SELESAI", "2026-01-12"},
        {1005, "BODY",        300000, 220000, "SELESAI", "2026-02-05"},
        {1015, "KELISTRIKAN", 150000,  95000, "SELESAI", "2026-02-20"},
        {1003, "MESIN",       275000, 310000, "SELESAI", "2026-03-14"},
        {1008, "BODY",        400000, 350000, "SELESAI", "2026-04-02"},
        {1012, "KELISTRIKAN", 175000, 120000, "SELESAI", "2026-04-19"},
        {1018, "MESIN",       320000, 450000, "SELESAI", "2026-05-08"},
        {1001, "BODY",        220000, 150000, "SELESAI", "2026-05-27"},
        {1004, "KELISTRIKAN", 200000, 160000, "SELESAI", "2026-06-11"},
        {1006, "MESIN",       280000, 200000, "SELESAI", "2026-07-03"},
        {1009, "BODY",        350000, 280000, "SELESAI", "2026-07-24"},
        {1011, "KELISTRIKAN", 160000, 110000, "SELESAI", "2026-08-15"},
        {1014, "MESIN",       300000, 390000, "SELESAI", "2026-09-09"},
        {1016, "BODY",        260000, 190000, "SELESAI", "2026-10-01"},
        {1020, "KELISTRIKAN", 190000, 140000, "PROSES",  "2026-11-12"},
        {1002, "MESIN",       310000, 270000, "PROSES",  "2026-11-25"},
        {1007, "BODY",        380000, 300000, "PROSES",  "2026-12-02"},
        {1013, "KELISTRIKAN", 170000, 130000, "PROSES",  "2026-12-05"},
        {1017, "MESIN",       290000, 340000, "PROSES",  "2026-12-09"},
        {1019, "MESIN",       240000, 175000, "PROSES",  "2026-12-11"}
    };

    // Mapping indeks mekanik & kendaraan (spesialisasi mekanik sesuai jenis servis)
    int idxMek[20]  = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 1, 2, 0, 4, 5, 3, 7, 8, 6, 9};
    int idxKend[20] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    for (int i = 0; i < 20; i++){
        adrServis ps = allocateServis(dataServis[i], pm[idxMek[i]], pk[idxKend[i]]);
        insertLastServis(LS, ps);
        insertWorkOrder(treeWO, ps->info.idWorkOrder, ps);
    }
}
