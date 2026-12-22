#ifndef PARENT_H
#define PARENT_H
#include "utilitas.h"

struct Resep {
    string nama;
    string kategori;
    int waktuMasak;
};

typedef struct ElmResep *adrResep;
typedef struct ElmRelasi *adrRelasi;   // isi struct ada di relasi.h

struct ElmResep {
    Resep info;
    adrRelasi firstRelasi;
    adrResep next;
};

struct ListResep { adrResep first; };

void createListResep(ListResep &LR);
adrResep newElmResep(Resep x);
void insertResep(ListResep &LR, Resep x);
void deleteResep(ListResep &LR, string namaResep);
adrResep findResep(ListResep LR, string nama);
void tampilResep(ListResep LR);

#endif
