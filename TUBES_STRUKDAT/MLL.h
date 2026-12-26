#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

typedef struct elemenMobil *adrMobil;
typedef struct elemenModel *adrModel;

struct Mobil {
    string merk;
    string negara;
    int jumlahStok;
};

struct Model {
    string namaModel;
    long long harga;
    string type;
    int kapasitas;
    int tahun;
};

struct elemenModel {
    Model info;
    adrModel next;
    adrModel prev;
};

struct elemenMobil {
    Mobil info;
    adrMobil next;
    adrMobil prev;
    adrModel firstModel;
};

struct ListMobil {
    adrMobil first;
    adrMobil last;
};

void createListMobil(ListMobil &L);
bool isEmptyMobil(ListMobil L);
adrMobil createElementMobil(string merk, string negara);
void insertParent(ListMobil &L, adrMobil p);
adrMobil findParent(ListMobil L, string merk);
void deleteParent(ListMobil &L, string merk);
void printParent(ListMobil L);

bool isEmptyModel(adrMobil p);
adrModel createElementModel(string namaModel, long long harga, string type, int kapasitas, int tahun);
void insertChild(adrMobil p, adrModel q);
adrModel findChild(adrMobil p, string namaModel);
void deleteChild(adrMobil p, string namaModel);

void printMobilInfo(adrMobil p);
void printModelInfo(adrModel q);
void printChildByParent(adrMobil p);
void printAll(ListMobil L);

void searchChildByHarga(adrMobil p, long long hargaMin, long long hargaMax);
void searchChildByType(adrMobil p, string type);
void searchChildByKapasitas(adrMobil p, int kapasitas);
void searchChildByTahun(adrMobil p, int tahun);

#endif // MLL_H_INCLUDED
