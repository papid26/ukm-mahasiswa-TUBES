#include "mll.h"

void createListStudent(listStudent &l){
    l.first = nullptr;
    l.last = nullptr;
}

bool isEmptyStudent(listStudent l){
    return l.first == nullptr && l.last == nullptr;
}


bool isEmptyCourse(adrStudent p){
    return p->firstcourse == nullptr;
}

adrStudent createElmStudent(string nama, string nim){
    adrStudent p = new elmStudent;

    p->info.nama = nama;
    p->info.nim = nim;
    p->next = nullptr;
    p->prev = nullptr;

    return p;
}

adrCourse createElmCourse(string nama,string kode){
    adrCourse p = new elmCourse;

    p->info.nama = nama;
    p->info.kode = kode;
    p->next = nullptr;
    p->prev = nullptr;

    return p;
}

void addStudent(listStudent &l,adrStudent p){
    if (isEmptyStudent(l))
    {
        l.first = p;
        l.last = p;
    } else {
        p->prev = l.last;
        l.last->next = p;
        l.last = p;
    }
    
}

void addCourse(adrStudent &p, adrCourse q){
    adrCourse temp;

    if (isEmptyCourse(p))
    {
        p->firstcourse = q;
    } else {
        temp = p->firstcourse;
        while (temp != nullptr && temp->next != nullptr)
        {
            temp = temp->next;
        }
        temp->next = q;
        q->prev = temp;
        
    }
    
}

adrStudent searchStudent(listStudent l,string nim){
    adrStudent p,m;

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

void displayList(listStudent l){
    adrStudent p;
    adrCourse q;

    p = l.first;

    while (p != nullptr)
    {
        cout << "Mahasiswa: "<< p->info.nama << " (" << p->info.nim << ") " << endl;
        cout << "Mata kuliah: " << endl ;

        q = p->firstcourse;
        while (q != nullptr)
        {
            cout << q->info.nama << " " << endl;
            q = q->next;
        }
        
        cout << endl;
        p = p->next;
    }
    
}

// adrCourse searchCourse(adrStudent p, string kode){
//     adrCourse q,m;

//     q = p->firstcourse;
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

// adrStudent getTopStudent(listStudent l){
//     adrStudent p,pmax;
//     p = l.first;
//     int count;

//     count = countCourse(p);

//     while (p != nullptr)
//     {
//         if (countCourse(p) > count)
//         {
//             pmax = p;
//             count = countCourse(p);
//         }
        
//         p = p->next;
//     }
//     return pmax;
    
// }

// int countCourse(adrStudent p){
//     int count = 0;
//     adrCourse q;

//     q = p->firstcourse;
//     while (q != nullptr)
//     {
//         count = count + 1;
//         q = q->next;
//     }
//     return count;
    
// }




