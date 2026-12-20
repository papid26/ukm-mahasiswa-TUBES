#include "mhs_ukm.h"

int main(){
    int angkatan,poin;
    listMahasiswa l;
    adrMahasiswa p;
    adrRelasi q;
    string nim,nama,prodi;
    string kode, nama_komunitas, kategori;
    string jabatan;

    createListMahasiswa(l);

    cout << "[INPUT MAHASISWA]" << endl;

    for (size_t i = 0; i < 2; i++)
    {
        cout << "Masukkan nama mahasiswa: " ;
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
    
    cout << "[INPUT Jabatan]" << endl;
    
    for (size_t i = 0; i < 4; i++)
    {
        cout << "Masukkan nama Jabatan: ";
        cin >> jabatan;
        cout << "Masukkan poin keaktifan: ";
        cin >> poin;
        cout << "Masukkan nim mahasiswa yang ingin diinputkan: ";
        cin >> nim;

        q = createElmRelasi(jabatan, poin);
        p = searchMahasiswa(l, nim);

         if (p == nullptr)
        {
            cout << "Mahasiswa dengan nim " << nim << " tidak ditemukan" << endl;
            continue;
        }
        
        addRelasi(p,q);
    }

    displayList(l);

    

    // q = createElmCourse("alpro", "A102");
    // p = searchMahasiswa(l, "10301");
    // addCourse(p,q);
    // q = createElmCourse("probabilitas", "A103");
    // p = searchMahasiswa(l, "10302");
    // addCourse(p,q);
    // q = createElmCourse("english", "A104");
    // p = searchMahasiswa(l, "10303");
    // addCourse(p,q);
    // q = createElmCourse("alpro", "A102");
    // p = searchMahasiswa(l, "10302");
    // addCourse(p,q);

    // displayList(l);


    // p = searchMahasiswa(l, "10301");
    // q = searchCourse(p, "A101");


    // if (p != nullptr && q != nullptr) {
    //     cout << "mahasiswa " << p->info.nama << " mengambil mata kuliah " << q->info.nama << endl;
    // } else {
    //     cout << "Data mahasiswa / Matkol tidak ditemukan" << endl;
    // }

    // p = getTopMahasiswa(l);
    // if (p != nullptr) {
    //     cout << "Mahasiswa top: " << p->info.nama << " (" << countCourse(p) << " mata kuliah)" << endl;
    // }


}