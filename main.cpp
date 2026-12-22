#include "mhs_ukm.h"

int main(){
    int angkatan,poin;
    listMahasiswa l;
    listKomunitas k;
    adrMahasiswa p;
    adrKomunitas adrKom;
    adrRelasi q;
    string nim,nama,prodi;
    string kode, nama_komunitas, kategori;
    string jabatan;

    createListMahasiswa(l);
    createListKomunitas(k);

    cout << "[INPUT MAHASISWA]" << endl;

    for (size_t i = 0; i < 5; i++)
    {
        cout << "\nMasukkan nama mahasiswa: " ;
        cin >> nama; 
        cout << "Masukkan nim mahasiswa: " ;
        cin >> nim; 
        cout << "Masukkan prodi mahasiswa: " ;
        cin >> prodi; 
        cout << "Masukkan angkatan mahasiswa: " ;
        cin >> angkatan; 
        p = createElmMahasiswa(nama,nim, prodi, angkatan);
        addMahasiswa(l,p);
    }


    cout << "[INPUT KOMUNITAS]" << endl;

    for (size_t i = 0; i < 2; i++)
    {
        cout << "\nMasukkan nama Komunitas: " ;
        cin >> nama_komunitas; 
        cout << "Masukkan kode Komunitas: " ;
        cin >> kode; 
        cout << "Masukkan kategori Komunitas: " ;
        cin >> kategori; 
        adrKom = createElmKomunitas(nama_komunitas,kode, kategori);
        addKomunitas(k,adrKom);
    }
    
   cout << "[INPUT RELASI]" << endl;

    for (size_t i = 0; i < 4; i++)
    {
        cout << "\nRelasi ke-" << i + 1 << endl;
        cout << "\nMasukkan nama jabatan: ";
        cin >> jabatan;
        cout << "Masukkan poin keaktifan: ";
        cin >> poin;
        cout << "Masukkan nim mahasiswa yang ingin diinputkan: ";
        cin >> nim;
        cout << "Masukkan nama komunitas yang diinginkan: ";
        cin >> nama_komunitas;

        p = searchMahasiswa(l, nim);
        adrKom = searchKomunitas(k, nama_komunitas);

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
            q = createElmRelasi(jabatan, poin);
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
    
}