#include "MLL.h"
#include <cstdlib>
#include <sstream>

string bacaTeks(string pesan) {
    string s;
    do {
        cout << pesan;
        if (!getline(cin, s)) exit(0);
    } while (s.empty());
    return s;
}

long long bacaAngka(string pesan) {
    while (true) {
        stringstream ss(bacaTeks(pesan));
        long long x;
        char sisa;
        if (ss >> x && !(ss >> sisa)) return x;
        cout << "Input harus berupa angka (tanpa titik/koma)!" << endl;
    }
}

string bacaType() {
    while (true) {
        string t = bacaTeks("Masukkan type (Sedan/Biasa): ");
        if (t == "Sedan" || t == "Biasa") return t;
        cout << "Type hanya boleh Sedan atau Biasa!" << endl;
    }
}

adrMobil pilihMerk(ListMobil L) {
    string merk = bacaTeks("Masukkan merk mobil: ");
    adrMobil p = findParent(L, merk);
    if (p == nullptr) {
        cout << "Mobil " << merk << " tidak ditemukan!" << endl;
    }
    return p;
}

void tampilMenu() {
    cout << "TAMPILAN" << endl;
    cout << "===================================" << endl;
    cout << "1. Tampilkan Semua Mobil" << endl;
    cout << "2. Tampilkan Semua Mobil berdasarkan Merk" << endl;
    cout << "3. Tampilkan Mobil berdasarkan Harga" << endl;
    cout << "4. Tampilkan Mobil berdasarkan Type (Sedan / Biasa)" << endl;
    cout << "5. Tampilkan Mobil berdasarkan Kapasitas" << endl;
    cout << "6. Tampilkan Semua Mobil berdasarkan Tahun" << endl;
    cout << "-----------------------------------" << endl;
    cout << "7. Tambah Mobil (Parent)" << endl;
    cout << "8. Tambah Model (Child)" << endl;
    cout << "0. Keluar" << endl;
    cout << "===================================" << endl;
}

void tambahMobil(ListMobil &L) {
    string merk = bacaTeks("Masukkan merk mobil: ");
    if (findParent(L, merk) != nullptr) {
        cout << "Merk " << merk << " sudah ada!" << endl;
        return;
    }

    string negara = bacaTeks("Masukkan negara asal: ");
    insertParent(L, createElementMobil(merk, negara));
    cout << "Mobil " << merk << " berhasil ditambahkan." << endl;
}

void tambahModel(ListMobil &L) {
    if (isEmptyMobil(L)) {
        cout << "Data mobil kosong, tambahkan mobil terlebih dahulu." << endl;
        return;
    }

    adrMobil p = pilihMerk(L);
    if (p == nullptr) return;

    string namaModel = bacaTeks("Masukkan nama model: ");
    long long harga = bacaAngka("Masukkan harga: ");
    string type = bacaType();
    int kapasitas = bacaAngka("Masukkan kapasitas: ");
    int tahun = bacaAngka("Masukkan tahun: ");

    insertChild(p, createElementModel(namaModel, harga, type, kapasitas, tahun));
    cout << "Model " << namaModel << " berhasil ditambahkan. Jumlah stok "
         << p->info.merk << ": " << p->info.jumlahStok << endl;
}

void tampilkanData(ListMobil L, int pilihan) {
    if (pilihan == 1) {
        printAll(L);
        return;
    }

    adrMobil p = pilihMerk(L);
    if (p == nullptr) return;

    switch (pilihan) {
        case 2:
            printChildByParent(p);
            break;
        case 3: {
            long long hargaMin = bacaAngka("Masukkan harga minimum: ");
            long long hargaMax = bacaAngka("Masukkan harga maksimum: ");
            searchChildByHarga(p, hargaMin, hargaMax);
            break;
        }
        case 4:
            searchChildByType(p, bacaType());
            break;
        case 5:
            searchChildByKapasitas(p, bacaAngka("Masukkan kapasitas: "));
            break;
        case 6:
            searchChildByTahun(p, bacaAngka("Masukkan tahun: "));
            break;
    }
}

int main() {
    ListMobil L;
    createListMobil(L);

    int pilihan;
    do {
        tampilMenu();
        pilihan = bacaAngka("Pilihan : ");
        cout << endl;

        if (pilihan >= 1 && pilihan <= 6) {
            tampilkanData(L, pilihan);
        } else if (pilihan == 7) {
            tambahMobil(L);
        } else if (pilihan == 8) {
            tambahModel(L);
        } else if (pilihan != 0) {
            cout << "Pilihan tidak tersedia!" << endl;
        }
        cout << endl;
    } while (pilihan != 0);

    cout << "Program selesai." << endl;
    return 0;
}
