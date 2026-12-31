#include "mhs_ukm.h"

void initSampleData(listMahasiswa &l, listKomunitas &k, adrBST &root)
{
    string nama[5] = {"rafidh", "neza", "andrian", "alin", "davin"};
    string nim[5] = {"30012", "30011", "30013", "30014", "30015"};
    string prodi[5] = {"infor", "bisdig", "infor", "statistik", "infor"};
    int angkatan[5] = {25, 26, 25, 25, 26};

    string namaKom[3] = {"futsal", "osis", "basket"};
    string kode[3] = {"20012", "20011", "20014"};
    string kategori[3] = {"olahraga", "kesiswaan", "olahraga"};

    string jabatan[7] = {"ketua", "staff", "staff", "wakil ketua", "sekretaris", "bendahara", "ketua"};
    int poin[7] = {23, 44, 33, 32, 11, 23, 56};
    string nimRelasi[7] = {"30012", "30012", "30011", "30013", "30014", "30015", "30014"};
    string komRelasi[7] = {"futsal", "osis", "osis", "futsal", "basket", "osis", "osis"};

    for (int i = 0; i < 5; i++)
    {
        addMahasiswa(l, createElmMahasiswa(nama[i], nim[i], prodi[i], angkatan[i]));
    }

    for (int i = 0; i < 3; i++)
    {
        addKomunitas(k, createElmKomunitas(namaKom[i], kode[i], kategori[i]));
    }

    for (int i = 0; i < 7; i++)
    {
        adrMahasiswa p = searchMahasiswa(l, nimRelasi[i]);
        adrKomunitas o = searchKomunitas(k, komRelasi[i]);
        if (p == nullptr)
        {
            cout << "Mahasiswa dengan NIM " << nimRelasi[i] << " tidak ditemukan." << endl;
        }
        else if (o == nullptr)
        {
            cout << "Komunitas dengan nama " << komRelasi[i] << " tidak ditemukan." << endl;
        }
        else if (cekBatasKomunitas(p, o))
        {
            addRelasi(p, createElmRelasi(jabatan[i], poin[i]), o);
        }
    }

    rebuildBST(root, l);
}

void tampilkanMenu()
{
    cout << "\n==================== MENU KEANGGOTAAN UKM ====================" << endl;
    cout << " 1. Tambah Mahasiswa (Parent)" << endl;
    cout << " 2. Tambah Komunitas (Child)" << endl;
    cout << " 3. Tambah Relasi (Mahasiswa Gabung Komunitas)" << endl;
    cout << " 4. Tambah Poin Keaktifan & Update BST" << endl;
    cout << " 5. Hapus Mahasiswa" << endl;
    cout << " 6. Hapus Komunitas" << endl;
    cout << " 7. Hapus Relasi Tertentu" << endl;
    cout << " 8. Tampilkan Mahasiswa -> Komunitas (Parent -> Child)" << endl;
    cout << " 9. Tampilkan Komunitas -> Mahasiswa (Child -> Parent)" << endl;
    cout << "10. Cari Mahasiswa / Komunitas / Cek Relasi" << endl;
    cout << "11. Hitung Jumlah Komunitas (Parent) & Anggota (Child)" << endl;
    cout << "12. Operasi & Traversal BST" << endl;
    cout << "13. Tampilkan 5 Mahasiswa Paling Aktif" << endl;
    cout << "14. Komunitas Anggota Terbanyak per Kategori" << endl;
    cout << "15. [Opsional] Rekomendasi Komunitas Seprodi" << endl;
    cout << "16. [Opsional] Penentuan Ketua Komunitas" << endl;
    cout << "17. [Opsional] Rekap Keaktifan per Angkatan" << endl;
    cout << " 0. Keluar" << endl;
    cout << "Pilihan: ";
}

void menuBST(adrBST &root, listMahasiswa l)
{
    int sub = -1;
    while (sub != 0)
    {
        cout << "\n--- SUBMENU BST ---" << endl;
        cout << "1. Traversal In-Order" << endl;
        cout << "2. Traversal Pre-Order" << endl;
        cout << "3. Traversal Post-Order" << endl;
        cout << "4. Nilai Minimum & Maksimum" << endl;
        cout << "5. Tinggi Pohon & Jumlah Node" << endl;
        cout << "6. Cari Node Berdasarkan Key (Total Poin)" << endl;
        cout << "7. Hapus Node Berdasarkan Key (Total Poin)" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilihan BST: ";
        cin >> sub;

        if (sub == 1)
        {
            cout << "In-Order  : ";
            inOrderBST(root);
            cout << endl;
        }
        else if (sub == 2)
        {
            cout << "Pre-Order : ";
            preOrderBST(root);
            cout << endl;
        }
        else if (sub == 3)
        {
            cout << "Post-Order: ";
            postOrderBST(root);
            cout << endl;
        }
        else if (sub == 4)
        {
            getMinValueBST(root);
            getMaxValueBST(root);
        }
        else if (sub == 5)
        {
            cout << "Jumlah Node BST : " << countNodeBST(root) << endl;
            cout << "Tinggi Pohon BST: " << heightTreeBST(root) << endl;
        }
        else if (sub == 6)
        {
            int key;
            cout << "Masukkan total poin (key) yang dicari: ";
            cin >> key;
            adrBST hasil = searchBST(root, key);
            if (hasil == nullptr)
            {
                cout << "Node dengan total poin " << key << " tidak ditemukan." << endl;
            }
            else
            {
                cout << "Ditemukan: " << hasil->mahasiswa->info.nama
                     << " (NIM: " << hasil->mahasiswa->info.nim
                     << ", Total Poin: " << hasil->totalPoin << ")" << endl;
            }
        }
        else if (sub == 7)
        {
            int key;
            cout << "Masukkan total poin (key) yang akan dihapus: ";
            cin >> key;

            adrBST hasil = searchBST(root, key);
            if (hasil == nullptr)
            {
                cout << "Node dengan total poin " << key << " tidak ditemukan." << endl;
            }
            else
            {
                
                adrMahasiswa mhsTarget = hasil->mahasiswa;
                string namaTarget = mhsTarget->info.nama;
                string nimTarget = mhsTarget->info.nim;

                deleteMahasiswaBST(root, mhsTarget, key);
                deleteMahasiswa(l, nimTarget);

                cout << "Node BST dan data mahasiswa " << namaTarget
                     << " (NIM: " << nimTarget << ", Total Poin: " << key
                     << ") berhasil dihapus dari BST dan MLL." << endl;
            }
        }
    }
}

int main()
{
    listMahasiswa l;
    listKomunitas k;
    adrBST root = nullptr;

    createListMahasiswa(l);
    createListKomunitas(k);
    initSampleData(l, k, root);

    int pilihan = -1;
    while (pilihan != 0)
    {
        tampilkanMenu();
        cin >> pilihan;

        if (pilihan == 1)
        {
            string nama, nim, prodi;
            int angkatan;
            cout << "Masukkan nama mahasiswa : ";
            getline(cin >> ws, nama);
            cout << "Masukkan NIM mahasiswa  : ";
            getline(cin >> ws, nim);
            cout << "Masukkan prodi mahasiswa: ";
            getline(cin >> ws, prodi);
            cout << "Masukkan angkatan       : ";
            cin >> angkatan;

            if (searchMahasiswa(l, nim) != nullptr)
            {
                cout << "Gagal: NIM " << nim << " sudah terdaftar." << endl;
            }
            else
            {
                adrMahasiswa mhs = createElmMahasiswa(nama, nim, prodi, angkatan);
                addMahasiswa(l, mhs);
                insertBST(root, createElmBST(mhs, 0));
                cout << "Mahasiswa berhasil ditambahkan." << endl;
            }
        }
        else if (pilihan == 2)
        {
            string namaKom, kode, kategori;
            cout << "Masukkan nama komunitas    : ";
            getline(cin >> ws, namaKom);
            cout << "Masukkan kode komunitas    : ";
            getline(cin >> ws, kode);
            cout << "Masukkan kategori komunitas: ";
            getline(cin >> ws, kategori);

            if (searchKomunitas(k, namaKom) != nullptr)
            {
                cout << "Gagal: Komunitas " << namaKom << " sudah terdaftar." << endl;
            }
            else
            {
                addKomunitas(k, createElmKomunitas(namaKom, kode, kategori));
                cout << "Komunitas berhasil ditambahkan." << endl;
            }
        }
        else if (pilihan == 3)
        {
            string nim, namaKom, jabatan;
            int poin;
            cout << "Masukkan NIM mahasiswa  : ";
            getline(cin >> ws, nim);
            cout << "Masukkan nama komunitas : ";
            getline(cin >> ws, namaKom);

            adrMahasiswa p = searchMahasiswa(l, nim);
            adrKomunitas o = searchKomunitas(k, namaKom);
            if (p == nullptr)
            {
                cout << "Mahasiswa dengan NIM " << nim << " tidak ditemukan." << endl;
            }
            else if (o == nullptr)
            {
                cout << "Komunitas " << namaKom << " tidak ditemukan." << endl;
            }
            else if (cekBatasKomunitas(p, o))
            {
                cout << "Masukkan jabatan        : ";
                getline(cin >> ws, jabatan);
                cout << "Masukkan poin keaktifan : ";
                cin >> poin;

                int oldTotal = hitungTotalPoin(p);
                addRelasi(p, createElmRelasi(jabatan, poin), o);
                int newTotal = hitungTotalPoin(p);
                deleteMahasiswaBST(root, p, oldTotal);
                insertBST(root, createElmBST(p, newTotal));
                cout << "Relasi berhasil ditambahkan dan BST diperbarui." << endl;
            }
        }
        else if (pilihan == 4)
        {
            string nim, namaKom;
            int tambahan;
            cout << "Masukkan NIM mahasiswa  : ";
            getline(cin >> ws, nim);
            cout << "Masukkan nama komunitas : ";
            getline(cin >> ws, namaKom);
            cout << "Masukkan tambahan poin  : ";
            cin >> tambahan;

            tambahPoinKeaktifan(l, k, root, nim, namaKom, tambahan);
        }
        else if (pilihan == 5)
        {
            string nim;
            cout << "Masukkan NIM mahasiswa yang akan dihapus: ";
            getline(cin >> ws, nim);

            adrMahasiswa p = searchMahasiswa(l, nim);
            if (p == nullptr)
            {
                cout << "Mahasiswa dengan NIM " << nim << " tidak ditemukan." << endl;
            }
            else
            {
                int oldTotal = hitungTotalPoin(p);
                deleteMahasiswaBST(root, p, oldTotal);
                deleteMahasiswa(l, nim);
                cout << "Mahasiswa berhasil dihapus beserta relasi dan node BST-nya." << endl;
            }
        }
        else if (pilihan == 6)
        {
            string namaKom;
            cout << "Masukkan nama komunitas yang akan dihapus: ";
            getline(cin >> ws, namaKom);

            if (searchKomunitas(k, namaKom) == nullptr)
            {
                cout << "Komunitas " << namaKom << " tidak ditemukan." << endl;
            }
            else
            {
                deleteKomunitas(k, l, namaKom);
                rebuildBST(root, l);
                cout << "Komunitas dan relasinya berhasil dihapus, BST diperbarui." << endl;
            }
        }
        else if (pilihan == 7)
        {
            string nim, namaKom;
            cout << "Masukkan NIM mahasiswa  : ";
            getline(cin >> ws, nim);
            cout << "Masukkan nama komunitas : ";
            getline(cin >> ws, namaKom);

            adrMahasiswa p = searchMahasiswa(l, nim);
            adrKomunitas o = searchKomunitas(k, namaKom);
            if (p == nullptr)
            {
                cout << "Mahasiswa dengan NIM " << nim << " tidak ditemukan." << endl;
            }
            else if (o == nullptr)
            {
                cout << "Komunitas " << namaKom << " tidak ditemukan." << endl;
            }
            else if (!isSudahBergabung(p, o))
            {
                cout << "Mahasiswa tersebut tidak tergabung di komunitas " << namaKom << "." << endl;
            }
            else
            {
                int oldTotal = hitungTotalPoin(p);
                deleteRelasi(p, o);
                int newTotal = hitungTotalPoin(p);
                deleteMahasiswaBST(root, p, oldTotal);
                insertBST(root, createElmBST(p, newTotal));
                cout << "Relasi berhasil dihapus dan BST diperbarui." << endl;
            }
        }
        else if (pilihan == 8)
        {
            cout << "\n[DAFTAR MAHASISWA & KOMUNITAS]" << endl;
            displayList(l);
        }
        else if (pilihan == 9)
        {
            cout << "\n[DAFTAR KOMUNITAS & ANGGOTA]" << endl;
            displayKomunitasWithMahasiswa(k, l);
        }
        else if (pilihan == 10)
        {
            int sub;
            cout << "1. Cari Mahasiswa\n2. Cari Komunitas\n3. Cek Relasi Mahasiswa & Komunitas\nPilih: ";
            cin >> sub;
            if (sub == 1)
            {
                string nim;
                cout << "Masukkan NIM: ";
                getline(cin >> ws, nim);
                adrMahasiswa p = searchMahasiswa(l, nim);
                if (p == nullptr)
                {
                    cout << "Mahasiswa tidak ditemukan." << endl;
                }
                else
                {
                    cout << "Ditemukan: " << p->info.nama << " | Prodi: " << p->info.prodi
                         << " | Angkatan: " << p->info.angkatan
                         << " | Total Poin: " << hitungTotalPoin(p) << endl;
                }
            }
            else if (sub == 2)
            {
                string namaKom;
                cout << "Masukkan nama komunitas: ";
                getline(cin >> ws, namaKom);
                adrKomunitas o = searchKomunitas(k, namaKom);
                if (o == nullptr)
                {
                    cout << "Komunitas tidak ditemukan." << endl;
                }
                else
                {
                    cout << "Ditemukan: " << o->info.nama << " | Kode: " << o->info.kode
                         << " | Kategori: " << o->info.kategori << endl;
                }
            }
            else if (sub == 3)
            {
                string nim, namaKom;
                cout << "Masukkan NIM mahasiswa  : ";
                getline(cin >> ws, nim);
                cout << "Masukkan nama komunitas : ";
                getline(cin >> ws, namaKom);
                adrMahasiswa p = searchMahasiswa(l, nim);
                adrKomunitas o = searchKomunitas(k, namaKom);
                if (p == nullptr || o == nullptr)
                {
                    cout << "Mahasiswa atau komunitas tidak ditemukan." << endl;
                }
                else if (isSudahBergabung(p, o))
                {
                    cout << p->info.nama << " SUDAH berelasi dengan " << o->info.nama << "." << endl;
                }
                else
                {
                    cout << p->info.nama << " BELUM berelasi dengan " << o->info.nama << "." << endl;
                }
            }
        }
        else if (pilihan == 11)
        {
            string nim, namaKom;
            cout << "Masukkan NIM mahasiswa  : ";
            getline(cin >> ws, nim);
            countChildFromParent(l, nim);

            cout << "Masukkan nama komunitas : ";
            getline(cin >> ws, namaKom);
            countParentFromChild(k, l, namaKom);
        }
        else if (pilihan == 12)
        {
            menuBST(root, l);
        }
        else if (pilihan == 13)
        {
            cout << "\n[5 MAHASISWA PALING AKTIF]" << endl;
            if (root == nullptr)
            {
                cout << "Data BST masih kosong." << endl;
            }
            else
            {
                int jumlah = 0;
                tampilkan5Mahasiswa(root, jumlah);
            }
        }
        else if (pilihan == 14)
        {
            cout << "\n[KOMUNITAS ANGGOTA TERBANYAK PER KATEGORI]" << endl;
            komunitasAnggotaTerbanyak(k, l);
        }
        else if (pilihan == 15)
        {
            string nim;
            cout << "Masukkan NIM mahasiswa: ";
            getline(cin >> ws, nim);
            rekomendasiKomunitasSeprodi(k, l, nim);
        }
        else if (pilihan == 16)
        {
            string namaKom;
            cout << "Masukkan nama komunitas: ";
            getline(cin >> ws, namaKom);
            tentukanKetuaKomunitas(k, l, namaKom);
        }
        else if (pilihan == 17)
        {
            rekapKeaktifanPerAngkatan(l);
        }
        else if (pilihan == 0)
        {
            clearBST(root);
            cout << "Keluar dari program." << endl;
        }
        else
        {
            cout << "Pilihan tidak valid." << endl;
        }
    }

    return 0;
}
