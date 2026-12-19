#include "mll.h"

int main(){
    listStudent l;
    adrStudent p;
    adrCourse q;
    string nim,nama,kode;

    createListStudent(l);

    cout << "[INPUT MAHASISWA]" << endl;

    for (size_t i = 0; i < 3; i++)
    {
        cout << "Masukkan nama mahasiswa: " ;
        cin >> nama; 
        cout << "Masukkan nim mahasiswa: " ;
        cin >> nim; 
        p = createElmStudent(nama,nim);
        addStudent(l,p);
    }
    
    cout << "[INPUT MATAKULIAH]" << endl;
    
    for (size_t i = 0; i < 4; i++)
    {
        cout << "Masukkan nama mata kuliah: ";
        cin >> nama;
        cout << "Masukkan kode mata kuliah: ";
        cin >> kode;
        cout << "Masukkan nim mahasiswa yang ingin diinputkan: ";
        cin >> nim;
        q = createElmCourse(nama,kode);
        p = searchStudent(l, nim);
        addCourse(p,q);
    }

    displayList(l);

    

    // q = createElmCourse("alpro", "A102");
    // p = searchStudent(l, "10301");
    // addCourse(p,q);
    // q = createElmCourse("probabilitas", "A103");
    // p = searchStudent(l, "10302");
    // addCourse(p,q);
    // q = createElmCourse("english", "A104");
    // p = searchStudent(l, "10303");
    // addCourse(p,q);
    // q = createElmCourse("alpro", "A102");
    // p = searchStudent(l, "10302");
    // addCourse(p,q);

    // displayList(l);


    // p = searchStudent(l, "10301");
    // q = searchCourse(p, "A101");


    // if (p != nullptr && q != nullptr) {
    //     cout << "mahasiswa " << p->info.nama << " mengambil mata kuliah " << q->info.nama << endl;
    // } else {
    //     cout << "Data mahasiswa / Matkol tidak ditemukan" << endl;
    // }

    // p = getTopStudent(l);
    // if (p != nullptr) {
    //     cout << "Mahasiswa top: " << p->info.nama << " (" << countCourse(p) << " mata kuliah)" << endl;
    // }


}