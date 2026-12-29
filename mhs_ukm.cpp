#include "mhs_ukm.h"

void createListMahasiswa(listMahasiswa &l){
    l.first = nullptr;
    l.last = nullptr;
}


void createListKomunitas(listKomunitas &l) {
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
    } else {
        temp = p->firstRelasi;
        while (temp != nullptr && temp->next != nullptr)
        {
            temp = temp->next;
        }
        temp->next = q;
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

    cout << "Komunitas dengan anggota terbanyak: ";
    cout << elmAnggotaTerbanyak->info.nama << endl;
    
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

int countKomunitas(adrMahasiswa p){
    int count = 0;
    if (p != nullptr)
    {
        adrRelasi q = p->firstRelasi;
        while (q != nullptr)
        {
            count = count + 1;
            q = q->next;
        }
    }
    return count;
}

bool isSudahBergabung(adrMahasiswa p, adrKomunitas o){
    bool found = false;
    if (p != nullptr && o != nullptr)
    {
        adrRelasi q = p->firstRelasi;
        while (q != nullptr && !found)
        {
            if (q->komunitas == o)
            {
                found = true;
            }
            q = q->next;
        }
    }
    return found;
}

bool cekBatasKomunitas(adrMahasiswa p, adrKomunitas o){
    bool boleh = false;
    if (p != nullptr && o != nullptr)
    {
        if (countKomunitas(p) >= 3)
        {
            cout << "Gagal: Mahasiswa " << p->info.nama
                 << " sudah mencapai batas maksimal 3 komunitas." << endl;
        }
        else if (isSudahBergabung(p, o))
        {
            cout << "Gagal: Mahasiswa " << p->info.nama
                 << " sudah tergabung di komunitas " << o->info.nama << "." << endl;
        }
        else
        {
            boleh = true;
        }
    }
    return boleh;
}

void deleteRelasi(adrMahasiswa &p, adrKomunitas o){
    if (p != nullptr && o != nullptr)
    {
        adrRelasi q = p->firstRelasi;
        adrRelasi target = nullptr;
        while (q != nullptr && target == nullptr)
        {
            if (q->komunitas == o)
            {
                target = q;
            }
            q = q->next;
        }

        if (target != nullptr)
        {
            if (target == p->firstRelasi && target->next == nullptr)
            {
                p->firstRelasi = nullptr;
            }
            else if (target == p->firstRelasi)
            {
                p->firstRelasi = target->next;
                p->firstRelasi->prev = nullptr;
            }
            else if (target->next == nullptr)
            {
                target->prev->next = nullptr;
            }
            else
            {
                target->prev->next = target->next;
                target->next->prev = target->prev;
            }

            target->next = nullptr;
            target->prev = nullptr;
            target->komunitas = nullptr;
            delete target;
        }
    }
}

void deleteMahasiswa(listMahasiswa &l, string nim){
    adrMahasiswa p = searchMahasiswa(l, nim);
    if (p != nullptr)
    {
        adrRelasi q = p->firstRelasi;
        while (q != nullptr)
        {
            adrRelasi nextQ = q->next;
            q->next = nullptr;
            q->prev = nullptr;
            q->komunitas = nullptr;
            delete q;
            q = nextQ;
        }
        p->firstRelasi = nullptr;

        if (p == l.first && p == l.last)
        {
            l.first = nullptr;
            l.last = nullptr;
        }
        else if (p == l.first)
        {
            l.first = p->next;
            l.first->prev = nullptr;
        }
        else if (p == l.last)
        {
            l.last = p->prev;
            l.last->next = nullptr;
        }
        else
        {
            p->prev->next = p->next;
            p->next->prev = p->prev;
        }

        p->next = nullptr;
        p->prev = nullptr;
        delete p;
    }
}

void deleteKomunitas(listKomunitas &k, listMahasiswa &l, string nama){
    adrKomunitas o = searchKomunitas(k, nama);
    if (o != nullptr)
    {
        adrMahasiswa p = l.first;
        while (p != nullptr)
        {
            adrRelasi q = p->firstRelasi;
            while (q != nullptr)
            {
                adrRelasi nextQ = q->next;
                if (q->komunitas == o)
                {
                    if (q == p->firstRelasi && q->next == nullptr)
                    {
                        p->firstRelasi = nullptr;
                    }
                    else if (q == p->firstRelasi)
                    {
                        p->firstRelasi = q->next;
                        p->firstRelasi->prev = nullptr;
                    }
                    else if (q->next == nullptr)
                    {
                        q->prev->next = nullptr;
                    }
                    else
                    {
                        q->prev->next = q->next;
                        q->next->prev = q->prev;
                    }

                    q->next = nullptr;
                    q->prev = nullptr;
                    q->komunitas = nullptr;
                    delete q;
                }
                q = nextQ;
            }
            p = p->next;
        }

        if (o == k.first && o == k.last)
        {
            k.first = nullptr;
            k.last = nullptr;
        }
        else if (o == k.first)
        {
            k.first = o->next;
            k.first->prev = nullptr;
        }
        else if (o == k.last)
        {
            k.last = o->prev;
            k.last->next = nullptr;
        }
        else
        {
            o->prev->next = o->next;
            o->next->prev = o->prev;
        }

        o->next = nullptr;
        o->prev = nullptr;
        delete o;
    }
}

void countChildFromParent(listMahasiswa l, string nim){
    adrMahasiswa p;
    adrRelasi q;
    int count = 0;

    p = searchMahasiswa(l, nim);

    q = p->firstRelasi;

    while (q!= nullptr)
    {
        count = count+1;
        q = q->next;
    }
    
    cout << "mahasiswa nim: "<< nim << " memiliki " << count << " komunitas"  << endl;

}

void countParentFromChild(listMahasiswa l, string nama_k){
    adrMahasiswa adrMhs;
    adrRelasi adrRel;
    int count = 0;

    adrMhs = l.first;

    while (adrMhs != nullptr)
    {
        adrRel = adrMhs->firstRelasi;
        while (adrRel != nullptr)
        {
            if (adrRel->komunitas->info.nama == nama_k)
            {
                count = count +1;
            }
            adrRel = adrRel->next;
            
        }
            
        adrMhs = adrMhs->next;
    }
    
    cout << "komunitas " << nama_k << " memiliki " << count << " parent"<< endl;
}

void getMinValueBST(adrBST root){
    adrBST p = root;

    while (p!= nullptr && p->left != nullptr)
    {
        p = p->left;
    }
}

void getMaxValueBST(adrBST root){
    adrBST p = root;

    while (p!= nullptr && p->right != nullptr)
    {
        p = p->right;
    }
}

int countNodeBST(adrBST root) {
    if (root == nullptr) {
        return 0;
    }
    return 1 + countNodeBST(root->left) + countNodeBST(root->right);
}


int heightTreeBST(adrBST root) {
    if (root == nullptr) {
        return -1;
    }

    int leftHeight = heightTreeBST(root->left);
    int rightHeight = heightTreeBST(root->right);

    if (leftHeight > rightHeight) {
        return 1 + leftHeight;
    } else {
        return 1 + rightHeight;
    }
}

void inOrderBST(adrBST root) {
    if (root == nullptr) return;
    inOrderBST(root->left);
    cout << root->totalPoin << " ";
    inOrderBST(root->right);
}


void preOrderBST(adrBST root) {
    if (root == nullptr) return;
    cout << root->totalPoin << " ";
    preOrderBST(root->left);
    preOrderBST(root->right);
}


void postOrderBST(adrBST root) {
    if (root == nullptr) return;
    postOrderBST(root->left);
    postOrderBST(root->right);
    cout << root->totalPoin << " ";
}