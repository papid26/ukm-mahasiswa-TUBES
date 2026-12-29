#include "mhs_ukm.h"

int main(){
    string nama[5] = {"rafidh","neza","andrian", "alin", "davin"};
    string nim[5] = {"30012", "30011","30013", "30014", "30015"};
    string prodi[5] = {"infor", "bisdig","infor", "statistik", "infor"};
    int angkatan[5] = {25,26,25,25,26};

    string nama_komunitas[3] = {"futsal", "osis","basket"};
    string kode[3] = {"20012", "20011","20014"};
    string kategori[3] = {"olahraga", "kesiswaan","olahraga"};

    string jabatan[7] = {"ketua", "staff","staff","wakil ketua","sekretaris", "bendahara","ketua"};
    int poin[7] = {23,44,33,32,11,23,56};
    string nim_relasi[7] = {"30012", "30012","30011","30013","30014","30015","30014"};
    string komunitas_relasi[7] = {"futsal", "osis", "osis","futsal","basket", "osis", "osis"};

    // int angkatan,poin;
    listMahasiswa l;
    listKomunitas k;
    adrMahasiswa p;
    adrKomunitas adrKom;
    adrRelasi q;
    int pilihan;

    // string nim,nama,prodi;
    // string kode, nama_komunitas, kategori;
    // string jabatan;

    createListMahasiswa(l);
    createListKomunitas(k);

    cout << "[INPUT MAHASISWA]" << endl;

    for (size_t i = 0; i < 5; i++)
    {
        // cout << "\nMasukkan nama mahasiswa: " ;
        // cin >> nama; 
        // cout << "Masukkan nim mahasiswa: " ;
        // cin >> nim; 
        // cout << "Masukkan prodi mahasiswa: " ;
        // cin >> prodi; 
        // cout << "Masukkan angkatan mahasiswa: " ;
        // cin >> angkatan; 
        // p = createElmMahasiswa(nama,nim, prodi, angkatan);
        p = createElmMahasiswa(nama[i],nim[i], prodi[i], angkatan[i]);
        addMahasiswa(l,p);
    }


    cout << "[INPUT KOMUNITAS]" << endl;

    for (size_t i = 0; i < 3; i++)
    {
        // cout << "\nMasukkan nama Komunitas: " ;
        // cin >> nama_komunitas; 
        // cout << "Masukkan kode Komunitas: " ;
        // cin >> kode; 
        // cout << "Masukkan kategori Komunitas: " ;
        // cin >> kategori; 
        // adrKom = createElmKomunitas(nama_komunitas,kode, kategori);
        adrKom = createElmKomunitas(nama_komunitas[i],kode[i], kategori[i]);
        addKomunitas(k,adrKom);
    }
    
   cout << "[INPUT RELASI]" << endl;

    for (size_t i = 0; i < 7; i++)
    {
        // cout << "\nRelasi ke-" << i + 1 << endl;
        // cout << "\nMasukkan nama jabatan: ";
        // cin >> jabatan;
        // cout << "Masukkan poin keaktifan: ";
        // cin >> poin;
        // cout << "Masukkan nim mahasiswa yang ingin diinputkan: ";
        // cin >> nim;
        // cout << "Masukkan nama komunitas yang diinginkan: ";
        // cin >> nama_komunitas;

        q = createElmRelasi(jabatan[i], poin[i]);
        // p = searchMahasiswa(l, nim);
        p = searchMahasiswa(l, nim_relasi[i]);
        // adrKom = searchKomunitas(k, nama_komunitas);
        adrKom = searchKomunitas(k, komunitas_relasi[i]);

        if (p == nullptr)
        {
            cout << "Mahasiswa dengan nim " << nim << " tidak ditemukan" << endl;
        }
        else if (adrKom == nullptr)
        {
            cout << "Komunitas dengan nama " << nama_komunitas << " tidak ditemukan" << endl;
        }
        else if (cekBatasKomunitas(p, adrKom))
        {
            q = createElmRelasi(jabatan[i], poin[i]);
            addRelasi(p, q, adrKom);
        }
    }
    
    displayList(l);

    adrBST root = nullptr;
    adrMahasiswa temp = l.first;

    while (temp != nullptr) {
        int total = hitungTotalPoin(temp);
        adrBST baru = createElmBST(temp, total);
        insertBST(root, baru);
        temp = temp->next;
    }

    cout << "\n[5 MAHASISWA PALING AKTIF]" << endl;
    int jumlah = 0;
    tampilkan5Mahasiswa(root, jumlah);

    cout << "\n[KOMUNITAS DENGAN ANGGOTA TERBANYAK]" << endl;

    komunitasAnggotaTerbanyak(k,l);

    
    bool hapus = true;

    while (hapus)
    {
        cout << "[------------ MENU -----------]" << endl;
        cout << "[1.--- DELETE MAHASISWA ------]" << endl;
        cout << "[2.--- DELETE KOMUNITAS ------]" << endl;
        cout << "[3.----- DELETE RELASI -------]" << endl;
        cout << "[0.--------- KELUAR ----------]\n" << endl;

        cin >> pilihan ;

        string nim_M,nama_K;

        if (pilihan == 1)
        {
            cout << "Inputkan NIM Mahasiswa: ";
            cin >> nim_M;
            deleteMahasiswa(l,nim_M);

        } else if (pilihan == 2)
        {
            cout << "Inputkan nama Komunitas: ";
            cin >> nama_K;
            deleteKomunitas(k,l,nama_K);

        } else if (pilihan == 3)
        {
            cout << "Inputkan";
        } else if (pilihan == 0)
        {
            hapus = false;
        }
        
    }

    displayList(l);
    

}