#include "MLL.h"

void createListMobil(ListMobil &L) {
    L.first = nullptr;
    L.last = nullptr;
}

bool isEmptyMobil(ListMobil L) {
    return (L.first == nullptr && L.last == nullptr);
}

adrMobil createElementMobil(string merk, string negara) {
    adrMobil p = new elemenMobil;
    p->info.merk = merk;
    p->info.negara = negara;
    p->info.jumlahStok = 0;
    p->next = nullptr;
    p->prev = nullptr;
    p->firstModel = nullptr;
    return p;
}

void insertParent(ListMobil &L, adrMobil p) {
    if (p == nullptr) return;

    if (isEmptyMobil(L)) {
        L.first = p;
        L.last = p;
    } else {
        L.last->next = p;
        p->prev = L.last;
        L.last = p;
    }
}

adrMobil findParent(ListMobil L, string merk) {
    adrMobil p = L.first;
    while (p != nullptr) {
        if (p->info.merk == merk) return p;
        p = p->next;
    }
    return nullptr;
}

void deleteParent(ListMobil &L, string merk) {
    adrMobil target = findParent(L, merk);
    if (target == nullptr) {
        cout << "Mobil " << merk << " tidak ditemukan!" << endl;
        return;
    }

    adrModel c = target->firstModel;
    while (c != nullptr) {
        adrModel temp = c;
        c = c->next;
        delete temp;
    }
    target->firstModel = nullptr;

    if (target == L.first && target == L.last) {
        L.first = nullptr;
        L.last = nullptr;
    } else if (target == L.first) {
        L.first = target->next;
        L.first->prev = nullptr;
    } else if (target == L.last) {
        L.last = target->prev;
        L.last->next = nullptr;
    } else {
        target->prev->next = target->next;
        target->next->prev = target->prev;
    }

    delete target;
    cout << "Mobil " << merk << " berhasil dihapus." << endl;
}

void printParent(ListMobil L) {
    adrMobil p = L.first;
    while (p != nullptr) {
        printMobilInfo(p);
        p = p->next;
    }
}

bool isEmptyModel(adrMobil p) {
    if (p == nullptr) return true;
    return (p->firstModel == nullptr);
}

adrModel createElementModel(string namaModel, long long harga, string type, int kapasitas, int tahun) {
    adrModel q = new elemenModel;
    q->info.namaModel = namaModel;
    q->info.harga = harga;
    q->info.type = type;
    q->info.kapasitas = kapasitas;
    q->info.tahun = tahun;
    q->next = nullptr;
    q->prev = nullptr;
    return q;
}

void insertChild(adrMobil p, adrModel q) {
    if (p == nullptr || q == nullptr) return;

    if (p->firstModel == nullptr) {
        p->firstModel = q;
    } else if (q->info.tahun < p->firstModel->info.tahun) {
        q->next = p->firstModel;
        p->firstModel->prev = q;
        p->firstModel = q;
    } else {
        adrModel prec = p->firstModel;
        while (prec->next != nullptr && prec->next->info.tahun <= q->info.tahun) {
            prec = prec->next;
        }
        q->next = prec->next;
        q->prev = prec;
        if (prec->next != nullptr) {
            prec->next->prev = q;
        }
        prec->next = q;
    }
    p->info.jumlahStok++;
}

adrModel findChild(adrMobil p, string namaModel) {
    if (p == nullptr) return nullptr;

    adrModel q = p->firstModel;
    while (q != nullptr) {
        if (q->info.namaModel == namaModel) return q;
        q = q->next;
    }
    return nullptr;
}

void deleteChild(adrMobil p, string namaModel) {
    if (p == nullptr || p->firstModel == nullptr) {
        cout << "Tidak ada model pada mobil tersebut." << endl;
        return;
    }

    adrModel target = findChild(p, namaModel);
    if (target == nullptr) {
        cout << "Model " << namaModel << " tidak ditemukan!" << endl;
        return;
    }

    if (target == p->firstModel) {
        p->firstModel = target->next;
    } else {
        target->prev->next = target->next;
    }
    if (target->next != nullptr) {
        target->next->prev = target->prev;
    }

    delete target;
    p->info.jumlahStok--;
    cout << "Model " << namaModel << " berhasil dihapus." << endl;
}

void printMobilInfo(adrMobil p) {
    cout << "Merk: " << p->info.merk
         << " | Negara: " << p->info.negara
         << " | Jumlah Stok: " << p->info.jumlahStok << endl;
}

void printModelInfo(adrModel q) {
    cout << "  - " << q->info.namaModel
         << " | Harga: " << q->info.harga
         << " | Type: " << q->info.type
         << " | Kapasitas: " << q->info.kapasitas
         << " | Tahun: " << q->info.tahun << endl;
}

void printChildByParent(adrMobil p) {
    if (p == nullptr) {
        cout << "Mobil tidak ditemukan." << endl;
        return;
    }

    printMobilInfo(p);
    if (isEmptyModel(p)) {
        cout << "  (kosong)" << endl;
    }

    adrModel q = p->firstModel;
    while (q != nullptr) {
        printModelInfo(q);
        q = q->next;
    }
}

void printAll(ListMobil L) {
    if (isEmptyMobil(L)) {
        cout << "Data mobil kosong." << endl;
        return;
    }

    adrMobil p = L.first;
    while (p != nullptr) {
        printChildByParent(p);
        cout << endl;
        p = p->next;
    }
}

void searchChildByHarga(adrMobil p, long long hargaMin, long long hargaMax) {
    if (p == nullptr) return;

    cout << "Model " << p->info.merk << " dengan harga " << hargaMin << " - " << hargaMax << ":" << endl;
    bool ada = false;
    for (adrModel q = p->firstModel; q != nullptr; q = q->next) {
        if (q->info.harga >= hargaMin && q->info.harga <= hargaMax) {
            printModelInfo(q);
            ada = true;
        }
    }
    if (!ada) cout << "  (tidak ada)" << endl;
}

void searchChildByType(adrMobil p, string type) {
    if (p == nullptr) return;

    cout << "Model " << p->info.merk << " dengan type " << type << ":" << endl;
    bool ada = false;
    for (adrModel q = p->firstModel; q != nullptr; q = q->next) {
        if (q->info.type == type) {
            printModelInfo(q);
            ada = true;
        }
    }
    if (!ada) cout << "  (tidak ada)" << endl;
}

void searchChildByKapasitas(adrMobil p, int kapasitas) {
    if (p == nullptr) return;

    cout << "Model " << p->info.merk << " dengan kapasitas " << kapasitas << ":" << endl;
    bool ada = false;
    for (adrModel q = p->firstModel; q != nullptr; q = q->next) {
        if (q->info.kapasitas == kapasitas) {
            printModelInfo(q);
            ada = true;
        }
    }
    if (!ada) cout << "  (tidak ada)" << endl;
}

void searchChildByTahun(adrMobil p, int tahun) {
    if (p == nullptr) return;

    cout << "Model " << p->info.merk << " tahun " << tahun << ":" << endl;
    bool ada = false;
    for (adrModel q = p->firstModel; q != nullptr; q = q->next) {
        if (q->info.tahun == tahun) {
            printModelInfo(q);
            ada = true;
        }
    }
    if (!ada) cout << "  (tidak ada)" << endl;
}
