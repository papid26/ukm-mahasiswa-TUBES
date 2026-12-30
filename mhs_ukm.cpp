#include "mhs_ukm.h"

// ==================== FUNGSIONALITAS UMUM MLL ====================

// I.S. Sembarang.
// F.S. Terbentuk listMahasiswa kosong dengan first dan last bernilai nullptr.
void createListMahasiswa(listMahasiswa &l)
{
    l.first = nullptr;
    l.last = nullptr;
}

// I.S. Sembarang.
// F.S. Terbentuk listKomunitas kosong dengan first dan last bernilai nullptr.
void createListKomunitas(listKomunitas &l)
{
    l.first = nullptr;
    l.last = nullptr;
}

// I.S. Terdefinisi listMahasiswa l.
// F.S. Mengembalikan true jika l kosong, false jika tidak kosong.
bool isEmptyMahasiswa(listMahasiswa l)
{
    return l.first == nullptr && l.last == nullptr;
}

// I.S. Terdefinisi listKomunitas k.
// F.S. Mengembalikan true jika k kosong, false jika tidak kosong.
bool isEmptyKomunitas(listKomunitas k)
{
    return k.first == nullptr && k.last == nullptr;
}

// I.S. Terdefinisi adrMahasiswa p yang tidak nullptr.
// F.S. Mengembalikan true jika p tidak memiliki relasi, false jika memiliki relasi.
bool isEmptyRelasi(adrMahasiswa p)
{
    return p->firstRelasi == nullptr;
}

// I.S. Terdefinisi data nama, nim, prodi, dan angkatan.
// F.S. Mengembalikan alamat elemen Mahasiswa baru dengan next, prev, dan firstRelasi bernilai nullptr.
adrMahasiswa createElmMahasiswa(string nama, string nim, string prodi, int angkatan)
{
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

// I.S. Terdefinisi data nama, kode, dan kategori komunitas.
// F.S. Mengembalikan alamat elemen Komunitas baru dengan next dan prev bernilai nullptr.
adrKomunitas createElmKomunitas(string nama, string kode, string kategori)
{
    adrKomunitas p = new elmKomunitas;

    p->info.nama = nama;
    p->info.kode = kode;
    p->info.kategori = kategori;
    p->next = nullptr;
    p->prev = nullptr;

    return p;
}

// I.S. Terdefinisi data jabatan dan poin keaktifan.
// F.S. Mengembalikan alamat elemen Relasi baru dengan next, prev, dan komunitas bernilai nullptr.
adrRelasi createElmRelasi(string jabatan, int poin)
{
    adrRelasi p = new elmRelasi;

    p->info.jabatan = jabatan;
    p->info.poin_keaktifan = poin;
    p->next = nullptr;
    p->prev = nullptr;
    p->komunitas = nullptr;

    return p;
}

// I.S. Terdefinisi listMahasiswa l dan elemen p.
// F.S. Elemen p ditambahkan di akhir listMahasiswa l (insert last).
void addMahasiswa(listMahasiswa &l, adrMahasiswa p)
{
    if (p != nullptr)
    {
        if (isEmptyMahasiswa(l))
        {
            l.first = p;
            l.last = p;
        }
        else
        {
            p->prev = l.last;
            l.last->next = p;
            l.last = p;
        }
    }
}

// I.S. Terdefinisi listKomunitas k dan elemen q.
// F.S. Elemen q ditambahkan di awal listKomunitas k (insert first).
void addKomunitas(listKomunitas &k, adrKomunitas q)
{
    if (q != nullptr)
    {
        if (isEmptyKomunitas(k))
        {
            k.first = q;
            k.last = q;
        }
        else
        {
            q->next = k.first;
            k.first->prev = q;
            k.first = q;
        }
    }
}

// I.S. Terdefinisi elemen mahasiswa p, relasi q, dan komunitas o.
// F.S. Relasi q menunjuk ke komunitas o dan ditambahkan di akhir list relasi milik p (insert last).
void addRelasi(adrMahasiswa &p, adrRelasi q, adrKomunitas o)
{
    adrRelasi temp;
    if (p != nullptr && q != nullptr && o != nullptr)
    {
        q->komunitas = o;

        if (isEmptyRelasi(p))
        {
            p->firstRelasi = q;
        }
        else
        {
            temp = p->firstRelasi;
            while (temp->next != nullptr)
            {
                temp = temp->next;
            }
            temp->next = q;
            q->prev = temp;
        }
    }
}

// I.S. Terdefinisi listMahasiswa l dan nim yang dicari.
// F.S. Mengembalikan alamat elemen Mahasiswa dengan NIM sesuai jika ditemukan, atau nullptr jika tidak ditemukan.
adrMahasiswa searchMahasiswa(listMahasiswa l, string nim)
{
    adrMahasiswa p = l.first;
    adrMahasiswa m = nullptr;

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

// I.S. Terdefinisi listKomunitas k dan nama komunitas yang dicari.
// F.S. Mengembalikan alamat elemen Komunitas dengan nama sesuai jika ditemukan, atau nullptr jika tidak ditemukan.
adrKomunitas searchKomunitas(listKomunitas k, string nama)
{
    adrKomunitas p = k.first;
    adrKomunitas m = nullptr;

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

// I.S. Terdefinisi listMahasiswa l.
// F.S. Menampilkan seluruh mahasiswa (parent) beserta daftar komunitas (child) yang diikutinya.
void displayList(listMahasiswa l)
{
    if (isEmptyMahasiswa(l))
    {
        cout << "Data mahasiswa masih kosong." << endl;
    }
    else
    {
        adrMahasiswa p = l.first;
        while (p != nullptr)
        {
            cout << "Mahasiswa: " << p->info.nama
                 << " | NIM: " << p->info.nim
                 << " | Prodi: " << p->info.prodi
                 << " | Angkatan: " << p->info.angkatan << endl;
            cout << "Komunitas:" << endl;

            adrRelasi q = p->firstRelasi;
            if (q == nullptr)
            {
                cout << "  - (Belum bergabung komunitas)" << endl;
            }
            else
            {
                while (q != nullptr)
                {
                    cout << "  - " << q->komunitas->info.nama
                         << " [" << q->komunitas->info.kategori << "]"
                         << " | Jabatan: " << q->info.jabatan
                         << " | Poin: " << q->info.poin_keaktifan << endl;
                    q = q->next;
                }
            }

            cout << endl;
            p = p->next;
        }
    }
}

// I.S. Terdefinisi listKomunitas k dan listMahasiswa l.
// F.S. Menampilkan seluruh komunitas (child) beserta daftar mahasiswa (parent) anggotanya.
void displayKomunitasWithMahasiswa(listKomunitas k, listMahasiswa l)
{
    if (isEmptyKomunitas(k))
    {
        cout << "Data komunitas masih kosong." << endl;
    }
    else
    {
        adrKomunitas o = k.first;
        while (o != nullptr)
        {
            cout << "Komunitas: " << o->info.nama
                 << " | Kode: " << o->info.kode
                 << " | Kategori: " << o->info.kategori << endl;
            cout << "Anggota:" << endl;

            int jumlah = 0;
            adrMahasiswa p = l.first;
            while (p != nullptr)
            {
                adrRelasi q = p->firstRelasi;
                while (q != nullptr)
                {
                    if (q->komunitas == o)
                    {
                        jumlah = jumlah + 1;
                        cout << "  - " << p->info.nama
                             << " (" << p->info.nim << ")"
                             << " | Prodi: " << p->info.prodi
                             << " | Jabatan: " << q->info.jabatan
                             << " | Poin: " << q->info.poin_keaktifan << endl;
                    }
                    q = q->next;
                }
                p = p->next;
            }

            if (jumlah == 0)
            {
                cout << "  - (Belum ada anggota)" << endl;
            }

            cout << endl;
            o = o->next;
        }
    }
}

// I.S. Terdefinisi elemen mahasiswa p dan pointer relasi target yang ada pada list relasi p.
// F.S. Node relasi target dilepas dari list relasi milik p dan memorinya dibebaskan.
static void unlinkAndDeleteRelasi(adrMahasiswa &p, adrRelasi target)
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

// I.S. Terdefinisi elemen mahasiswa p dan komunitas o.
// F.S. Relasi antara p dan o dihapus dari list relasi milik p dan memorinya dibebaskan.
void deleteRelasi(adrMahasiswa &p, adrKomunitas o)
{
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
            unlinkAndDeleteRelasi(p, target);
        }
    }
}

// I.S. Terdefinisi listMahasiswa l dan nim mahasiswa yang akan dihapus.
// F.S. Elemen mahasiswa beserta seluruh relasinya dihapus dari l dan memorinya dibebaskan.
void deleteMahasiswa(listMahasiswa &l, string nim)
{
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

// I.S. Terdefinisi listKomunitas k, listMahasiswa l, dan nama komunitas yang akan dihapus.
// F.S. Seluruh relasi yang mengarah ke komunitas tersebut dan elemen komunitasnya dihapus.
void deleteKomunitas(listKomunitas &k, listMahasiswa &l, string nama)
{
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
                    unlinkAndDeleteRelasi(p, q);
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

// I.S. Terdefinisi listMahasiswa l dan nim mahasiswa.
// F.S. Menampilkan jumlah komunitas yang diikuti mahasiswa tersebut (atau pesan jika tidak ditemukan).
void countChildFromParent(listMahasiswa l, string nim)
{
    adrMahasiswa p = searchMahasiswa(l, nim);
    if (p == nullptr)
    {
        cout << "Mahasiswa dengan NIM " << nim << " tidak ditemukan." << endl;
    }
    else
    {
        int count = countKomunitas(p);
        cout << "Mahasiswa " << p->info.nama << " (NIM: " << nim << ") mengikuti "
             << count << " komunitas." << endl;
    }
}

// I.S. Terdefinisi listKomunitas k, listMahasiswa l, dan nama komunitas.
// F.S. Menampilkan jumlah mahasiswa yang tergabung pada komunitas tersebut.
void countParentFromChild(listKomunitas k, listMahasiswa l, string nama_k)
{
    adrKomunitas o = searchKomunitas(k, nama_k);
    if (o == nullptr)
    {
        cout << "Komunitas " << nama_k << " tidak ditemukan." << endl;
    }
    else
    {
        int count = 0;
        adrMahasiswa adrMhs = l.first;
        while (adrMhs != nullptr)
        {
            if (isSudahBergabung(adrMhs, o))
            {
                count = count + 1;
            }
            adrMhs = adrMhs->next;
        }

        cout << "Komunitas " << nama_k << " memiliki " << count << " anggota." << endl;
    }
}

// ==================== FUNGSIONALITAS UMUM BST ====================

// I.S. Terdefinisi adrMahasiswa p dan total poin keaktifan.
// F.S. Mengembalikan alamat node BST baru dengan key totalPoin.
adrBST createElmBST(adrMahasiswa p, int total)
{
    adrBST baru = new elmBST;

    baru->mahasiswa = p;
    baru->totalPoin = total;
    baru->left = nullptr;
    baru->right = nullptr;

    return baru;
}

// I.S. Terdefinisi akar BST root dan node baru p.
// F.S. Node p disisipkan ke dalam BST berdasarkan key totalPoin.
void insertBST(adrBST &root, adrBST p)
{
    if (p != nullptr)
    {
        if (root == nullptr)
        {
            root = p;
        }
        else if (p->totalPoin < root->totalPoin)
        {
            insertBST(root->left, p);
        }
        else
        {
            insertBST(root->right, p);
        }
    }
}

// I.S. Terdefinisi akar BST root dan nilai key totalPoin yang dicari.
// F.S. Mengembalikan alamat node BST dengan key sesuai jika ditemukan, atau nullptr jika tidak ditemukan.
adrBST searchBST(adrBST root, int key)
{
    adrBST hasil = nullptr;
    if (root != nullptr)
    {
        if (key == root->totalPoin)
        {
            hasil = root;
        }
        else if (key < root->totalPoin)
        {
            hasil = searchBST(root->left, key);
        }
        else
        {
            hasil = searchBST(root->right, key);
        }
    }
    return hasil;
}

// I.S. Terdefinisi akar subpohon BST root.
// F.S. Mengembalikan alamat node dengan key terkecil pada subpohon root.
static adrBST findMinNodeBST(adrBST root)
{
    adrBST p = root;
    while (p != nullptr && p->left != nullptr)
    {
        p = p->left;
    }
    return p;
}

// I.S. Terdefinisi akar BST root, key, target mahasiswa, dan flag pencocokan mahasiswa.
// F.S. Node target dihapus dari BST dengan menangani kasus daun, satu anak, dan dua anak.
static void removeNodeBST(adrBST &root, int key, adrMahasiswa target, bool matchMhs)
{
    if (root != nullptr)
    {
        if (key < root->totalPoin)
        {
            removeNodeBST(root->left, key, target, matchMhs);
        }
        else if (key > root->totalPoin)
        {
            removeNodeBST(root->right, key, target, matchMhs);
        }
        else if (matchMhs && root->mahasiswa != target)
        {
            // Nilai totalPoin yang sama selalu masuk ke subpohon kanan saat insertBST.
            removeNodeBST(root->right, key, target, matchMhs);
        }
        else
        {
            if (root->left == nullptr && root->right == nullptr)
            {
                delete root;
                root = nullptr;
            }
            else if (root->left == nullptr)
            {
                adrBST temp = root;
                root = root->right;
                temp->right = nullptr;
                delete temp;
            }
            else if (root->right == nullptr)
            {
                adrBST temp = root;
                root = root->left;
                temp->left = nullptr;
                delete temp;
            }
            else
            {
                adrBST succ = findMinNodeBST(root->right);
                root->totalPoin = succ->totalPoin;
                root->mahasiswa = succ->mahasiswa;
                removeNodeBST(root->right, succ->totalPoin, succ->mahasiswa, true);
            }
        }
    }
}

// I.S. Terdefinisi akar BST root dan key totalPoin yang akan dihapus.
// F.S. Node dengan key tersebut dihapus dari BST (menangani kasus daun, 1 anak, dan 2 anak).
void deleteNodeBST(adrBST &root, int key)
{
    removeNodeBST(root, key, nullptr, false);
}

// I.S. Terdefinisi akar BST root, pointer mahasiswa mhs, dan total poin lama.
// F.S. Node BST milik mhs dengan key oldTotalPoin dihapus dari BST jika ada.
void deleteMahasiswaBST(adrBST &root, adrMahasiswa mhs, int oldTotalPoin)
{
    removeNodeBST(root, oldTotalPoin, mhs, true);
}

// I.S. Terdefinisi akar BST root.
// F.S. Seluruh node dalam BST dibebaskan dan root bernilai nullptr.
void clearBST(adrBST &root)
{
    if (root != nullptr)
    {
        clearBST(root->left);
        clearBST(root->right);
        root->left = nullptr;
        root->right = nullptr;
        delete root;
        root = nullptr;
    }
}

// I.S. Terdefinisi akar BST root dan listMahasiswa l.
// F.S. Seluruh node BST dibersihkan lalu dibangun ulang sesuai total poin terbaru setiap mahasiswa di l.
void rebuildBST(adrBST &root, listMahasiswa l)
{
    clearBST(root);
    adrMahasiswa temp = l.first;
    while (temp != nullptr)
    {
        int total = hitungTotalPoin(temp);
        adrBST baru = createElmBST(temp, total);
        insertBST(root, baru);
        temp = temp->next;
    }
}

// I.S. Terdefinisi akar BST root.
// F.S. Menampilkan node dengan total poin minimum pada BST.
void getMinValueBST(adrBST root)
{
    if (root == nullptr)
    {
        cout << "BST masih kosong." << endl;
    }
    else
    {
        adrBST p = findMinNodeBST(root);
        cout << "Nilai Minimum BST: " << p->totalPoin
             << " (Mahasiswa: " << p->mahasiswa->info.nama
             << ", NIM: " << p->mahasiswa->info.nim << ")" << endl;
    }
}

// I.S. Terdefinisi akar BST root.
// F.S. Menampilkan node dengan total poin maksimum pada BST.
void getMaxValueBST(adrBST root)
{
    if (root == nullptr)
    {
        cout << "BST masih kosong." << endl;
    }
    else
    {
        adrBST p = root;
        while (p->right != nullptr)
        {
            p = p->right;
        }
        cout << "Nilai Maksimum BST: " << p->totalPoin
             << " (Mahasiswa: " << p->mahasiswa->info.nama
             << ", NIM: " << p->mahasiswa->info.nim << ")" << endl;
    }
}

// I.S. Terdefinisi akar BST root.
// F.S. Mengembalikan jumlah total node pada BST.
int countNodeBST(adrBST root)
{
    int count = 0;
    if (root != nullptr)
    {
        count = 1 + countNodeBST(root->left) + countNodeBST(root->right);
    }
    return count;
}

// I.S. Terdefinisi akar BST root.
// F.S. Mengembalikan tinggi pohon BST (-1 jika kosong).
int heightTreeBST(adrBST root)
{
    int height = -1;
    if (root != nullptr)
    {
        int leftHeight = heightTreeBST(root->left);
        int rightHeight = heightTreeBST(root->right);

        if (leftHeight > rightHeight)
        {
            height = 1 + leftHeight;
        }
        else
        {
            height = 1 + rightHeight;
        }
    }
    return height;
}

// I.S. Terdefinisi akar BST root.
// F.S. Menampilkan isi BST secara traversal in-order (ascending totalPoin).
void inOrderBST(adrBST root)
{
    if (root != nullptr)
    {
        inOrderBST(root->left);
        cout << root->mahasiswa->info.nama << "(" << root->totalPoin << ") ";
        inOrderBST(root->right);
    }
}

// I.S. Terdefinisi akar BST root.
// F.S. Menampilkan isi BST secara traversal pre-order.
void preOrderBST(adrBST root)
{
    if (root != nullptr)
    {
        cout << root->mahasiswa->info.nama << "(" << root->totalPoin << ") ";
        preOrderBST(root->left);
        preOrderBST(root->right);
    }
}

// I.S. Terdefinisi akar BST root.
// F.S. Menampilkan isi BST secara traversal post-order.
void postOrderBST(adrBST root)
{
    if (root != nullptr)
    {
        postOrderBST(root->left);
        postOrderBST(root->right);
        cout << root->mahasiswa->info.nama << "(" << root->totalPoin << ") ";
    }
}

// ==================== FUNGSIONALITAS KHUSUS TOPIK 9 ====================

// I.S. Terdefinisi mahasiswa p.
// F.S. Mengembalikan jumlah total poin keaktifan dari seluruh relasi milik p.
int hitungTotalPoin(adrMahasiswa p)
{
    int total = 0;
    if (p != nullptr)
    {
        adrRelasi q = p->firstRelasi;
        while (q != nullptr)
        {
            total = total + q->info.poin_keaktifan;
            q = q->next;
        }
    }
    return total;
}

// I.S. Terdefinisi listMahasiswa l, listKomunitas k, root BST, nim, namaKomunitas, dan tambahanPoin.
// F.S. Poin keaktifan mahasiswa di komunitas tersebut bertambah dan node BST mahasiswa diperbarui.
void tambahPoinKeaktifan(listMahasiswa &l, listKomunitas k, adrBST &root, string nim, string namaKomunitas, int tambahanPoin)
{
    adrMahasiswa p = searchMahasiswa(l, nim);
    adrKomunitas o = searchKomunitas(k, namaKomunitas);

    if (p == nullptr)
    {
        cout << "Gagal: Mahasiswa dengan NIM " << nim << " tidak ditemukan." << endl;
    }
    else if (o == nullptr)
    {
        cout << "Gagal: Komunitas " << namaKomunitas << " tidak ditemukan." << endl;
    }
    else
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

        if (target == nullptr)
        {
            cout << "Gagal: Mahasiswa " << p->info.nama
                 << " belum bergabung di komunitas " << o->info.nama << "." << endl;
        }
        else
        {
            int oldTotal = hitungTotalPoin(p);
            int poinLama = target->info.poin_keaktifan;
            target->info.poin_keaktifan = poinLama + tambahanPoin;
            int newTotal = hitungTotalPoin(p);

            deleteMahasiswaBST(root, p, oldTotal);
            insertBST(root, createElmBST(p, newTotal));

            cout << "Berhasil memperbarui poin " << p->info.nama
                 << " di komunitas " << o->info.nama << ": "
                 << poinLama << " -> " << target->info.poin_keaktifan
                 << " (Total Poin BST: " << oldTotal << " -> " << newTotal << ")." << endl;
        }
    }
}

// I.S. Terdefinisi akar BST root dan penghitung jumlah = 0.
// F.S. Menampilkan maksimal 5 mahasiswa paling aktif secara menurun berdasarkan total poin.
void tampilkan5Mahasiswa(adrBST root, int &jumlah)
{
    if (root != nullptr && jumlah < 5)
    {
        tampilkan5Mahasiswa(root->right, jumlah);

        if (jumlah < 5)
        {
            jumlah = jumlah + 1;
            cout << jumlah << ". "
                 << root->mahasiswa->info.nama
                 << " | NIM: " << root->mahasiswa->info.nim
                 << " | Total Poin: " << root->totalPoin << endl;
        }

        tampilkan5Mahasiswa(root->left, jumlah);
    }
}

// I.S. Terdefinisi elemen komunitas o dan listMahasiswa l.
// F.S. Mengembalikan jumlah anggota yang tergabung pada komunitas o.
static int hitungAnggotaKomunitas(adrKomunitas o, listMahasiswa l)
{
    int count = 0;
    adrMahasiswa p = l.first;
    while (p != nullptr)
    {
        if (isSudahBergabung(p, o))
        {
            count = count + 1;
        }
        p = p->next;
    }
    return count;
}

// I.S. Terdefinisi listKomunitas k dan listMahasiswa l.
// F.S. Menampilkan jumlah anggota setiap komunitas dan komunitas dengan anggota terbanyak per kategori.
void komunitasAnggotaTerbanyak(listKomunitas k, listMahasiswa l)
{
    if (isEmptyKomunitas(k))
    {
        cout << "Data komunitas masih kosong." << endl;
    }
    else
    {
        adrKomunitas o = k.first;
        while (o != nullptr)
        {
            bool sudahDiproses = false;
            adrKomunitas prev = k.first;
            while (prev != o && !sudahDiproses)
            {
                if (prev->info.kategori == o->info.kategori)
                {
                    sudahDiproses = true;
                }
                prev = prev->next;
            }

            if (!sudahDiproses)
            {
                cout << "Kategori: " << o->info.kategori << endl;
                int terbanyak = -1;
                adrKomunitas elmTerbanyak = nullptr;

                adrKomunitas curr = o;
                while (curr != nullptr)
                {
                    if (curr->info.kategori == o->info.kategori)
                    {
                        int count = hitungAnggotaKomunitas(curr, l);
                        cout << "  - " << curr->info.nama << " memiliki " << count << " anggota" << endl;

                        if (count > terbanyak)
                        {
                            terbanyak = count;
                            elmTerbanyak = curr;
                        }
                    }
                    curr = curr->next;
                }

                if (elmTerbanyak != nullptr)
                {
                    cout << "  => Terbanyak di kategori " << o->info.kategori << ": "
                         << elmTerbanyak->info.nama << " (" << terbanyak << " anggota)" << endl;
                }
            }

            o = o->next;
        }
    }
}

// I.S. Terdefinisi elemen mahasiswa p.
// F.S. Mengembalikan jumlah komunitas yang sedang diikuti mahasiswa p.
int countKomunitas(adrMahasiswa p)
{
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

// I.S. Terdefinisi elemen mahasiswa p dan komunitas o.
// F.S. Mengembalikan true jika p sudah berelasi dengan o, false jika belum.
bool isSudahBergabung(adrMahasiswa p, adrKomunitas o)
{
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

// I.S. Terdefinisi elemen mahasiswa p dan komunitas o.
// F.S. Mengembalikan true jika p belum tergabung di o dan jumlah komunitasnya < 3, false jika tidak memenuhi.
bool cekBatasKomunitas(adrMahasiswa p, adrKomunitas o)
{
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

// ==================== FUNGSIONALITAS OPSIONAL ====================

// I.S. Terdefinisi listKomunitas k, listMahasiswa l, dan nim mahasiswa target.
// F.S. Menampilkan rekomendasi komunitas yang belum diikuti target berdasarkan banyaknya mahasiswa seprodi yang bergabung.
void rekomendasiKomunitasSeprodi(listKomunitas k, listMahasiswa l, string nim)
{
    adrMahasiswa target = searchMahasiswa(l, nim);
    if (target == nullptr)
    {
        cout << "Mahasiswa dengan NIM " << nim << " tidak ditemukan." << endl;
    }
    else if (isEmptyKomunitas(k))
    {
        cout << "Data komunitas masih kosong." << endl;
    }
    else
    {
        string prodiTarget = target->info.prodi;
        cout << "Rekomendasi komunitas untuk " << target->info.nama
             << " (Prodi: " << prodiTarget << "):" << endl;

        int maxPeminat = 0;
        adrKomunitas bestKomunitas = nullptr;
        int kandidat = 0;

        adrKomunitas o = k.first;
        while (o != nullptr)
        {
            if (!isSudahBergabung(target, o))
            {
                kandidat = kandidat + 1;
                int jumlahSeprodi = 0;
                adrMahasiswa p = l.first;
                while (p != nullptr)
                {
                    if (p != target && p->info.prodi == prodiTarget && isSudahBergabung(p, o))
                    {
                        jumlahSeprodi = jumlahSeprodi + 1;
                    }
                    p = p->next;
                }

                cout << "  - " << o->info.nama << " [" << o->info.kategori << "]"
                     << " -> diikuti " << jumlahSeprodi << " mahasiswa seprodi" << endl;

                if (jumlahSeprodi > maxPeminat)
                {
                    maxPeminat = jumlahSeprodi;
                    bestKomunitas = o;
                }
            }
            o = o->next;
        }

        if (kandidat == 0)
        {
            cout << "Mahasiswa sudah bergabung di seluruh komunitas yang tersedia." << endl;
        }
        else if (bestKomunitas != nullptr)
        {
            cout << "=> Rekomendasi Utama: " << bestKomunitas->info.nama
                 << " (" << maxPeminat << " mahasiswa prodi " << prodiTarget << ")" << endl;
        }
        else
        {
            cout << "=> Belum ada mahasiswa prodi " << prodiTarget
                 << " pada komunitas yang belum diikuti." << endl;
        }
    }
}

// I.S. Terdefinisi listKomunitas k, listMahasiswa l, dan nama komunitas target.
// F.S. Menentukan anggota dengan poin keaktifan tertinggi di komunitas tersebut dan menetapkannya sebagai ketua.
void tentukanKetuaKomunitas(listKomunitas k, listMahasiswa l, string namaKomunitas)
{
    adrKomunitas o = searchKomunitas(k, namaKomunitas);
    if (o == nullptr)
    {
        cout << "Komunitas " << namaKomunitas << " tidak ditemukan." << endl;
    }
    else
    {
        adrMahasiswa calonKetua = nullptr;
        adrRelasi relasiTerbaik = nullptr;
        int poinTertinggi = -1;

        adrMahasiswa p = l.first;
        while (p != nullptr)
        {
            adrRelasi q = p->firstRelasi;
            while (q != nullptr)
            {
                if (q->komunitas == o)
                {
                    if (q->info.poin_keaktifan > poinTertinggi)
                    {
                        poinTertinggi = q->info.poin_keaktifan;
                        calonKetua = p;
                        relasiTerbaik = q;
                    }
                }
                q = q->next;
            }
            p = p->next;
        }

        if (calonKetua == nullptr)
        {
            cout << "Komunitas " << namaKomunitas << " belum memiliki anggota." << endl;
        }
        else
        {
            // Jabatan ketua sebelumnya pada komunitas tersebut disesuaikan menjadi anggota.
            adrMahasiswa mhs = l.first;
            while (mhs != nullptr)
            {
                adrRelasi r = mhs->firstRelasi;
                while (r != nullptr)
                {
                    if (r->komunitas == o && r != relasiTerbaik && r->info.jabatan == "ketua")
                    {
                        r->info.jabatan = "anggota";
                    }
                    r = r->next;
                }
                mhs = mhs->next;
            }

            relasiTerbaik->info.jabatan = "ketua";
            cout << "Ketua komunitas " << o->info.nama << " ditetapkan: "
                 << calonKetua->info.nama << " (NIM: " << calonKetua->info.nim
                 << ") dengan poin keaktifan tertinggi = " << poinTertinggi << "." << endl;
        }
    }
}

// I.S. Terdefinisi listMahasiswa l.
// F.S. Menampilkan rekap jumlah mahasiswa, total poin, rata-rata poin, dan mahasiswa teraktif per angkatan.
void rekapKeaktifanPerAngkatan(listMahasiswa l)
{
    if (isEmptyMahasiswa(l))
    {
        cout << "Data mahasiswa masih kosong." << endl;
    }
    else
    {
        cout << "=== REKAP KEAKTIFAN PER ANGKATAN ===" << endl;
        adrMahasiswa p = l.first;
        while (p != nullptr)
        {
            bool sudahDiproses = false;
            adrMahasiswa prev = l.first;
            while (prev != p && !sudahDiproses)
            {
                if (prev->info.angkatan == p->info.angkatan)
                {
                    sudahDiproses = true;
                }
                prev = prev->next;
            }

            if (!sudahDiproses)
            {
                int jumlahMhs = 0;
                int totalPoinAngkatan = 0;
                int topPoin = -1;
                adrMahasiswa topMhs = nullptr;

                adrMahasiswa curr = p;
                while (curr != nullptr)
                {
                    if (curr->info.angkatan == p->info.angkatan)
                    {
                        jumlahMhs = jumlahMhs + 1;
                        int poinMhs = hitungTotalPoin(curr);
                        totalPoinAngkatan = totalPoinAngkatan + poinMhs;

                        if (poinMhs > topPoin)
                        {
                            topPoin = poinMhs;
                            topMhs = curr;
                        }
                    }
                    curr = curr->next;
                }

                double rataRata = (double)totalPoinAngkatan / jumlahMhs;
                cout << "Angkatan " << p->info.angkatan << ":" << endl;
                cout << "  - Jumlah Mahasiswa : " << jumlahMhs << endl;
                cout << "  - Total Poin       : " << totalPoinAngkatan << endl;
                cout << "  - Rata-rata Poin   : " << rataRata << endl;
                if (topMhs != nullptr)
                {
                    cout << "  - Teraktif         : " << topMhs->info.nama
                         << " (" << topMhs->info.nim << ", " << topPoin << " poin)" << endl;
                }
            }

            p = p->next;
        }
    }
}
