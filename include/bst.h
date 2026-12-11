// include/bst.h
#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED

#include "mll.h"

// Alamat simpul BST yang menunjuk ke satu work order.
typedef struct elmWorkOrder *adrWorkOrder;

/* Simpul BST: workOrderNumber adalah kunci unik, service menunjuk data servis
   (tidak dimiliki BST), left/right menunjuk anak berkunci lebih kecil/besar.
   IS: Anggota simpul belum diinisialisasi saat alokasi mentah.
   FS: Setelah allocateWorkOrder, kunci dan service terisi, kedua anak kosong. */
struct elmWorkOrder {
    int workOrderNumber;
    adrServis service;
    adrWorkOrder left;
    adrWorkOrder right;
};

/* Akar indeks work order; nullptr menandakan pohon kosong.
   IS: root belum tentu terinisialisasi.
   FS: Setelah createBST, root == nullptr. */
struct BSTWorkOrder {
    adrWorkOrder root;
};

adrWorkOrder allocateWorkOrder(int workOrderNumber, adrServis service);
/* IS: service menunjuk servis valid atau nullptr.
   FS: Mengembalikan simpul baru dengan anak nullptr, atau nullptr jika service nullptr. */

bool insertNodeWorkOrder(adrWorkOrder &root, int workOrderNumber, adrServis service);
/* IS: root adalah akar BST (boleh kosong), service menunjuk servis.
   FS: Kunci unik disisipkan dan true dikembalikan; kunci duplikat menghasilkan false. */
adrWorkOrder findNodeWorkOrder(int workOrderNumber, adrWorkOrder root);
/* IS: root adalah akar subtree BST (boleh kosong).
   FS: Mengembalikan simpul berkunci workOrderNumber atau nullptr; pohon tetap. */
adrWorkOrder deleteNodeWorkOrder(adrWorkOrder root, int workOrderNumber);
/* IS: root adalah akar subtree BST (boleh kosong).
   FS: Menghapus simpul berkunci workOrderNumber jika ada dan mengembalikan akar baru;
       data servis tidak dibebaskan. */

void createBST(BSTWorkOrder &tree);
/* IS: tree belum tentu terinisialisasi.
   FS: tree.root == nullptr. */
bool insertWorkOrder(BSTWorkOrder &tree, int workOrderNumber, adrServis service);
/* IS: tree adalah BST valid; service menunjuk servis.
   FS: Menambah kunci unik dan mengembalikan true; duplikat menghasilkan false. */
adrWorkOrder searchWorkOrder(BSTWorkOrder tree, int workOrderNumber);
/* IS: tree adalah BST valid (boleh kosong).
   FS: Mengembalikan simpul yang cocok atau nullptr; tree tetap. */
bool deleteWorkOrder(BSTWorkOrder &tree, int workOrderNumber);
/* IS: tree adalah BST valid (boleh kosong).
   FS: Menghapus kunci jika ada dan mengembalikan true; jika tidak ada false;
       data servis tidak dibebaskan. */

void inOrderWorkOrder(adrWorkOrder node);
/* IS: node akar subtree (boleh nullptr).
   FS: Kunci dicetak ke cout dari kecil ke besar; pohon tetap. */
void preOrderWorkOrder(adrWorkOrder node);
/* IS: node akar subtree (boleh nullptr).
   FS: Kunci dicetak ke cout dalam urutan akar-kiri-kanan; pohon tetap. */
void postOrderWorkOrder(adrWorkOrder node);
/* IS: node akar subtree (boleh nullptr).
   FS: Kunci dicetak ke cout dalam urutan kiri-kanan-akar; pohon tetap. */

adrWorkOrder findMinWorkOrder(adrWorkOrder node);
/* IS: node akar subtree (boleh nullptr).
   FS: Mengembalikan simpul berkunci terkecil atau nullptr; pohon tetap. */
adrWorkOrder findMaxWorkOrder(adrWorkOrder node);
/* IS: node akar subtree (boleh nullptr).
   FS: Mengembalikan simpul berkunci terbesar atau nullptr; pohon tetap. */
int heightBST(adrWorkOrder node);
/* IS: node akar subtree (boleh nullptr).
   FS: Mengembalikan tinggi dalam jumlah sisi; pohon kosong bernilai -1. */
int countNodesBST(adrWorkOrder node);
/* IS: node akar subtree (boleh nullptr).
   FS: Mengembalikan jumlah seluruh simpul subtree. */
int countLeafBST(adrWorkOrder node);
/* IS: node akar subtree (boleh nullptr).
   FS: Mengembalikan jumlah simpul daun subtree. */

#endif // BST_H_INCLUDED