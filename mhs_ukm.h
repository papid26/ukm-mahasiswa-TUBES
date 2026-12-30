#ifndef MHS_UKM_H_INCLUDED
#define MHS_UKM_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

typedef struct elmMahasiswa *adrMahasiswa;
typedef struct elmKomunitas *adrKomunitas;
typedef struct elmRelasi *adrRelasi;
typedef struct elmBST *adrBST;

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

struct elmBST
{
    adrMahasiswa mahasiswa;
    int totalPoin;
    adrBST left;
    adrBST right;
};

// FUNGSIONALITAS UMUM MLL

// I.S. Sembarang.
// F.S. Terbentuk listMahasiswa kosong dengan first dan last bernilai nullptr.
void createListMahasiswa(listMahasiswa &l);

// I.S. Sembarang.
// F.S. Terbentuk listKomunitas kosong dengan first dan last bernilai nullptr.
void createListKomunitas(listKomunitas &l);

// I.S. Terdefinisi data nama, nim, prodi, dan angkatan.
// F.S. Mengembalikan alamat elemen Mahasiswa baru dengan next, prev, dan firstRelasi bernilai nullptr.
adrMahasiswa createElmMahasiswa(string nama, string nim, string prodi, int angkatan);

// I.S. Terdefinisi data nama, kode, dan kategori komunitas.
// F.S. Mengembalikan alamat elemen Komunitas baru dengan next dan prev bernilai nullptr.
adrKomunitas createElmKomunitas(string nama, string kode, string kategori);

// I.S. Terdefinisi data jabatan dan poin keaktifan.
// F.S. Mengembalikan alamat elemen Relasi baru dengan next, prev, dan komunitas bernilai nullptr.
adrRelasi createElmRelasi(string jabatan, int poin);

// I.S. Terdefinisi listMahasiswa l.
// F.S. Mengembalikan true jika l kosong, false jika tidak kosong.
bool isEmptyMahasiswa(listMahasiswa l);

// I.S. Terdefinisi listKomunitas k.
// F.S. Mengembalikan true jika k kosong, false jika tidak kosong.
bool isEmptyKomunitas(listKomunitas k);

// I.S. Terdefinisi adrMahasiswa p yang tidak nullptr.
// F.S. Mengembalikan true jika p tidak memiliki relasi, false jika memiliki relasi.
bool isEmptyRelasi(adrMahasiswa p);

// I.S. Terdefinisi listMahasiswa l dan elemen p.
// F.S. Elemen p ditambahkan di akhir listMahasiswa l (insert last).
void addMahasiswa(listMahasiswa &l, adrMahasiswa p);

// I.S. Terdefinisi listKomunitas k dan elemen q.
// F.S. Elemen q ditambahkan di awal listKomunitas k (insert first).
void addKomunitas(listKomunitas &k, adrKomunitas q);

// I.S. Terdefinisi elemen mahasiswa p, relasi q, dan komunitas o.
// F.S. Relasi q menunjuk ke komunitas o dan ditambahkan di akhir list relasi milik p (insert last).
void addRelasi(adrMahasiswa &p, adrRelasi q, adrKomunitas o);

// I.S. Terdefinisi listMahasiswa l dan nim yang dicari.
// F.S. Mengembalikan alamat elemen Mahasiswa dengan NIM sesuai jika ditemukan, atau nullptr jika tidak ditemukan.
adrMahasiswa searchMahasiswa(listMahasiswa l, string nim);

// I.S. Terdefinisi listKomunitas k dan nama komunitas yang dicari.
// F.S. Mengembalikan alamat elemen Komunitas dengan nama sesuai jika ditemukan, atau nullptr jika tidak ditemukan.
adrKomunitas searchKomunitas(listKomunitas k, string nama);

// I.S. Terdefinisi listMahasiswa l.
// F.S. Menampilkan seluruh mahasiswa (parent) beserta daftar komunitas (child) yang diikutinya.
void displayList(listMahasiswa l);

// I.S. Terdefinisi listKomunitas k dan listMahasiswa l.
// F.S. Menampilkan seluruh komunitas (child) beserta daftar mahasiswa (parent) anggotanya.
void displayKomunitasWithMahasiswa(listKomunitas k, listMahasiswa l);

// I.S. Terdefinisi elemen mahasiswa p dan komunitas o.
// F.S. Relasi antara p dan o dihapus dari list relasi milik p dan memorinya dibebaskan.
void deleteRelasi(adrMahasiswa &p, adrKomunitas o);

// I.S. Terdefinisi listMahasiswa l dan nim mahasiswa yang akan dihapus.
// F.S. Elemen mahasiswa beserta seluruh relasinya dihapus dari l dan memorinya dibebaskan.
void deleteMahasiswa(listMahasiswa &l, string nim);

// I.S. Terdefinisi listKomunitas k, listMahasiswa l, dan nama komunitas yang akan dihapus.
// F.S. Seluruh relasi yang mengarah ke komunitas tersebut dan elemen komunitasnya dihapus.
void deleteKomunitas(listKomunitas &k, listMahasiswa &l, string nama);

// I.S. Terdefinisi listMahasiswa l dan nim mahasiswa.
// F.S. Menampilkan jumlah komunitas yang diikuti mahasiswa tersebut (atau pesan jika tidak ditemukan).
void countChildFromParent(listMahasiswa l, string nim);

// I.S. Terdefinisi listKomunitas k, listMahasiswa l, dan nama komunitas.
// F.S. Menampilkan jumlah mahasiswa yang tergabung pada komunitas tersebut.
void countParentFromChild(listKomunitas k, listMahasiswa l, string nama_k);

// FUNGSIONALITAS UMUM BST

// I.S. Terdefinisi adrMahasiswa p dan total poin keaktifan.
// F.S. Mengembalikan alamat node BST baru dengan key totalPoin.
adrBST createElmBST(adrMahasiswa p, int total);

// I.S. Terdefinisi akar BST root dan node baru p.
// F.S. Node p disisipkan ke dalam BST berdasarkan key totalPoin.
void insertBST(adrBST &root, adrBST p);

// I.S. Terdefinisi akar BST root dan nilai key totalPoin yang dicari.
// F.S. Mengembalikan alamat node BST dengan key sesuai jika ditemukan, atau nullptr jika tidak ditemukan.
adrBST searchBST(adrBST root, int key);

// I.S. Terdefinisi akar BST root dan key totalPoin yang akan dihapus.
// F.S. Node dengan key tersebut dihapus dari BST (menangani kasus daun, 1 anak, dan 2 anak).
void deleteNodeBST(adrBST &root, int key);

// I.S. Terdefinisi akar BST root, pointer mahasiswa mhs, dan total poin lama.
// F.S. Node BST milik mhs dengan key oldTotalPoin dihapus dari BST jika ada.
void deleteMahasiswaBST(adrBST &root, adrMahasiswa mhs, int oldTotalPoin);

// I.S. Terdefinisi akar BST root, listMahasiswa l.
// F.S. Seluruh node BST dibersihkan lalu dibangun ulang sesuai total poin terbaru setiap mahasiswa di l.
void rebuildBST(adrBST &root, listMahasiswa l);

// I.S. Terdefinisi akar BST root.
// F.S. Seluruh node dalam BST dibebaskan dan root bernilai nullptr.
void clearBST(adrBST &root);

// I.S. Terdefinisi akar BST root.
// F.S. Menampilkan node dengan total poin minimum pada BST.
void getMinValueBST(adrBST root);

// I.S. Terdefinisi akar BST root.
// F.S. Menampilkan node dengan total poin maksimum pada BST.
void getMaxValueBST(adrBST root);

// I.S. Terdefinisi akar BST root.
// F.S. Mengembalikan jumlah total node pada BST.
int countNodeBST(adrBST root);

// I.S. Terdefinisi akar BST root.
// F.S. Mengembalikan tinggi pohon BST (-1 jika kosong).
int heightTreeBST(adrBST root);

// I.S. Terdefinisi akar BST root.
// F.S. Menampilkan isi BST secara traversal in-order (ascending totalPoin).
void inOrderBST(adrBST root);

// I.S. Terdefinisi akar BST root.
// F.S. Menampilkan isi BST secara traversal pre-order.
void preOrderBST(adrBST root);

// I.S. Terdefinisi akar BST root.
// F.S. Menampilkan isi BST secara traversal post-order.
void postOrderBST(adrBST root);

// FUNGSIONALITAS KHUSUS TOPIK 9

// I.S. Terdefinisi mahasiswa p.
// F.S. Mengembalikan jumlah total poin keaktifan dari seluruh relasi milik p.
int hitungTotalPoin(adrMahasiswa p);

// I.S. Terdefinisi listMahasiswa l, listKomunitas k, root BST, nim, namaKomunitas, dan tambahanPoin.
// F.S. Poin keaktifan mahasiswa di komunitas tersebut bertambah dan node BST mahasiswa diperbarui.
void tambahPoinKeaktifan(listMahasiswa &l, listKomunitas k, adrBST &root, string nim, string namaKomunitas, int tambahanPoin);

// I.S. Terdefinisi akar BST root dan penghitung jumlah = 0.
// F.S. Menampilkan maksimal 5 mahasiswa paling aktif secara menurun berdasarkan total poin.
void tampilkan5Mahasiswa(adrBST root, int &jumlah);

// I.S. Terdefinisi listKomunitas k dan listMahasiswa l.
// F.S. Menampilkan jumlah anggota setiap komunitas dan komunitas dengan anggota terbanyak per kategori.
void komunitasAnggotaTerbanyak(listKomunitas k, listMahasiswa l);

// I.S. Terdefinisi elemen mahasiswa p.
// F.S. Mengembalikan jumlah komunitas yang sedang diikuti mahasiswa p.
int countKomunitas(adrMahasiswa p);

// I.S. Terdefinisi elemen mahasiswa p dan komunitas o.
// F.S. Mengembalikan true jika p sudah berelasi dengan o, false jika belum.
bool isSudahBergabung(adrMahasiswa p, adrKomunitas o);

// I.S. Terdefinisi elemen mahasiswa p dan komunitas o.
// F.S. Mengembalikan true jika p belum tergabung di o dan jumlah komunitasnya < 3, false jika tidak memenuhi.
bool cekBatasKomunitas(adrMahasiswa p, adrKomunitas o);

// FUNGSIONALITAS OPSIONAL

// I.S. Terdefinisi listKomunitas k, listMahasiswa l, dan nim mahasiswa target.
// F.S. Menampilkan rekomendasi komunitas yang belum diikuti target berdasarkan banyaknya mahasiswa seprodi yang bergabung.
void rekomendasiKomunitasSeprodi(listKomunitas k, listMahasiswa l, string nim);

// I.S. Terdefinisi listKomunitas k, listMahasiswa l, dan nama komunitas target.
// F.S. Menentukan anggota dengan poin keaktifan tertinggi di komunitas tersebut dan menetapkannya sebagai ketua.
void tentukanKetuaKomunitas(listKomunitas k, listMahasiswa l, string namaKomunitas);

// I.S. Terdefinisi listMahasiswa l.
// F.S. Menampilkan rekap jumlah mahasiswa, total poin, rata-rata poin, dan mahasiswa teraktif per angkatan.
void rekapKeaktifanPerAngkatan(listMahasiswa l);

#endif
