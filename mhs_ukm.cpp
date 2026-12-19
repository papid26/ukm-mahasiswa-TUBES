#include "mhs_ukm.h"

void createListMahasiswa(listMahasiswa &l){
    l.first = nullptr;
    l.last = nullptr;
}

bool isEmptyMahasiswa(listMahasiswa l){
    return l.first == nullptr && l.last == nullptr;
}


bool isEmptyKomunitas(adrMahasiswa p){
    return p->firstRelasi == nullptr;
}

adrMahasiswa createElmMahasiswa(string nama, string nim){
    adrMahasiswa p = new elmMahasiswa;

    p->info.nama = nama;
    p->info.nim = nim;
    p->next = nullptr;
    p->prev = nullptr;

    return p;
}

adrKomunitas createElmKomunitas(string nama,string kode){
    adrKomunitas p = new elmKomunitas;

    p->info.nama = nama;
    p->info.kode = kode;
    p->next = nullptr;
    p->prev = nullptr;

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
            cout << q->info.jabatan << " " << endl;
            q = q->next;
        }
        
        cout << endl;
        p = p->next;
    }
    
}

void hitungAnggotaKomunitas(listKomunitas k, listMahasiswa l){
    
}

void komunitasAnggotaTerbanyak(listKomunitas k, listMahasiswa l){
    int terbanyak,count;
    adrKomunitas o;
    adrMahasiswa p;
    adrRelasi q;

    o = k.first;

    while (o != nullptr)
    {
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
        o = o->next;
    }
    
}



// adrKomunitas searchKomunitas(adrMahasiswa p, string kode){
//     adrKomunitas q,m;

//     q = p->firstKomunitas;
//     m = nullptr;

//     while (q != nullptr && m == nullptr)
//     {
//         if (q->info.kode == kode)
//         {
//             m = q;
//         }
//         q = q->next;
        
//     }
//     return m;
    
// }

// adrMahasiswa getTopMahasiswa(listMahasiswa l){
//     adrMahasiswa p,pmax;
//     p = l.first;
//     int count;

//     count = countKomunitas(p);

//     while (p != nullptr)
//     {
//         if (countKomunitas(p) > count)
//         {
//             pmax = p;
//             count = countKomunitas(p);
//         }
        
//         p = p->next;
//     }
//     return pmax;
    
// }

// int countKomunitas(adrMahasiswa p){
//     int count = 0;
//     adrKomunitas q;

//     q = p->firstKomunitas;
//     while (q != nullptr)
//     {
//         count = count + 1;
//         q = q->next;
//     }
//     return count;
    
// }




