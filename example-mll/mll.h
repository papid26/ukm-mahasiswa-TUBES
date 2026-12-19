#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
using namespace std;

typedef struct elmStudent *adrStudent;
typedef struct elmCourse *adrCourse;

struct Student
{
    string nama;
    string nim;
};

struct Course
{
    string nama;
    string kode;
};

struct elmStudent
{
    Student info;
    adrStudent next;
    adrStudent prev;
    adrCourse firstcourse;
};

struct elmCourse
{
    Course info;
    adrCourse next;
    adrCourse prev;
};


struct listStudent
{
    adrStudent first;
    adrStudent last;
};


void createListStudent(listStudent &l);
bool isEmptyStudent(listStudent l);
bool isEmptyCourse(adrStudent p);
adrStudent createElmStudent(string nama, string nim);
adrCourse createElmCourse(string nama,string kode);
void addStudent(listStudent &l,adrStudent p);
void addCourse(adrStudent &p, adrCourse q);
adrStudent searchStudent(listStudent l,string nim);
void displayList(listStudent l);


#endif

// adrCourse searchCourse(adrStudent p,string kode);
// void addCourseToAllStudent(listStudent l,string nama, string kode);
// void removeCourseFromAllStudent(listStudent l,string kode);
// int countCourse(adrStudent p);
// adrStudent getTopStudent(listStudent l);



