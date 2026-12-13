#ifndef BENGKEL_H_INCLUDED
#define BENGKEL_H_INCLUDED

#include <iostream>
#include "mll.h"
#include "bst.h"
#include "util.h"
using namespace std;

string formatAngka(long long nilai);
/* IS: nilai nominal tersedia.
   FS: Menghasilkan teks angka dengan pemisah ribuan titik. */
string rupiah(long long nilai);
/* IS: nilai nominal tersedia.
   FS: Menghasilkan teks "RP " dan angka berformat ribuan. */
bool parseNumber(const string &input, int &number);
/* IS: input adalah teks; number berisi nilai lama.
   FS: True dan number diperbarui jika angka desimal nonnegatif valid; selain itu false dan number tetap. */
bool readNumber(int &number);
/* IS: cin siap dibaca; number berisi nilai lama.
   FS: True dan number diisi jika token angka valid; selain itu false. */
bool readDate(string &date);
/* IS: cin siap dibaca.
   FS: date diisi tanggal valid dan true dikembalikan; false jika input gagal. */
bool isValidServiceType(const string &type);
/* IS: type berisi teks jenis.
   FS: True hanya untuk MESIN, BODY, atau KELISTRIKAN. */

// Inisialisasi & Dummy Data
void createListnBST(ListMekanik &LM, ListKendaraan &LK, ListServis &LS, BSTWorkOrder &treeWO);
/* IS: keempat struktur belum tentu terinisialisasi.
   FS: Semua list dan BST diinisialisasi kosong. */
void clearBengkel(ListMekanik &LM, ListKendaraan &LK, ListServis &LS, BSTWorkOrder &treeWO);
/* IS: semua struktur terinisialisasi dan BST mengindeks LS.
   FS: Semua node servis, mekanik, kendaraan, serta indeks BST dibebaskan. */

void dummy(ListMekanik &LM, ListKendaraan &LK, ListServis &LS, BSTWorkOrder &treeWO);
/* IS: semua struktur terinisialisasi kosong.
   FS: Data contoh mekanik, kendaraan, servis, serta indeks WO dimasukkan. */
// Menus
void printMenu(string judulBengkel);
/* IS: cout siap digunakan.
   FS: Menu utama dicetak tanpa mengubah data. */
void pilihMenu(ListMekanik &LM, ListKendaraan &LK, ListServis &LS, BSTWorkOrder &treeWO);
/* IS: struktur bengkel terinisialisasi dan cin siap dibaca.
   FS: Pilihan dijalankan hingga keluar atau input habis; data dapat berubah. */
void printSubMenu(int menu);
/* IS: menu adalah nomor menu.
   FS: Submenu untuk menu 5..9 dicetak jika sesuai. */
void pilihSubMenu(int menu, ListMekanik &LM, ListKendaraan &LK, ListServis &LS, BSTWorkOrder &treeWO);
/* IS: menu 5..9 dan struktur terinisialisasi.
   FS: Pilihan submenu dijalankan hingga 0 atau input habis; data dapat berubah. */

// Helper & Transaksi Servis (Sinkron MLL + BST)
int generateNextIdWO(ListServis LS);
/* IS: LS terinisialisasi.
   FS: ID setelah ID terbesar (minimal 1001) dikembalikan, atau 0 bila batas int tercapai. */
adrMekanik findMekanikTerbaik(ListMekanik LM, ListServis LS, string spesialisasi);
/* IS: LM dan LS terinisialisasi; spesialisasi huruf kapital.
   FS: Alamat mekanik sesuai dengan beban PROSES terkecil dikembalikan, atau nullptr. */
Servis inputServis(int idWO);
/* IS: idWO adalah ID calon servis; cin siap dibaca.
   FS: Servis PROSES ber-ID idWO dikembalikan jika valid; jika gagal ID hasil 0. */
void orderServis(ListServis &LS, ListKendaraan &LK, ListMekanik LM, BSTWorkOrder &treeWO, string platnomor);
/* IS: struktur bengkel terinisialisasi; platnomor plat calon servis.
   FS: Kendaraan dapat didaftarkan dan servis baru ditambah ke LS serta BST jika input valid. */
void checkServis(BSTWorkOrder treeWO, ListServis LS);
/* IS: LS dan BST terinisialisasi serta saling sesuai.
   FS: Informasi servis menurut ID atau plat dicetak; data tetap. */
void completeServis(ListServis &LS, BSTWorkOrder treeWO);
/* IS: LS dan BST terinisialisasi serta saling sesuai.
   FS: Status WO terpilih menjadi SELESAI bila valid; tagihan dicetak. */

// Tampilan & Laporan
void tampilRiwayatServis(ListServis LS, ListKendaraan LK);
/* IS: LS dan LK terinisialisasi.
   FS: Riwayat servis plat terpilih dan total biaya dicetak; data tetap. */
void tampilDaftarKendaraan(ListKendaraan LK, ListServis LS);
/* IS: LK dan LS terinisialisasi.
   FS: Daftar kendaraan dan ringkasan servis dicetak; data tetap. */
void tampilDaftarMekanik(ListMekanik LM, ListServis LS);
/* IS: LM dan LS terinisialisasi.
   FS: Daftar mekanik, beban, serta pendapatan jasa dicetak; data tetap. */
void tampilSemuaServis(ListServis LS);
/* IS: LS terinisialisasi.
   FS: Semua WO dicetak; data tetap. */
void printStatistik(ListMekanik LM, ListKendaraan LK, ListServis LS);
/* IS: LM, LK, LS terinisialisasi.
   FS: Ringkasan statistik bengkel dicetak; data tetap. */
void printStatistikBulanan(ListServis LS);
/* IS: LS terinisialisasi.
   FS: Statistik per bulan untuk tahun pilihan (atau semua tahun) dicetak; data tetap. */
void reminderServis(ListKendaraan LK, ListServis LS);
/* IS: LK dan LS terinisialisasi; cin siap membaca tanggal.
   FS: Pengingat servis berdasarkan servis selesai terakhir dicetak; data tetap. */
void printInfoBST(BSTWorkOrder treeWO);
/* IS: treeWO terinisialisasi.
   FS: Jumlah simpul/daun, tinggi, serta ID minimum/maksimum dicetak; pohon tetap. */

// Manajemen / Edit & Hapus Data (Sinkron MLL + BST)
void tambahKendaraanBaru(ListKendaraan &LK);
/* IS: LK terinisialisasi; cin siap dibaca.
   FS: Kendaraan ditambah jika plat unik dan input valid. */
void tambahMekanikBaru(ListMekanik &LM);
/* IS: LM terinisialisasi; cin siap dibaca.
   FS: Mekanik ditambah jika ID unik dan spesialisasi valid. */
void editKendaraan(ListKendaraan &LK);
/* IS: LK terinisialisasi; cin siap dibaca.
   FS: Merek, tahun, dan pemilik kendaraan terpilih diperbarui jika input valid. */
void editMekanik(ListMekanik &LM);
/* IS: LM terinisialisasi; cin siap dibaca.
   FS: Nama dan spesialisasi mekanik terpilih diperbarui jika input valid. */
void editServis(ListServis &LS, ListMekanik LM, BSTWorkOrder treeWO);
/* IS: LS dan BST terinisialisasi; cin siap dibaca.
   FS: Biaya, tanggal, status, dan relasi mekanik WO terpilih diperbarui jika valid. */
void hapusServisByIdWO(ListServis &LS, BSTWorkOrder &treeWO, int idWO);
/* IS: LS dan BST saling sesuai.
   FS: WO ber-ID sesuai dihapus dari LS dan BST serta memorinya dibebaskan. */
void hapusKendaraanByPlat(ListKendaraan &LK, ListServis &LS, BSTWorkOrder &treeWO, string platNomor);
/* IS: LK, LS, dan BST saling sesuai.
   FS: Kendaraan sesuai beserta servis dan indeks WO-nya dihapus. */
void hapusMekanikById(ListMekanik &LM, ListServis &LS, BSTWorkOrder &treeWO, string idMekanik);
/* IS: LM, LS, dan BST saling sesuai.
   FS: Mekanik sesuai beserta servis dan indeks WO-nya dihapus. */
void removeIndexedService(ListServis &LS, BSTWorkOrder &treeWO, adrServis target);
/* IS: LS dan treeWO terinisialisasi serta saling sinkron; target menunjuk simpul valid di dalam LS.
   FS: Indeks target->info.idWorkOrder dihapus dari treeWO, lalu simpul target dilepas dari LS dan memorinya dibebaskan.*/


// Print
void printServiceDetails(adrServis p);
/* IS: p menunjuk simpul servis valid dengan relasi kendaraan dan mekanik yang valid.
   FS: Rincian lengkap work order (ID, tanggal, kendaraan, mekanik, jenisrincian biaya, total, dan status) tercetak ke cout dalam bentuk tabel detail; data tetap.*/


#endif // BENGKEL_H_INCLUDED