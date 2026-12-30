#include "mhs_ukm.h"

void createListMahasiswa(listMahasiswa &l)
{
    l.first = nullptr;
    l.last = nullptr;
}

void createListKomunitas(listKomunitas &l)
{
    l.first = nullptr;
    l.last = nullptr;
}

bool isEmptyMahasiswa(listMahasiswa l)
{
    return l.first == nullptr && l.last == nullptr;
}

bool isEmptyKomunitas(listKomunitas k)
{
    return k.first == nullptr && k.last == nullptr;
}

bool isEmptyRelasi(adrMahasiswa p)
{
    return p->firstRelasi == nullptr;
}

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

adrBST createElmBST(adrMahasiswa p, int total)
{
    adrBST baru = new elmBST;

    baru->mahasiswa = p;
    baru->totalPoin = total;
    baru->left = nullptr;
    baru->right = nullptr;

    return baru;
}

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

static adrBST findMinNodeBST(adrBST root)
{
    adrBST p = root;
    while (p != nullptr && p->left != nullptr)
    {
        p = p->left;
    }
    return p;
}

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

void deleteNodeBST(adrBST &root, int key)
{
    removeNodeBST(root, key, nullptr, false);
}

void deleteMahasiswaBST(adrBST &root, adrMahasiswa mhs, int oldTotalPoin)
{
    removeNodeBST(root, oldTotalPoin, mhs, true);
}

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

int countNodeBST(adrBST root)
{
    int count = 0;
    if (root != nullptr)
    {
        count = 1 + countNodeBST(root->left) + countNodeBST(root->right);
    }
    return count;
}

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

void inOrderBST(adrBST root)
{
    if (root != nullptr)
    {
        inOrderBST(root->left);
        cout << root->mahasiswa->info.nama << "(" << root->totalPoin << ") ";
        inOrderBST(root->right);
    }
}

void preOrderBST(adrBST root)
{
    if (root != nullptr)
    {
        cout << root->mahasiswa->info.nama << "(" << root->totalPoin << ") ";
        preOrderBST(root->left);
        preOrderBST(root->right);
    }
}

void postOrderBST(adrBST root)
{
    if (root != nullptr)
    {
        postOrderBST(root->left);
        postOrderBST(root->right);
        cout << root->mahasiswa->info.nama << "(" << root->totalPoin << ") ";
    }
}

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
