#include "mhs_ukm.h"

void createListMahasiswa(listMahasiswa &l){
    l.first = nullptr;
    l.last = nullptr;
}


void createListKomunitas(listKomunitas &l) {
    l.first = nullptr;
    l.last = nullptr;
}
void createListKomunitas(listKomunitas &l){
    l.first = nullptr;
    l.last = nullptr;
}

bool isEmptyMahasiswa(listMahasiswa l){
    return l.first == nullptr && l.last == nullptr;
}

bool isEmptyKomunitas(listKomunitas k){
    return k.first == nullptr && k.last == nullptr;
}

bool isEmptyRelasi(adrMahasiswa p){
    return p->firstRelasi == nullptr;
}

adrMahasiswa createElmMahasiswa(string nama, string nim, string prodi, int angkatan){
    adrMahasiswa p = new elmMahasiswa;

    p->info.nama = nama;
    p->info.nim = nim;
    p->info.prodi = prodi;
    p->info.angkatan = angkatan;
    p->next = nullptr;
    p->prev = nullptr;

    p->firstRelasi = nullptr;

    return p;
}

adrKomunitas createElmKomunitas(string nama,string kode, string kategori){
    adrKomunitas p = new elmKomunitas;

    p->info.nama = nama;
    p->info.kode = kode;
    p->info.kategori = kategori;
    p->next = nullptr;
    p->prev = nullptr;


    return p;
}


adrRelasi createElmRelasi(string jabatan,int poin){
    adrRelasi p = new elmRelasi;

    p->info.jabatan = jabatan;
    p->info.poin_keaktifan = poin;
    p->next = nullptr;
    p->prev = nullptr;

    p->komunitas = nullptr;

    return p;
}



void addMahasiswa(listMahasiswa &l,adrMahasiswa p){
    if (isEmptyMahasiswa(l))
    {
        l.first = p;
        l.last = p;
    } else {
        p->prev = l.last;
        l.last->next = p;
        l.last = p;
    }
    
}

void addKomunitas(listKomunitas &l, adrKomunitas q){
   if (isEmptyKomunitas(l))
    {
        l.first = q;
        l.last = q;
    } else {
        q->prev = l.last;
        l.last->next = q;
        l.last = q;
    }
}


void addRelasi(adrMahasiswa &p, adrRelasi q, adrKomunitas o){
    adrRelasi temp;
    q->komunitas = o;

    if (isEmptyRelasi(p))
    {
        p->firstRelasi = q;
        q->komunitas = o;
    } else {
        temp = p->firstRelasi;
        while (temp != nullptr && temp->next != nullptr)
        {
            temp = temp->next;
        }
        temp->next = q;
        temp->komunitas = o;
        q->prev = temp;
        
    }
    
}

adrMahasiswa searchMahasiswa(listMahasiswa l,string nim){
    adrMahasiswa p,m;

    p = l.first;
    m = nullptr;

    while (p != nullptr && m == nullptr)
    {
        if (p->info.nim == nim)
        {
            m = p;
        }
        p = p->next;
        
    }
    return m;
    
}

adrKomunitas searchKomunitas(listKomunitas l,string nama){
    adrKomunitas p,m;

    p = l.first;
    m = nullptr;

    while (p != nullptr && m == nullptr)
    {
        if (p->info.nama == nama)
        {
            m = p;
        }
        p = p->next;
        
    }
    return m;
    
}

void displayList(listMahasiswa l){
    adrMahasiswa p;
    adrRelasi q;

    p = l.first;

    while (p != nullptr)
    {
        cout << "Mahasiswa: "<< p->info.nama << " (" << p->info.nim << ") " << endl;
        cout << "Relasi: " << endl ;

        q = p->firstRelasi;
        while (q != nullptr)
        {
            
            cout << q->info.jabatan << " -> " << q->komunitas->info.nama << endl;
            q = q->next;
        }
        
        cout << endl;
        p = p->next;
    }
    
}


void komunitasAnggotaTerbanyak(listKomunitas k, listMahasiswa l){
    int terbanyak,count;
    adrKomunitas o,elmAnggotaTerbanyak;
    adrMahasiswa p;
    adrRelasi q;

    o = k.first;
    terbanyak = 0;

    while (o != nullptr)
    {
        count = 0;

        p = l.first;
        while (p!=nullptr)
        {
            q = p->firstRelasi;
            while (q!= nullptr)
            {
                if (q->komunitas == o)
                {
                    count = count + 1;
                }
                q = q->next;
            }

            p = p->next;
        }

        if (count > terbanyak)
        {
            terbanyak = count;
            elmAnggotaTerbanyak = o;
        }
        
        cout << o->info.nama << " memiliki " << count << " anggota" << endl;
        o = o->next;
    }
    
}

int hitungTotalPoin(adrMahasiswa p) {
    int total = 0;
    adrRelasi q = p->firstRelasi;

    while (q != nullptr) {
        total += q->info.poin_keaktifan;
        q = q->next;
    }

    return total;
}

adrBST createElmBST(adrMahasiswa p, int total) {
    adrBST baru = new elmBST;

    baru->mahasiswa = p;
    baru->totalPoin = total;
    baru->left = nullptr;
    baru->right = nullptr;

    return baru;
}

void insertBST(adrBST &root, adrBST p) {
    if (root == nullptr) {
        root = p;
    } else if (p->totalPoin < root->totalPoin) {
        insertBST(root->left, p);
    } else {
        insertBST(root->right, p);
    }
}

void tampilkan5Mahasiswa(adrBST root, int &jumlah) {
    if (root != nullptr && jumlah < 5) {
        tampilkan5Mahasiswa(root->right, jumlah);

        if (jumlah < 5) {
            jumlah++;

            cout << jumlah << ". "
                 << root->mahasiswa->info.nama
                 << " | NIM: "
                 << root->mahasiswa->info.nim
                 << " | Total Poin: "
                 << root->totalPoin << endl;
        }

        tampilkan5Mahasiswa(root->left, jumlah);
    }
}
