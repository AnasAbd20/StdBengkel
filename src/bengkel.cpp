#include "bengkel.h"

const int BATAS_ANGKA = 2147483647;

string formatAngka(long long nilai){
    string angka = to_string(nilai);
    for (int i = (int) angka.length() - 3; i > 0; i -= 3){
        angka.insert(i, ".");
    }
    return angka;
}

string rupiah(long long nilai){
    return "RP " + formatAngka(nilai);
}

bool parseNumber(const string &input, int &number){
    int result = 0;
    bool valid = !input.empty();
    for (size_t i = 0; i < input.length() && valid; i++){
        int digit = input[i] - '0';
        if (digit < 0 || digit > 9 || result > (BATAS_ANGKA - digit) / 10){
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
        cout << RED << "INPUT TIDAK VALID! MASUKKAN ANGKA BULAT NONNEGATIF." << RESET << endl;
        cin.ignore(1000, '\n');
        return false;
    }
    return true;
}

bool readDate(string &date){
    cin >> date;
    while (cin && !isValidTanggal(date)){
        cout << RED << "TANGGAL TIDAK VALID! GUNAKAN YYYY-MM-DD: " << RESET;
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
    cout << "2. CHECK SERVIS (NOMOR WO ATAU PLAT NOMOR)" << endl;
    cout << "3. COMPLETE SERVIS" << endl;
    cout << "4. RIWAYAT SERVIS KENDARAAN" << endl;
    cout << "5. DAFTAR KENDARAAN & MEKANIK" << endl;
    cout << "6. EDIT & HAPUS DATA" << endl;
    cout << "7. PRINT INFO & REMINDER" << endl;
    cout << "8. PRINT STATISTICS" << endl;
    cout << "9. INSPEKSI BST (TRAVERSAL & TREE INFO)" << endl;
    cout << "0. EXIT" << endl;
    cout << "========================================" << endl;
    cout << RESET;
}

void printSubMenu(int menu){
    cout << BLUE;
    if (menu == 5){
        cout << "\n--- SUBMENU: DAFTAR MASTER ---" << endl;
        cout << "1. DAFTAR SEMUA KENDARAAN" << endl;
        cout << "2. DAFTAR SEMUA MEKANIK" << endl;
        cout << "0. KEMBALI" << endl;
    } else if (menu == 6){
        cout << "\n--- SUBMENU: EDIT & HAPUS DATA ---" << endl;
        cout << "1. TAMBAH KENDARAAN BARU" << endl;
        cout << "2. TAMBAH MEKANIK BARU" << endl;
        cout << "3. EDIT DATA KENDARAAN" << endl;
        cout << "4. EDIT DATA MEKANIK" << endl;
        cout << "5. EDIT DATA SERVIS" << endl;
        cout << "6. HAPUS WORK ORDER SERVIS" << endl;
        cout << "7. HAPUS DATA KENDARAAN (BESERTA SERVISNYA)" << endl;
        cout << "8. HAPUS DATA MEKANIK (BESERTA SERVISNYA)" << endl;
        cout << "0. KEMBALI" << endl;
    } else if (menu == 7){
        cout << "\n--- SUBMENU: PRINT INFO & REMINDER ---" << endl;
        cout << "1. INFO SEMUA MEKANIK & SERVISNYA" << endl;
        cout << "2. INFO SEMUA KENDARAAN" << endl;
        cout << "3. INFO SEMUA WORK ORDER SERVIS" << endl;
        cout << "4. REMINDER SERVIS BERKALA" << endl;
        cout << "0. KEMBALI" << endl;
    } else if (menu == 8){
        cout << "\n--- SUBMENU: PRINT STATISTICS ---" << endl;
        cout << "1. RINGKASAN STATISTIK BENGKEL" << endl;
        cout << "2. BEBAN KERJA & PENDAPATAN MEKANIK" << endl;
        cout << "3. STATISTIK SERVIS PER BULAN" << endl;
        cout << "0. KEMBALI" << endl;
    } else if (menu == 9){
        cout << "\n--- SUBMENU: INSPEKSI BST WORK ORDER ---" << endl;
        cout << "1. TRAVERSAL IN-ORDER" << endl;
        cout << "2. TRAVERSAL PRE-ORDER" << endl;
        cout << "3. TRAVERSAL POST-ORDER" << endl;
        cout << "4. INFO STRUKTUR BST (MIN, MAX, HEIGHT, COUNT)" << endl;
        cout << "0. KEMBALI" << endl;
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
                cout << RED << "SUBMENU TIDAK TERSEDIA. SILAKAN ULANGI!" << RESET << endl;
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
                cout << "MASUKKAN ID WORK ORDER YANG AKAN DIHAPUS: ";
                if (readNumber(idWO)){
                    hapusServisByIdWO(LS, treeWO, idWO);
                }
            } else if (subOption == 7){
                string plat;
                cout << "MASUKKAN PLAT NOMOR KENDARAAN YANG AKAN DIHAPUS: ";
                if (cin >> plat){
                    hapusKendaraanByPlat(LK, LS, treeWO, convertStrToUpper(plat));
                }
            } else if (subOption == 8){
                string idMek;
                cout << "MASUKKAN ID MEKANIK YANG AKAN DIHAPUS: ";
                if (cin >> idMek){
                    hapusMekanikById(LM, LS, treeWO, convertStrToUpper(idMek));
                }
            } else if (subOption != 0){
                cout << RED << "SUBMENU TIDAK TERSEDIA. SILAKAN ULANGI!" << RESET << endl;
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
                cout << RED << "SUBMENU TIDAK TERSEDIA. SILAKAN ULANGI!" << RESET << endl;
            }
        } else if (menu == 8){
            if (subOption == 1){
                printStatistik(LM, LK, LS);
            } else if (subOption == 2){
                tampilDaftarMekanik(LM, LS);
            } else if (subOption == 3){
                printStatistikBulanan(LS);
            } else if (subOption != 0){
                cout << RED << "SUBMENU TIDAK TERSEDIA. SILAKAN ULANGI!" << RESET << endl;
            }
        } else if (menu == 9){
            if (subOption == 1){
                cout << "IN-ORDER BST   : ";
                if (treeWO.root == nullptr){
                    cout << "(KOSONG)";
                } else {
                    inOrderWorkOrder(treeWO.root);
                }
                cout << endl;
            } else if (subOption == 2){
                cout << "PRE-ORDER BST  : ";
                if (treeWO.root == nullptr){
                    cout << "(KOSONG)";
                } else {
                    preOrderWorkOrder(treeWO.root);
                }
                cout << endl;
            } else if (subOption == 3){
                cout << "POST-ORDER BST : ";
                if (treeWO.root == nullptr){
                    cout << "(KOSONG)";
                } else {
                    postOrderWorkOrder(treeWO.root);
                }
                cout << endl;
            } else if (subOption == 4){
                printInfoBST(treeWO);
            } else if (subOption != 0){
                cout << RED << "SUBMENU TIDAK TERSEDIA. SILAKAN ULANGI!" << RESET << endl;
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
                cout << GREEN << "KELUAR DARI PROGRAM..." << RESET << endl;
            } else if (option == 1){
                string plat;
                cout << "\n--- ORDER SERVIS ---" << endl;
                cout << "MASUKKAN PLAT NOMOR KENDARAAN: ";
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
    if (maxId == BATAS_ANGKA){
        return 0;
    }
    return maxId + 1;
}

adrMekanik findMekanikTerbaik(ListMekanik LM, ListServis LS, string spesialisasi){
    adrMekanik p = LM.first;
    adrMekanik best = nullptr;
    int minBeban = 0;
    int minTotal = 0;

    while (p != nullptr){
        if (convertStrToUpper(p->info.spesialisasi) == spesialisasi){
            int bebanAktif = 0;
            int totalServis = 0;
            adrServis s = LS.first;
            while (s != nullptr){
                if (s->mekanik == p){
                    totalServis++;
                    if (s->info.status == "PROSES"){
                        bebanAktif++;
                    }
                }
                s = s->next;
            }

            // Pilih beban aktif paling sedikit. Jika sama, pilih total servis paling sedikit.
            if (best == nullptr || bebanAktif < minBeban
                || (bebanAktif == minBeban && totalServis < minTotal)){
                best = p;
                minBeban = bebanAktif;
                minTotal = totalServis;
            }
        }
        p = p->next;
    }
    return best;
}

Servis inputServis(int idWO){
    Servis dataServis = {};
    cout << "ID WORK ORDER (AUTO): " << idWO << endl;
    cout << "MASUKKAN JENIS SERVIS (MESIN/BODY/KELISTRIKAN): ";
    if (!(cin >> dataServis.jenis)){
        return dataServis;
    }
    dataServis.jenis = convertStrToUpper(dataServis.jenis);
    if (!isValidServiceType(dataServis.jenis)){
        cout << RED << "JENIS SERVIS TIDAK VALID." << RESET << endl;
        return dataServis;
    }

    cout << "MASUKKAN BIAYA JASA: ";
    if (!readNumber(dataServis.biayaJasa)){
        return dataServis;
    }
    if (dataServis.biayaJasa <= 0){
        cout << RED << "BIAYA JASA HARUS LEBIH DARI 0." << RESET << endl;
        return dataServis;
    }

    cout << "MASUKKAN BIAYA SUKU CADANG: ";
    if (!readNumber(dataServis.biayaSukuCadang)){
        return dataServis;
    }
    if (dataServis.biayaSukuCadang <= 0){
        cout << RED << "BIAYA SUKU CADANG HARUS LEBIH DARI 0." << RESET << endl;
        return dataServis;
    }

    cout << "MASUKKAN TANGGAL SERVIS (YYYY-MM-DD): ";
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
        cout << RED << "KENDARAAN DENGAN PLAT NOMOR " << platnomor << " BELUM TERDAFTAR." << RESET << endl;
        string daftar;
        cout << "DAFTARKAN KENDARAAN BARU SEKARANG? (Y/N): ";
        if (cin >> daftar && convertStrToUpper(daftar) == "Y"){
            Kendaraan baru;
            baru.platNomor = platnomor;
            cout << "MASUKKAN MEREK KENDARAAN: ";
            if (!getline(cin >> ws, baru.merek)){
                return;
            }
            cout << "MASUKKAN TAHUN KENDARAAN: ";
            if (!readNumber(baru.tahun)){
                return;
            }
            cout << "MASUKKAN NAMA PEMILIK: ";
            if (!getline(cin >> ws, baru.pemilik)){
                return;
            }
            k = allocateKendaraan(baru);
            insertLastKendaraan(LK, k);
            cout << GREEN << "KENDARAAN BERHASIL DIDAFTARKAN." << RESET << endl;
        } else {
            return;
        }
    }

    int nextId = generateNextIdWO(LS);
    if (nextId == 0){
        cout << RED << "NOMOR WORK ORDER SUDAH MENCAPAI BATAS." << RESET << endl;
        return;
    }
    Servis dataServis = inputServis(nextId);
    if (dataServis.idWorkOrder == 0){
        return;
    }
    adrMekanik m = findMekanikTerbaik(LM, LS, dataServis.jenis);

    if (m == nullptr){
        cout << RED << "MEKANIK DENGAN SPESIALISASI " << dataServis.jenis << " TIDAK DITEMUKAN." << RESET << endl;
    } else {
        adrServis p = allocateServis(dataServis, m, k);
        if (!insertWorkOrder(treeWO, p->info.idWorkOrder, p)){
            delete p;
            cout << RED << "NOMOR WORK ORDER SUDAH TERDAFTAR. SERVIS BATAL DITAMBAHKAN." << RESET << endl;
            return;
        }
        insertLastServis(LS, p);

        cout << GREEN << "SERVIS BERHASIL DITAMBAHKAN KE MLL & BST!" << RESET << endl;

        string label[5];
        string nilai[5];
        label[0] = "WORK ORDER";
        nilai[0] = "#" + to_string(p->info.idWorkOrder);
        label[1] = "KENDARAAN";
        nilai[1] = k->info.platNomor + " (" + k->info.merek + ")";
        label[2] = "MEKANIK";
        nilai[2] = m->info.nama + " [" + m->info.id + "]";
        label[3] = "JENIS SERVIS";
        nilai[3] = p->info.jenis;
        label[4] = "STATUS";
        nilai[4] = p->info.status;
        cetakDetailTabel(label, nilai, 5);
    }
}

void printServiceDetails(adrServis p){
    string label[9];
    string nilai[9];

    label[0] = "ID WORK ORDER";
    nilai[0] = to_string(p->info.idWorkOrder);
    label[1] = "TANGGAL SERVIS";
    nilai[1] = p->info.tanggalServis + " (" + stringBulanServis(p) + ")";
    label[2] = "KENDARAAN";
    nilai[2] = p->kendaraan->info.platNomor + " (" + p->kendaraan->info.merek
               + " - " + p->kendaraan->info.pemilik + ")";
    label[3] = "MEKANIK";
    nilai[3] = p->mekanik->info.nama + " (" + p->mekanik->info.id
               + " - " + p->mekanik->info.spesialisasi + ")";
    label[4] = "JENIS SERVIS";
    nilai[4] = p->info.jenis;
    label[5] = "BIAYA JASA";
    nilai[5] = rupiah(p->info.biayaJasa);
    label[6] = "BIAYA SUKU CADANG";
    nilai[6] = rupiah(p->info.biayaSukuCadang);
    label[7] = "TOTAL BIAYA";
    nilai[7] = rupiah(hitungTotalBiaya(p));
    label[8] = "STATUS";
    nilai[8] = p->info.status;

    cetakDetailTabel(label, nilai, 9);
}

void checkServis(BSTWorkOrder treeWO, ListServis LS){
    cout << "\n--- CHECK SERVIS ---" << endl;
    if (isEmptyServis(LS)){
        cout << "BELUM ADA DATA WORK ORDER." << endl;
        return;
    }
    string query;
    cout << "MASUKKAN ID WORK ORDER ATAU PLAT NOMOR: ";
    if (!(cin >> query)){
        return;
    }
    int idWO;
    if (parseNumber(query, idWO)){
        adrWorkOrder node = searchWorkOrder(treeWO, idWO);
        if (node != nullptr && node->service != nullptr){
            printServiceDetails(node->service);
        } else {
            cout << RED << "WORK ORDER #" << idWO << " TIDAK DITEMUKAN DI BST." << RESET << endl;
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
        cout << "TIDAK ADA SERVIS BERSTATUS PROSES UNTUK PLAT " << plat << "." << endl;
    }
}

void completeServis(ListServis &LS, BSTWorkOrder treeWO){
    cout << "\n--- COMPLETE SERVIS ---" << endl;
    // cek list kosong
    if (isEmptyServis(LS)){
        cout << "BELUM ADA DATA SERVIS." << endl;
        return; // kembali jika kosong
    }

    adrServis p = LS.first;
    int jumlahProses = 0;
    BarisTabel baris[BARIS_MAKS];
    while (p != nullptr && jumlahProses < BARIS_MAKS){
        // cek jika status = "PROSES"
        if (p->info.status == "PROSES"){
            baris[jumlahProses].sel[0] = to_string(jumlahProses + 1);
            baris[jumlahProses].sel[1] = to_string(p->info.idWorkOrder);
            baris[jumlahProses].sel[2] = p->kendaraan->info.platNomor;
            baris[jumlahProses].sel[3] = p->info.jenis;
            baris[jumlahProses].sel[4] = p->mekanik->info.nama;
            baris[jumlahProses].sel[5] = rupiah(hitungTotalBiaya(p));
            baris[jumlahProses].sel[6] = p->info.status;
            jumlahProses++;
        }
        p = p->next;
    }
    //  cek jika semua proses sudah = "SELESAI"
    if (jumlahProses == 0){
        cout << "SEMUA SERVIS SUDAH BERSTATUS SELESAI." << endl;
        return;
    }
    // insialisasi baris kolom header
    string header[7] = {"NO", "WO", "PLAT", "JENIS", "MEKANIK", "TOTAL BIAYA", "STATUS"};
    bool rataKanan[7] = {true, true, false, false, false, true, false}; // ratakanan
    cetakTabel(header, baris, jumlahProses, 7, rataKanan);

    int idWO;
    cout << "MASUKKAN ID WORK ORDER YANG SELESAI: "; // input id Work Order
    // cek valid
    if (!readNumber(idWO)){
        return;
    }
    // search id work ordernya
    adrWorkOrder node = searchWorkOrder(treeWO, idWO);
    if (node == nullptr || node->service == nullptr){ 
        cout << RED << "WORK ORDER #" << idWO << " TIDAK DITEMUKAN." << RESET << endl;
    } else if (node->service->info.status == "SELESAI"){
        cout << "WORK ORDER #" << idWO << " SUDAH BERSTATUS SELESAI SEBELUMNYA." << endl;
    } else {
        long long total = hitungTotalBiaya(node->service);
        node->service->info.status = "SELESAI"; // Ubah jadi status = "SELESAI"
        cout << GREEN << "WORK ORDER #" << idWO << " BERHASIL DISELESAIKAN!" << RESET << endl;
        cout << "TOTAL TAGIHAN (JASA + SUKU CADANG): " << rupiah(total) << endl;
    }
}

void tampilRiwayatServis(ListServis LS, ListKendaraan LK){
    cout << "\n--- RIWAYAT SERVIS KENDARAAN ---" << endl;
    if (isEmptyKendaraan(LK)){
        cout << "BELUM ADA KENDARAAN TERDAFTAR." << endl;
        return;
    }
    string plat;
    cout << "MASUKKAN PLAT NOMOR KENDARAAN: ";
    if (!(cin >> plat)){
        return;
    }
    plat = convertStrToUpper(plat);

    adrKendaraan k = findKendaraanByPlatNomor(LK, plat);
    if (k == nullptr){
        cout << RED << "KENDARAAN DENGAN PLAT " << plat << " TIDAK DITEMUKAN." << RESET << endl;
        return;
    }

    string labelKendaraan[4] = {"PLAT NOMOR", "MEREK", "TAHUN", "PEMILIK"};
    string nilaiKendaraan[4];
    nilaiKendaraan[0] = k->info.platNomor;
    nilaiKendaraan[1] = k->info.merek;
    nilaiKendaraan[2] = to_string(k->info.tahun);
    nilaiKendaraan[3] = k->info.pemilik;
    cetakDetailTabel(labelKendaraan, nilaiKendaraan, 4);

    adrServis p = LS.first;
    int count = 0;
    long long totalPengeluaran = 0;
    BarisTabel baris[BARIS_MAKS];
    while (p != nullptr && count < BARIS_MAKS){
        if (p->kendaraan == k){
            long long biaya = hitungTotalBiaya(p);
            totalPengeluaran += biaya;
            baris[count].sel[0] = to_string(count + 1);
            baris[count].sel[1] = to_string(p->info.idWorkOrder);
            baris[count].sel[2] = p->info.tanggalServis;
            baris[count].sel[3] = p->info.jenis;
            baris[count].sel[4] = p->mekanik->info.nama;
            baris[count].sel[5] = rupiah(biaya);
            baris[count].sel[6] = p->info.status;
            count++;
        }
        p = p->next;
    }

    if (count == 0){
        cout << "BELUM ADA RIWAYAT SERVIS UNTUK KENDARAAN INI." << endl;
    } else {
        string header[7] = {"NO", "WO", "TANGGAL", "JENIS", "MEKANIK", "TOTAL BIAYA", "STATUS"};
        bool rataKanan[7] = {true, true, false, false, false, true, false};
        cetakTabel(header, baris, count, 7, rataKanan);
        cout << "TOTAL SERVIS: " << count << " | TOTAL BIAYA: " << rupiah(totalPengeluaran) << endl;
    }
}

void tampilDaftarKendaraan(ListKendaraan LK, ListServis LS){
    cout << "\n--- DAFTAR KENDARAAN ---" << endl;
    if (isEmptyKendaraan(LK)){
        cout << "DAFTAR KENDARAAN KOSONG." << endl;
        return;
    }
    adrKendaraan k = LK.first;
    int no = 0;
    BarisTabel baris[BARIS_MAKS];
    while (k != nullptr && no < BARIS_MAKS){
        int jmlServis = hitungBanyakServisByKendaraan(LS, k->info.platNomor);
        adrServis terakhir = lastServisByKendaraan(LS, k->info.platNomor);
        string tglTerakhir = "-";
        if (terakhir != nullptr){
            tglTerakhir = terakhir->info.tanggalServis;
        }

        baris[no].sel[0] = to_string(no + 1);
        baris[no].sel[1] = k->info.platNomor;
        baris[no].sel[2] = k->info.merek;
        baris[no].sel[3] = to_string(k->info.tahun);
        baris[no].sel[4] = k->info.pemilik;
        baris[no].sel[5] = to_string(jmlServis);
        baris[no].sel[6] = tglTerakhir;
        no++;
        k = k->next;
    }

    string header[7] = {"NO", "PLAT NOMOR", "MEREK", "TAHUN", "PEMILIK", "JML SERVIS", "SERVIS TERAKHIR"};
    bool rataKanan[7] = {true, false, false, true, false, true, false};
    cetakTabel(header, baris, no, 7, rataKanan);
}

void tampilDaftarMekanik(ListMekanik LM, ListServis LS){
    cout << "\n--- DAFTAR MEKANIK & BEBAN KERJA ---" << endl;
    if (isEmptyMekanik(LM)){
        cout << "DAFTAR MEKANIK KOSONG." << endl;
        return;
    }
    adrMekanik m = LM.first;
    int no = 0;
    BarisTabel baris[BARIS_MAKS];
    while (m != nullptr && no < BARIS_MAKS){
        int totalServis = hitungBanyakServisByMekanik(LS, m->info.id);
        int aktif = 0;
        long long pendapatanSelesai = 0;
        long long potensiProses = 0;
        adrServis s = LS.first;
        while (s != nullptr){
            if (s->mekanik == m){
                if (s->info.status == "PROSES"){
                    aktif++;
                    potensiProses += s->info.biayaJasa;
                } else if (s->info.status == "SELESAI"){
                    pendapatanSelesai += s->info.biayaJasa;
                }
            }
            s = s->next;
        }

        baris[no].sel[0] = to_string(no + 1);
        baris[no].sel[1] = m->info.id;
        baris[no].sel[2] = m->info.nama;
        baris[no].sel[3] = m->info.spesialisasi;
        baris[no].sel[4] = to_string(aktif);
        baris[no].sel[5] = to_string(totalServis);
        baris[no].sel[6] = rupiah(pendapatanSelesai);
        baris[no].sel[7] = rupiah(potensiProses);

        m = m->next;
        no++;
    }

    string header[8] = {"NO", "ID", "NAMA MEKANIK", "SPESIALISASI", "AKTIF", "TOTAL SERVIS",
                        "PENDAPATAN JASA (COMPLETE)", "POTENSI JASA (PROSES)"};
    bool rataKanan[8] = {true, false, false, false, true, true, true, true};
    cetakTabel(header, baris, no, 8, rataKanan);
}

void tampilSemuaServis(ListServis LS){
    cout << "\n--- SEMUA WORK ORDER SERVIS ---" << endl;
    if (isEmptyServis(LS)){
        cout << "BELUM ADA WORK ORDER SERVIS." << endl;
        return;
    }
    adrServis p = LS.first;
    int no = 0;
    BarisTabel baris[BARIS_MAKS];
    while (p != nullptr && no < BARIS_MAKS){
        baris[no].sel[0] = to_string(p->info.idWorkOrder);
        baris[no].sel[1] = p->info.tanggalServis;
        baris[no].sel[2] = p->kendaraan->info.platNomor;
        baris[no].sel[3] = p->info.jenis;
        baris[no].sel[4] = p->mekanik->info.nama;
        baris[no].sel[5] = rupiah(p->info.biayaJasa);
        baris[no].sel[6] = rupiah(p->info.biayaSukuCadang);
        baris[no].sel[7] = rupiah(hitungTotalBiaya(p));
        baris[no].sel[8] = p->info.status;
        no++;
        p = p->next;
    }

    string header[9] = {"WO", "TANGGAL", "PLAT", "JENIS", "MEKANIK", "JASA",
                        "SUKU CADANG", "TOTAL", "STATUS"};
    bool rataKanan[9] = {true, false, false, false, false, true, true, true, false};
    cetakTabel(header, baris, no, 9, rataKanan);
}

void printStatistik(ListMekanik LM, ListKendaraan LK, ListServis LS){
    cout << "\n--- STATISTIK BENGKEL ---" << endl;

    BarisTabel master[3];
    master[0].sel[0] = "TOTAL MEKANIK";
    master[0].sel[1] = to_string(countMekanik(LM));
    master[1].sel[0] = "TOTAL KENDARAAN";
    master[1].sel[1] = to_string(countKendaraan(LK));
    master[2].sel[0] = "TOTAL WORK ORDER";
    master[2].sel[1] = to_string(countServis(LS));
    string masterHeader[2] = {"METRIK", "NILAI"};
    bool masterRata[2] = {false, true};
    cetakTabel(masterHeader, master, 3, 2, masterRata);

    int cntMesin = hitungBanyakServisByJenis(LS, "MESIN");
    int cntBody = hitungBanyakServisByJenis(LS, "BODY");
    int cntListrik = hitungBanyakServisByJenis(LS, "KELISTRIKAN");

    BarisTabel jenis[3];
    jenis[0].sel[0] = "MESIN";
    jenis[0].sel[1] = to_string(cntMesin);
    jenis[1].sel[0] = "BODY";
    jenis[1].sel[1] = to_string(cntBody);
    jenis[2].sel[0] = "KELISTRIKAN";
    jenis[2].sel[1] = to_string(cntListrik);
    string jenisHeader[2] = {"JENIS SERVIS", "JUMLAH"};
    bool jenisRata[2] = {false, true};
    cetakTabel(jenisHeader, jenis, 3, 2, jenisRata);

    int proses = countServisByStatus(LS, "PROSES");
    int selesai = countServisByStatus(LS, "SELESAI");
    long long jasaSelesai = 0;
    long long partsSelesai = 0;
    long long jasaProses = 0;
    long long partsProses = 0;

    adrServis s = LS.first;
    while (s != nullptr){
        if (s->info.status == "SELESAI"){
            jasaSelesai += s->info.biayaJasa;
            partsSelesai += s->info.biayaSukuCadang;
        } else if (s->info.status == "PROSES"){
            jasaProses += s->info.biayaJasa;
            partsProses += s->info.biayaSukuCadang;
        }
        s = s->next;
    }

    long long totalSelesai = jasaSelesai + partsSelesai;
    long long totalProses = jasaProses + partsProses;

    BarisTabel pendapatan[3];
    pendapatan[0].sel[0] = "COMPLETE (SELESAI)";
    pendapatan[0].sel[1] = to_string(selesai);
    pendapatan[0].sel[2] = rupiah(jasaSelesai);
    pendapatan[0].sel[3] = rupiah(partsSelesai);
    pendapatan[0].sel[4] = rupiah(totalSelesai);

    pendapatan[1].sel[0] = "POTENSI (PROSES)";
    pendapatan[1].sel[1] = to_string(proses);
    pendapatan[1].sel[2] = rupiah(jasaProses);
    pendapatan[1].sel[3] = rupiah(partsProses);
    pendapatan[1].sel[4] = rupiah(totalProses);

    pendapatan[2].sel[0] = "TOTAL REALISASI + POTENSI";
    pendapatan[2].sel[1] = to_string(selesai + proses);
    pendapatan[2].sel[2] = rupiah(jasaSelesai + jasaProses);
    pendapatan[2].sel[3] = rupiah(partsSelesai + partsProses);
    pendapatan[2].sel[4] = rupiah(totalSelesai + totalProses);

    string pendapatanHeader[5] = {"KATEGORI PENDAPATAN", "JUMLAH WO", "BIAYA JASA",
                                  "SUKU CADANG", "TOTAL"};
    bool pendapatanRata[5] = {false, true, true, true, true};
    cetakTabel(pendapatanHeader, pendapatan, 3, 5, pendapatanRata);

    cout << "TOTAL PENDAPATAN REALISASI (COMPLETE): " << rupiah(totalSelesai) << endl;
    cout << "POTENSI PENDAPATAN (PROSES)  : " << rupiah(totalProses) << endl;
    cout << "CATATAN: PENDAPATAN REALISASI HANYA DIHITUNG DARI WORK ORDER BERSTATUS SELESAI." << endl;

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
        cout << "JENIS SERVIS TERBANYAK: " << topJenis << " (" << maxJenis << " KALI)" << endl;
    }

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
        cout << "MEKANIK PENDAPATAN JASA TERTINGGI: " << convertStrToUpper(topMekanik->info.nama)
             << " [" << topMekanik->info.id << "] (" << rupiah(maxPendapatan) << ")" << endl;
    }
}

void printStatistikBulanan(ListServis LS){
    cout << "\n--- STATISTIK SERVIS PER BULAN ---" << endl;
    if (isEmptyServis(LS)){
        cout << "BELUM ADA DATA SERVIS." << endl;
        return;
    }

    int minTahun = 0;
    int maxTahun = 0;
    adrServis p = LS.first;
    while (p != nullptr){
        int tahun = getTahun(p->info.tanggalServis);
        if (minTahun == 0 || tahun < minTahun){
            minTahun = tahun;
        }
        if (tahun > maxTahun){
            maxTahun = tahun;
        }
        p = p->next;
    }

    int pilihanTahun;
    cout << "MASUKKAN TAHUN STATISTIK (" << minTahun << "-" << maxTahun
         << ", 0 UNTUK SEMUA): ";
    if (!readNumber(pilihanTahun)){
        return;
    }
    if (pilihanTahun != 0 && (pilihanTahun < minTahun || pilihanTahun > maxTahun)){
        cout << "TAHUN " << pilihanTahun << " TIDAK ADA DALAM DATA." << endl;
        return;
    }

    int tahunAwal = (pilihanTahun == 0) ? minTahun : pilihanTahun;
    int tahunAkhir = (pilihanTahun == 0) ? maxTahun : pilihanTahun;

    BarisTabel baris[BARIS_MAKS];
    int jumlahBaris = 0;
    for (int tahun = tahunAwal; tahun <= tahunAkhir; tahun++){
        for (int b = 1; b <= 12; b++){
            int jml = 0;
            int selesai = 0;
            int proses = 0;
            long long pendapatan = 0;
            adrServis s = LS.first;
            while (s != nullptr){
                if (getTahun(s->info.tanggalServis) == tahun
                    && getBulan(s->info.tanggalServis) == b){
                    jml++;
                    if (s->info.status == "SELESAI"){
                        selesai++;
                        pendapatan += hitungTotalBiaya(s);
                    } else if (s->info.status == "PROSES"){
                        proses++;
                    }
                }
                s = s->next;
            }

            if (jml > 0 && jumlahBaris < BARIS_MAKS){
                baris[jumlahBaris].sel[0] = to_string(tahun);
                baris[jumlahBaris].sel[1] = convertBulan(b);
                baris[jumlahBaris].sel[2] = to_string(jml);
                baris[jumlahBaris].sel[3] = to_string(selesai);
                baris[jumlahBaris].sel[4] = to_string(proses);
                baris[jumlahBaris].sel[5] = rupiah(pendapatan);
                jumlahBaris++;
            }
        }
    }

    if (jumlahBaris == 0){
        cout << "TIDAK ADA DATA SERVIS UNTUK TAHUN TERSEBUT." << endl;
        return;
    }

    string header[6] = {"TAHUN", "BULAN", "JUMLAH SERVIS", "COMPLETE", "PROSES",
                        "PENDAPATAN COMPLETE"};
    bool rataKanan[6] = {true, false, true, true, true, true};
    cetakTabel(header, baris, jumlahBaris, 6, rataKanan);
}

void reminderServis(ListKendaraan LK, ListServis LS){
    cout << "\n--- REMINDER SERVIS BERKALA ---" << endl;
    if (isEmptyKendaraan(LK)){
        cout << "BELUM ADA KENDARAAN TERDAFTAR." << endl;
        return;
    }
    const int intervalBulan = 6;
    string tglSekarang;
    cout << "MASUKKAN TANGGAL HARI INI (YYYY-MM-DD): ";
    if (!readDate(tglSekarang)){
        return;
    }
    cout << "INTERVAL PENGINGAT: " << intervalBulan << " BULAN" << endl;

    int thnNow = getTahun(tglSekarang);
    int blnNow = getBulan(tglSekarang);
    int hariNow = getHari(tglSekarang);
    int hariTerakhirBulan = daysInMonth(thnNow, blnNow);

    adrKendaraan k = LK.first;
    int jumlahBaris = 0;
    BarisTabel baris[BARIS_MAKS];
    while (k != nullptr && jumlahBaris < BARIS_MAKS){
        adrServis lastS = lastServisSelesaiByKendaraan(LS, k->info.platNomor);
        baris[jumlahBaris].sel[0] = k->info.platNomor;
        baris[jumlahBaris].sel[1] = k->info.pemilik;
        if (lastS == nullptr){
            baris[jumlahBaris].sel[2] = "-";
            baris[jumlahBaris].sel[3] = "BELUM ADA SERVIS SELESAI";
        } else {
            baris[jumlahBaris].sel[2] = lastS->info.tanggalServis;
            int selisihBulan = (thnNow - getTahun(lastS->info.tanggalServis)) * 12
                             + (blnNow - getBulan(lastS->info.tanggalServis));
            int hariJatuhTempo = getHari(lastS->info.tanggalServis);
            if (hariJatuhTempo > hariTerakhirBulan){
                hariJatuhTempo = hariTerakhirBulan;
            }
            if (selisihBulan > intervalBulan
                || (selisihBulan == intervalBulan && hariNow >= hariJatuhTempo)){
                baris[jumlahBaris].sel[3] = "PERLU SERVIS BERKALA";
            } else {
                baris[jumlahBaris].sel[3] = "BELUM JATUH TEMPO";
            }
        }
        jumlahBaris++;
        k = k->next;
    }

    string header[4] = {"PLAT", "PEMILIK", "SERVIS SELESAI TERAKHIR", "STATUS REMINDER"};
    bool rataKanan[4] = {false, false, false, false};
    cetakTabel(header, baris, jumlahBaris, 4, rataKanan);
    cout << "CATATAN: REMINDER HANYA MENGGUNAKAN SERVIS BERSTATUS SELESAI." << endl;
}

void printInfoBST(BSTWorkOrder treeWO){
    cout << "\n--- INFO STRUKTUR BST WORK ORDER ---" << endl;
    int totalNode = countNodesBST(treeWO.root);
    int tinggi = heightBST(treeWO.root);
    adrWorkOrder minNode = findMinWorkOrder(treeWO.root);
    adrWorkOrder maxNode = findMaxWorkOrder(treeWO.root);

    string label[5] = {"TOTAL NODE BST", "HEIGHT BST", "MIN WORK ORDER", "MAX WORK ORDER", "TOTAL LEAF"};
    string nilai[5];
    nilai[0] = to_string(totalNode);
    nilai[1] = to_string(tinggi);
    nilai[2] = minNode != nullptr ? "#" + to_string(minNode->workOrderNumber) : "-";
    nilai[3] = maxNode != nullptr ? "#" + to_string(maxNode->workOrderNumber) : "-";
    nilai[4] = to_string(countLeafBST(treeWO.root));

    cetakDetailTabel(label, nilai, 5);
}

void tambahKendaraanBaru(ListKendaraan &LK){
    Kendaraan baru;
    cout << "MASUKKAN PLAT NOMOR: ";
    if (!(cin >> baru.platNomor)){
        return;
    }
    baru.platNomor = convertStrToUpper(baru.platNomor);
    if (findKendaraanByPlatNomor(LK, baru.platNomor) != nullptr){
        cout << RED << "PLAT NOMOR SUDAH TERDAFTAR!" << RESET << endl;
        return;
    }
    cout << "MASUKKAN MEREK: ";
    if (!getline(cin >> ws, baru.merek)){
        return;
    }
    cout << "MASUKKAN TAHUN: ";
    if (!readNumber(baru.tahun)){
        return;
    }
    cout << "MASUKKAN NAMA PEMILIK: ";
    if (!getline(cin >> ws, baru.pemilik)){
        return;
    }
    insertLastKendaraan(LK, allocateKendaraan(baru));
    cout << GREEN << "KENDARAAN BERHASIL DITAMBAHKAN." << RESET << endl;
}

void tambahMekanikBaru(ListMekanik &LM){
    Mekanik baru;
    cout << "MASUKKAN ID MEKANIK (MISAL M006): ";
    if (!(cin >> baru.id)){
        return;
    }
    baru.id = convertStrToUpper(baru.id);
    if (findMekanikById(LM, baru.id) != nullptr){
        cout << RED << "ID MEKANIK SUDAH TERDAFTAR!" << RESET << endl;
        return;
    }
    cout << "MASUKKAN NAMA MEKANIK: ";
    if (!getline(cin >> ws, baru.nama)){
        return;
    }
    cout << "MASUKKAN SPESIALISASI (MESIN/BODY/KELISTRIKAN): ";
    if (!(cin >> baru.spesialisasi)){
        return;
    }
    baru.spesialisasi = convertStrToUpper(baru.spesialisasi);
    if (!isValidServiceType(baru.spesialisasi)){
        cout << RED << "SPESIALISASI MEKANIK TIDAK VALID." << RESET << endl;
        return;
    }
    insertFirstMekanik(LM, allocateMekanik(baru));
    cout << GREEN << "MEKANIK BERHASIL DITAMBAHKAN." << RESET << endl;
}

void editKendaraan(ListKendaraan &LK){
    string plat;
    cout << "MASUKKAN PLAT NOMOR KENDARAAN YANG AKAN DIEDIT: ";
    if (!(cin >> plat)){
        return;
    }
    plat = convertStrToUpper(plat);
    adrKendaraan k = findKendaraanByPlatNomor(LK, plat);
    if (k == nullptr){
        cout << RED << "KENDARAAN TIDAK DITEMUKAN." << RESET << endl;
        return;
    }
    Kendaraan updated = k->info;
    cout << "MEREK BARU (" << convertStrToUpper(updated.merek) << "): ";
    if (!getline(cin >> ws, updated.merek)){
        return;
    }
    cout << "TAHUN BARU (" << updated.tahun << "): ";
    if (!readNumber(updated.tahun)){
        return;
    }
    cout << "PEMILIK BARU (" << convertStrToUpper(updated.pemilik) << "): ";
    if (!getline(cin >> ws, updated.pemilik)){
        return;
    }
    k->info = updated;
    cout << GREEN << "DATA KENDARAAN BERHASIL DIPERBARUI." << RESET << endl;
}

void editMekanik(ListMekanik &LM){
    string id;
    cout << "MASUKKAN ID MEKANIK YANG AKAN DIEDIT: ";
    if (!(cin >> id)){
        return;
    }
    id = convertStrToUpper(id);
    adrMekanik m = findMekanikById(LM, id);
    if (m == nullptr){
        cout << RED << "MEKANIK TIDAK DITEMUKAN." << RESET << endl;
        return;
    }
    Mekanik updated = m->info;
    cout << "NAMA BARU (" << convertStrToUpper(updated.nama) << "): ";
    if (!getline(cin >> ws, updated.nama)){
        return;
    }
    cout << "SPESIALISASI BARU (" << updated.spesialisasi << "): ";
    if (!(cin >> updated.spesialisasi)){
        return;
    }
    updated.spesialisasi = convertStrToUpper(updated.spesialisasi);
    if (!isValidServiceType(updated.spesialisasi)){
        cout << RED << "SPESIALISASI MEKANIK TIDAK VALID." << RESET << endl;
        return;
    }
    m->info = updated;
    cout << GREEN << "DATA MEKANIK BERHASIL DIPERBARUI." << RESET << endl;
}

void editServis(ListServis &LS, ListMekanik LM, BSTWorkOrder treeWO){
    int idWO;
    cout << "MASUKKAN ID WORK ORDER YANG AKAN DIEDIT: ";
    if (!readNumber(idWO)){
        return;
    }
    adrWorkOrder node = searchWorkOrder(treeWO, idWO);
    if (node == nullptr || node->service == nullptr){
        cout << RED << "WORK ORDER TIDAK DITEMUKAN." << RESET << endl;
        return;
    }
    adrServis s = node->service;
    Servis updated = s->info;
    cout << "BIAYA JASA BARU (" << updated.biayaJasa << "): ";
    if (!readNumber(updated.biayaJasa)){
        return;
    }
    if (updated.biayaJasa <= 0){
        cout << RED << "BIAYA JASA HARUS LEBIH DARI 0." << RESET << endl;
        return;
    }
    cout << "BIAYA SUKU CADANG BARU (" << updated.biayaSukuCadang << "): ";
    if (!readNumber(updated.biayaSukuCadang)){
        return;
    }
    if (updated.biayaSukuCadang <= 0){
        cout << RED << "BIAYA SUKU CADANG HARUS LEBIH DARI 0." << RESET << endl;
        return;
    }
    cout << "TANGGAL SERVIS BARU (" << updated.tanggalServis << "): ";
    if (!readDate(updated.tanggalServis)){
        return;
    }
    cout << "STATUS BARU (PROSES/SELESAI) [" << updated.status << "]: ";
    if (!(cin >> updated.status)){
        return;
    }
    updated.status = convertStrToUpper(updated.status);
    if (updated.status != "PROSES" && updated.status != "SELESAI"){
        cout << RED << "STATUS SERVIS TIDAK VALID." << RESET << endl;
        return;
    }

    adrMekanik mechanic = s->mekanik;
    if (mechanic == nullptr){
        mechanic = findMekanikTerbaik(LM, LS, updated.jenis);
        if (mechanic == nullptr){
            cout << RED << "MEKANIK YANG SESUAI TIDAK DITEMUKAN." << RESET << endl;
            return;
        }
    }
    s->info = updated;
    s->mekanik = mechanic;
    cout << GREEN << "DATA SERVIS BERHASIL DIPERBARUI." << RESET << endl;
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
        cout << RED << "WORK ORDER #" << idWO << " TIDAK DITEMUKAN." << RESET << endl;
        return;
    }
    removeIndexedService(LS, treeWO, node->service);
    cout << GREEN << "WORK ORDER #" << idWO << " BERHASIL DIHAPUS DARI BST DAN MLL." << RESET << endl;
}

void hapusKendaraanByPlat(ListKendaraan &LK, ListServis &LS, BSTWorkOrder &treeWO, string platNomor){
    adrKendaraan target = findKendaraanByPlatNomor(LK, platNomor);
    if (target == nullptr){
        cout << RED << "KENDARAAN DENGAN PLAT " << platNomor << " TIDAK DITEMUKAN." << RESET << endl;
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
    cout << GREEN << "KENDARAAN " << platNomor << " BESERTA RIWAYAT SERVISNYA BERHASIL DIHAPUS." << RESET << endl;
}

void hapusMekanikById(ListMekanik &LM, ListServis &LS, BSTWorkOrder &treeWO, string idMekanik){
    adrMekanik target = findMekanikById(LM, idMekanik);
    if (target == nullptr){
        cout << RED << "MEKANIK DENGAN ID " << idMekanik << " TIDAK DITEMUKAN." << RESET << endl;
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
    cout << GREEN << "MEKANIK " << idMekanik << " BESERTA RIWAYAT SERVISNYA BERHASIL DIHAPUS." << RESET << endl;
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
    while (p != nullptr){
        if (p->kendaraan != nullptr && p->kendaraan->info.platNomor == platNomor
            && p->info.status == "SELESAI"){
            return p;
        }
        p = p->prev;
    }
    return nullptr;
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
        {"M001", "BUDI SANTOSO",    "MESIN"},
        {"M002", "ANDI PRATAMA",    "BODY"},
        {"M003", "SITI RAHMAWATI",  "KELISTRIKAN"},
        {"M004", "RINA MARLINA",    "MESIN"},
        {"M005", "DEWI LESTARI",    "BODY"},
        {"M006", "FAJAR NUGROHO",   "KELISTRIKAN"},
        {"M007", "HENDRA WIJAYA",   "MESIN"},
        {"M008", "GILANG RAMADHAN", "BODY"},
        {"M009", "NADIA PUTRI",     "KELISTRIKAN"},
        {"M010", "RIZKY FAUZAN",    "MESIN"}
    };

    adrMekanik pm[10];
    for (int i = 0; i < 10; i++){
        pm[i] = allocateMekanik(dataMekanik[i]);
        insertFirstMekanik(LM, pm[i]);
    }

    // 10 Data Dummy Kendaraan
    Kendaraan dataKendaraan[10] = {
        {"B1234XYZ", "TOYOTA AVANZA",      2020, "JOHN DOE"},
        {"B5678ABC", "HONDA BRIO",         2019, "JANE SMITH"},
        {"D9876DEF", "SUZUKI ERTIGA",      2021, "AHMAD FAUZI"},
        {"D4321GHI", "MITSUBISHI XPANDER", 2022, "ALICE TAN"},
        {"B8765JKL", "DAIHATSU TERIOS",    2023, "BOB SANTOSO"},
        {"D1122MNO", "TOYOTA INNOVA",      2021, "CITRA KIRANA"},
        {"B3344PQR", "HONDA HR-V",         2022, "DIMAS ANGGARA"},
        {"D5566STU", "HYUNDAI STARGAZER",  2023, "EKA SAPUTRA"},
        {"B7788VWX", "MAZDA CX-5",         2020, "FARHAN HAKIM"},
        {"D9900YZA", "NISSAN LIVINA",      2018, "GITA GUTAWA"}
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
