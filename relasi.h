#ifndef RELASI_H
#define RELASI_H
#include "parent.h"
#include "child.h"

struct ElmRelasi {
    int jumlah;
    string satuan;
    adrBahan child;
    adrRelasi next;
};

adrRelasi newElmRelasi(int jumlah, string satuan, adrBahan child);
void insertRelasi(ListResep &LR, ListBahan &LB, string namaResep,
                  string idBahan, int jumlah, string satuan);
void deleteRelasi(ListResep &LR, string namaResep, string idBahan);
adrRelasi findRelasi(adrResep R, string idBahan);
void findRelasiResepBahan(ListResep LR, string namaResep, string idBahan);
void editRelasi(ListResep &LR, ListBahan &LB, string namaResep, string idLama,
                string idBaru, int jumlah, string satuan);

void tampilBahanDariResep(ListResep LR, string namaResep);
void tampilRelasi(ListResep LR);
void tampilBahanBesertaResep(ListResep LR, ListBahan LB);
void tampilResepDariBahan(ListResep LR, ListBahan LB, string idBahan);

void hitungRelasiTiapResep(ListResep LR);
void hitungRelasiBahan(ListResep LR, ListBahan LB, string idBahan);
void hitungBahanTanpaRelasi(ListResep LR, ListBahan LB);

#endif
