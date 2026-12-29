#ifndef MHS_UKM_H_INCLUDED
#define MHS_UKM_H_INCLUDED

#include <iostream>
using namespace std;

typedef struct elmMahasiswa *adrMahasiswa;
typedef struct elmKomunitas *adrKomunitas;
typedef struct elmRelasi *adrRelasi;

struct Mahasiswa
{
    string nama;
    string nim;
    string prodi;
    int angkatan;
};

struct Komunitas
{
    string kode;
    string nama;
    string kategori;
};

struct Relasi
{
    string jabatan;
    int poin_keaktifan;
};

struct elmMahasiswa
{
    Mahasiswa info;
    adrMahasiswa next;
    adrMahasiswa prev;
    adrRelasi firstRelasi;
};

struct elmKomunitas
{
    Komunitas info;
    adrKomunitas next;
    adrKomunitas prev;
};

struct elmRelasi
{
    Relasi info;
    adrRelasi next;
    adrRelasi prev;
    adrKomunitas komunitas;
};


struct listMahasiswa
{
    adrMahasiswa first;
    adrMahasiswa last;
};

struct listKomunitas
{
    adrKomunitas first;
    adrKomunitas last;
};

// FUNGSIONALITAS UMUM
void createListMahasiswa(listMahasiswa &l);
void createListKomunitas(listKomunitas &l);
adrMahasiswa createElmMahasiswa(string nama, string nim, string prodi, int angkatan);
adrKomunitas createElmKomunitas(string nama,string kode, string kategori);
adrRelasi createElmRelasi(string jabatan,int poin);

bool isEmptyMahasiswa(listMahasiswa l);
bool isEmptyKomunitas(listKomunitas p);
bool isEmptyRelasi(adrMahasiswa p);

void addMahasiswa(listMahasiswa &l,adrMahasiswa p);
void addKomunitas(listKomunitas &p, adrKomunitas q);
void addRelasi(adrMahasiswa &p, adrRelasi q, adrKomunitas o);

adrMahasiswa searchMahasiswa(listMahasiswa l,string nim);
adrKomunitas searchKomunitas(listKomunitas l,string nama);
void displayList(listMahasiswa l);
void deleteRelasi(adrMahasiswa &p, adrKomunitas o);
void deleteMahasiswa(listMahasiswa &l, string nim);
void deleteKomunitas(listKomunitas &k, listMahasiswa &l, string nama);

void countChildFromParent(listMahasiswa l, listKomunitas k);
void countParentFromChild(listMahasiswa l, listKomunitas k);



// FUNGSIONALITAS KHUSUS
void komunitasAnggotaTerbanyak(listKomunitas k, listMahasiswa l);
int countKomunitas(adrMahasiswa p);
bool isSudahBergabung(adrMahasiswa p, adrKomunitas o);
bool cekBatasKomunitas(adrMahasiswa p, adrKomunitas o);

typedef struct elmBST *adrBST;

struct elmBST {
    adrMahasiswa mahasiswa;
    int totalPoin;
    adrBST left;
    adrBST right;
};

int hitungTotalPoin(adrMahasiswa p);
adrBST createElmBST(adrMahasiswa p, int total);
void insertBST(adrBST &root, adrBST p);
void tampilkan5Mahasiswa(adrBST root, int &jumlah);



#endif

// adrKomunitas searchKomunitas(adrMahasiswa p,string kode);
// void addKomunitasToAllMahasiswa(listMahasiswa l,string nama, string kode);
// void removeKomunitasFromAllMahasiswa(listMahasiswa l,string kode);
// int countKomunitas(adrMahasiswa p);
// adrMahasiswa getTopMahasiswa(listMahasiswa l);

