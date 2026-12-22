#include "parent.h"
#include "relasi.h"

void createListResep(ListResep &LR) { LR.first = NULL; }

adrResep newElmResep(Resep x) {
    adrResep p = new ElmResep;
    p->info = x;
    p->firstRelasi = NULL;
    p->next = NULL;
    return p;
}

adrResep findResep(ListResep LR, string nama) {
    adrResep p = LR.first;
    while (p != NULL) {
        if (sama(p->info.nama, nama)) return p;
        p = p->next;
    }
    return NULL;
}

void insertResep(ListResep &LR, Resep x) {
    if (findResep(LR, x.nama) != NULL) {
        cout << "Resep \"" << x.nama << "\" sudah ada (nama harus unik)." << endl;
        return;
    }
    adrResep p = newElmResep(x);
    if (LR.first == NULL) {
        LR.first = p;
    } else {
        adrResep q = LR.first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
    cout << "Resep \"" << x.nama << "\" berhasil ditambahkan." << endl;
}

void deleteResep(ListResep &LR, string namaResep) {
    adrResep p = LR.first, prec = NULL;
    while (p != NULL && !sama(p->info.nama, namaResep)) {
        prec = p;
        p = p->next;
    }
    if (p == NULL) { cout << "Resep tidak ditemukan." << endl; return; }

    while (p->firstRelasi != NULL) {
        adrRelasi q = p->firstRelasi;
        p->firstRelasi = q->next;
        delete q;
    }

    if (prec == NULL) LR.first = p->next;
    else prec->next = p->next;
    delete p;
    cout << "Resep berhasil dihapus beserta relasinya." << endl;
}

void tampilResep(ListResep LR) {
    if (LR.first == NULL) { cout << "List resep kosong." << endl; return; }
    adrResep p = LR.first;
    int no = 1;
    while (p != NULL) {
        cout << no++ << ". " << p->info.nama << " | " << p->info.kategori
             << " | " << p->info.waktuMasak << " menit" << endl;
        p = p->next;
    }
}
