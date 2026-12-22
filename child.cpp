#include "child.h"
#include "relasi.h"

void createListBahan(ListBahan &LB) { LB.first = NULL; }

adrBahan newElmBahan(Bahan x) {
    adrBahan p = new ElmBahan;
    p->info = x;
    p->next = NULL;
    return p;
}

adrBahan findBahan(ListBahan LB, string idBahan) {
    adrBahan p = LB.first;
    while (p != NULL) {
        if (sama(p->info.idBahan, idBahan)) return p;
        p = p->next;
    }
    return NULL;
}

void insertBahan(ListBahan &LB, Bahan x) {
    if (findBahan(LB, x.idBahan) != NULL) {
        cout << "Bahan dengan ID " << x.idBahan << " sudah ada (ID harus unik)." << endl;
        return;
    }
    adrBahan p = newElmBahan(x);
    if (LB.first == NULL) {
        LB.first = p;
    } else {
        adrBahan q = LB.first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
    cout << "Bahan " << x.idBahan << " (" << x.namaBahan << ") berhasil ditambahkan." << endl;
}

void deleteBahan(ListResep &LR, ListBahan &LB, string idBahan) {
    adrBahan b = LB.first, precB = NULL;
    while (b != NULL && !sama(b->info.idBahan, idBahan)) {
        precB = b;
        b = b->next;
    }
    if (b == NULL) { cout << "Bahan tidak ditemukan." << endl; return; }

    adrResep R = LR.first;
    while (R != NULL) {
        adrRelasi q = R->firstRelasi, prec = NULL;
        while (q != NULL && q->child != b) {
            prec = q;
            q = q->next;
        }
        if (q != NULL) {
            if (prec == NULL) R->firstRelasi = q->next;
            else prec->next = q->next;
            delete q;
        }
        R = R->next;
    }

    if (precB == NULL) LB.first = b->next;
    else precB->next = b->next;
    delete b;
    cout << "Bahan berhasil dihapus beserta semua relasinya." << endl;
}

void tampilBahan(ListBahan LB) {
    if (LB.first == NULL) { cout << "List bahan kosong." << endl; return; }
    adrBahan p = LB.first;
    while (p != NULL) {
        cout << p->info.idBahan << " | " << p->info.namaBahan
             << " | Rp" << p->info.harga << endl;
        p = p->next;
    }
}
