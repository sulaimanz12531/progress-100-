#ifndef CHILD_H
#define CHILD_H
#include "utilitas.h"
#include "parent.h"

struct Bahan {
    string idBahan;
    string namaBahan;
    int harga;
};

typedef struct ElmBahan *adrBahan;

struct ElmBahan {
    Bahan info;
    adrBahan next;
};

struct ListBahan { adrBahan first; };

void createListBahan(ListBahan &LB);
adrBahan newElmBahan(Bahan x);
void insertBahan(ListBahan &LB, Bahan x);
void deleteBahan(ListResep &LR, ListBahan &LB, string idBahan);
adrBahan findBahan(ListBahan LB, string idBahan);
void tampilBahan(ListBahan LB);

#endif
