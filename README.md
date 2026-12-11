# StdBengkel

StdBengkel adalah aplikasi **konsol C++** untuk mengelola kendaraan, mekanik, dan work order (WO) servis bengkel. Data disimpan dalam _linked list_; WO juga diindeks dengan _binary search tree_ (BST) berdasarkan nomor WO. Aplikasi memakai data contoh saat dimulai dan tidak menyimpan perubahan ke berkas.

## Anggota kelompok

| No. | NIM          | Nama            |
| :-: | :----------- | :-------------- |
|  1  | 103012500258 | Anas Abdurrahim |
|  2  | 103012500199 | Fahmi Aufa      |

## Fitur

- Mendaftarkan dan mengubah data kendaraan serta mekanik.
- Membuat WO servis dengan nomor otomatis dan memilih mekanik sesuai spesialisasi dan beban kerja.
- Mencari WO melalui nomor atau melihat servis berstatus `PROSES` berdasarkan plat kendaraan.
- Menyelesaikan, mengubah, atau menghapus WO; menghapus kendaraan/mekanik sekaligus WO terkait.
- Melihat riwayat servis, daftar master, statistik, pengingat servis berkala, serta traversal dan informasi BST.
- Menampilkan laporan dengan tabel konsol dan nominal rupiah.

### Fungsionalitas Umum MLL
- [x] Menambah elemen Mekanik (Parent), Kendaraan (Child), dan Servis (Relasi).
- [x] Menghapus elemen Mekanik (Parent) beserta Servisnya (Relasi), Menghapus elemen Kendaraan (Child) beserta Servisnya (Relasi), dan menghapus Servis (Relasi) tertentu.
- [x] Mencari elemen Mekanik (Parent), elemen Kendaraan (Child), serta mengecek apakah dua elemen saling berelasi.
- [x] Menampilkan seluruh Mekanik (Parent), Kendaraan (Child), beserta Servisnya (Relasi).
- [x] Menghitung jumlah Kendaraan (Child) dari Mekanik (Parent) tertentu dan jumlah Mekanik (Parent) dari Kendaraan (Child) tertentu.

### Fungsionalitas Umum BST
- [x] Insert node berdasarkan key yang ditentukan pada tiap topik.
- [x] Mencari node berdasarkan key.
- [x] Menghapus node (kasus daun, satu anak, dan dua anak).
- [x] Traversal in-order, pre-order, dan post-order.
- [x] Menampilkan nilai minimum, maksimum tinggi pohon, dan jumlah node.
### Fungsionalitas Khusus (Wajib)
- [x] Membuat work order dengan memilih mekanik sesuai spesialisasi yang bebannya paling sedikit.
- [x] Menyelesaikan servis: menghitung total biaya dan mengubah status work order.
- [x] Menampilkan riwayat servis suatu kendaraan beserta mekanik yang menanganinya.
- [x] Menampilkan mekanik dengan pendapatan jasa tertinggi dan jenis pekerjaan yang paling sering dikerjakan.

### Fungsionalitas Saran (Opsional)
- [x] Pengingat servis berkala berdasarkan tanggal servis terakhir.
- [] Garansi servis 7 hari untuk pekerjaan yang sama.
- [x] Rekap pendapatan bengkel per bulan.

## Struktur proyek

| Komponen            | Berkas                                                                  | Tanggung jawab                               |
| :------------------ | :---------------------------------------------------------------------- | :------------------------------------------- |
| Program utama       | [`main.cpp`](./main.cpp)                                                | Inisialisasi, menu, dan pembersihan memori.  |
| Pengelolaan bengkel | [`bengkel.h`](./include/bengkel.h) · [`bengkel.cpp`](./src/bengkel.cpp) | Transaksi, laporan, dan data contoh.         |
| Linked list         | [`mll.h`](./include/mll.h) · [`mll.cpp`](./src/mll.cpp)                 | Data dan operasi mekanik, kendaraan, servis. |
| Indeks BST          | [`bst.h`](./include/bst.h) · [`bst.cpp`](./src/bst.cpp)                 | Pencarian, penghapusan, dan traversal WO.    |
| Utilitas            | [`util.h`](./include/util.h) · [`util.cpp`](./src/util.cpp)             | Tanggal, teks, warna, dan tabel konsol.      |
| Proyek IDE          | [`StdBengkel.cbp`](./StdBengkel.cbp)                                    | Konfigurasi Code::Blocks (Debug/Release).    |
| Tata letak IDE      | [`StdBengkel.layout`](./StdBengkel.layout)                              | Pengaturan tampilan Code::Blocks.            |
| Hasil build         | [`bin/`](./bin/) · [`obj/`](./obj/)                                     | Program dan berkas objek hasil kompilasi.    |

## Struktur data

| Struktur        | Jenis              | Kegunaan                                                          |
| :-------------- | :----------------- | :---------------------------------------------------------------- |
| `ListMekanik`   | Singly linked list | Menyimpan mekanik beserta ID dan spesialisasinya.                 |
| `ListKendaraan` | Singly linked list | Menyimpan kendaraan berdasarkan plat nomor.                       |
| `ListServis`    | Doubly linked list | Menyimpan urutan WO; simpulnya merujuk mekanik dan kendaraan.     |
| `BSTWorkOrder`  | Binary search tree | Mengindeks nomor WO untuk pencarian, penambahan, dan penghapusan. |

BST menyimpan **referensi** ke simpul servis, bukan salinan data. Alur penghapusan servis pada menu menjaga indeks BST dan list tetap selaras. Kontrak _initial state_ (IS) dan _final state_ (FS) tiap deklarasi ada di header `include/`.

## Instalasi dan menjalankan

1. Pasang kompiler C++ dengan dukungan minimal C++11 (misalnya MinGW-w64 yang menyediakan `g++`). Jika memakai Code::Blocks, pastikan kompiler C++ telah dikonfigurasi di IDE.
2. Unduh repositori dari halaman GitHub, atau kloning dengan Git:

   ```powershell
   git clone https://github.com/AnasAbd20/StdBengkel.git
   cd StdBengkel
   ```

3. Build dan jalankan menggunakan salah satu cara berikut. Tidak ada dependensi pustaka eksternal. Warna menggunakan kode ANSI; tampilannya bergantung pada dukungan terminal.

**Code::Blocks:** buka `StdBengkel.cbp`, pilih target **Debug** atau **Release**, lalu gunakan **Build and Run**. Bila pengaturan pencarian header di Code::Blocks tidak menemukan `bengkel.h`, tambahkan direktori `include` pada _compiler search directories_.

**PowerShell (Windows), dari akar proyek:**

```powershell
New-Item -ItemType Directory -Force bin\Debug | Out-Null
g++ -std=c++11 -Iinclude main.cpp src\bengkel.cpp src\bst.cpp src\mll.cpp src\util.cpp -o bin\Debug\StdBengkel.exe
.\bin\Debug\StdBengkel.exe
```

Contoh pemeriksaan kompilasi tanpa membuat program:

```powershell
g++ -std=c++11 -Wall -Wextra -fsyntax-only -Iinclude main.cpp src\bengkel.cpp src\bst.cpp src\mll.cpp src\util.cpp
```

## Panduan menu

| No. | Menu            | Fungsi utama                                             |
| :-: | :-------------- | :------------------------------------------------------- |
| `1` | Order servis    | Buat WO; daftar kendaraan jika plat belum ada.           |
| `2` | Check servis    | Cari WO menurut nomor atau servis `PROSES` menurut plat. |
| `3` | Complete servis | Selesaikan WO dan tampilkan tagihan.                     |
| `4` | Riwayat servis  | Lihat servis dan total biaya kendaraan.                  |
| `5` | Daftar master   | Lihat kendaraan dan mekanik.                             |
| `6` | Edit & hapus    | Kelola kendaraan, mekanik, dan WO terkait.               |
| `7` | Info & reminder | Lihat data bengkel dan pengingat servis berkala.         |
| `8` | Statistik       | Ringkasan, pendapatan mekanik, dan statistik bulanan.    |
| `9` | Inspeksi BST    | Traversal dan informasi struktur BST.                    |
| `0` | Exit            | Keluar dan bebaskan data dalam memori.                   |

Setelah program berjalan, ketik nomor menu lalu tekan **Enter**. Pada submenu, pilih `0` untuk kembali; pilih `0` di menu utama untuk keluar. Sebagai contoh, pilih `2`, ketik nomor WO yang muncul di daftar atau plat kendaraan, lalu tekan **Enter** untuk melihat status servis. Aplikasi mengisi data contoh secara otomatis saat dimulai, sehingga daftar dan beberapa WO sudah tersedia.

### Aturan input dan perhitungan

- Jenis servis dan spesialisasi mekanik: `MESIN`, `BODY`, atau `KELISTRIKAN` (masukan diubah menjadi huruf kapital). Plat dan ID mekanik juga dinormalisasi menjadi kapital pada alur masukan.
- Tanggal berformat `YYYY-MM-DD`, harus merupakan tanggal kalender valid, dan tahun minimal 1900. Contoh: `2026-12-01`.
- Biaya jasa dan suku cadang pada pembuatan/pengubahan WO harus bilangan bulat **lebih dari 0** dan tidak melebihi batas `int`. Total biaya adalah penjumlahan kedua biaya.
- Nomor WO berikutnya adalah satu lebih besar daripada nomor terbesar di list servis, mulai dari `1001`. Jika nomor terbesar mencapai batas `int`, WO baru tidak dibuat.
- Mekanik dipilih berdasarkan spesialisasi, jumlah WO `PROSES` paling sedikit, lalu jumlah seluruh servis paling sedikit jika seri.
- Statistik pendapatan realisasi hanya menghitung WO `SELESAI`; WO `PROSES` dihitung sebagai potensi. Statistik bulanan meminta tahun tertentu atau `0` untuk semua tahun.
- Pengingat servis berkala memakai servis **selesai terakhir menurut urutan list**, interval enam bulan, dan tanggal acuan yang dimasukkan pengguna.

## Batasan yang perlu diketahui

- Semua data berada di memori. Perubahan tidak bertahan setelah program ditutup; data contoh dimuat ulang saat berikutnya dijalankan.
- Tabel berbasis array statis membatasi satu tabel hingga `10` kolom dan `200` baris. Laporan yang melebihi kapasitas baris dapat terpotong.
- BST biasa tidak melakukan penyeimbangan otomatis; kinerja pencarian dapat menurun jika nomor WO dimasukkan berurutan.
- Fungsi list tingkat rendah `deleteServisByKendaraan` tidak menyinkronkan indeks BST. Untuk penghapusan lewat aplikasi, gunakan menu `6`, yang mengelola kedua struktur.
- `insertAfterServis` dideklarasikan di header, tetapi belum diimplementasikan; jangan memanggilnya sebelum implementasinya tersedia.
