# Topik 9 — Keanggotaan Komunitas Kampus (MLL-01)

## Deskripsi:
Mahasiswa dapat bergabung dengan banyak komunitas/UKM, dan satu komunitas memiliki banyak anggota.

## Struktur data:
- Parent: Mahasiswa (NIM, nama, prodi, angkatan). 
- Child: Komunitas (kode,nama, kategori). 
- Relasi: list relasi di dalam parent (menyimpan jabatan dan poin keaktifan).
- BST: Peringkat mahasiswa dengan key total poin keaktifan.

## Fungsionalitas Khusus
1. Menambah poin keaktifan mahasiswa di komunitas tertentu dan memperbarui BST.
2. Menampilkan 5 mahasiswa paling aktif.
3. Menampilkan komunitas dengan anggota terbanyak per kategori.
4. Membatasi satu mahasiswa maksimal bergabung dengan 3 komunitas.

## Fungsionalitas Opsional
1. Rekomendasi komunitas yang banyak diikuti mahasiswa seprodi.
2. Penentuan ketua komunitas dari anggota dengan poin tertinggi.
3. Rekap keaktifan per angkatan.





# PENTING! - Ketentuan umum yang berlaku pada setiap topik
Setiap topik wajib memakai dua struktur data: Binary Search Tree (BST) dan Multi Linked-List (MLL) dengan model yang sudah ditetapkan (MLL-00, MLL-01, atau MLL-02). Fungsionalitas di bawah ini berlaku umum untuk semua topik, sedangkan fungsionalitas khusus dicantumkan per topik.

## Fungsi umum MLL
1. Menambah elemen parent, child, dan relasi (cara insert harus berbeda antar-list, misalnya insert first dan insert last).
2. Menghapus elemen parent beserta relasinya, menghapus elemen child beserta relasinya, dan menghapus relasi tertentu.
3. Mencari elemen parent, elemen child, serta mengecek apakah dua elemen saling berelasi.
4. Menampilkan seluruh parent beserta child-nya, dan seluruh child beserta parent-nya.
5. Menghitung jumlah child dari parent tertentu dan jumlah parent dari child tertentu.

## Fungsi umum BST
1. Insert node berdasarkan key yang ditentukan pada tiap topik.
2. Mencari node berdasarkan key.
3. Menghapus node (kasus daun, satu anak, dan dua anak).
4. Traversal in-order, pre-order, dan post-order.
5. Menampilkan nilai minimum, maksimum, tinggi pohon, dan jumlah node.

## Batasan Teknis (Restriction)
1. ADT dasar list tidak boleh dimodifikasi; 
2. tidak boleh ada break/return di dalam perulangan; 
3. semua subprogram berparameter (tanpa variabel global) dan dilengkapi I.S./F.S.;
4. library yang boleh dipakai hanya untuk I/O, string, boolean, dan random number.

## Ruang Eksplorasi
Setiap topik dilengkapi 2–3 fungsionalitas saran yang sifatnya opsional. Saran tersebut tidak membatasi eksplorasi: kelompok dipersilakan menambah fitur lain
sesuai kreativitas masing-masing, selama fungsionalitas umum dan khusus tetap terpenuhi. Kelompok juga dipersilakan membuat antarmuka (UI) yang lebih menarik, Daftar Topik Tugas Besar Struktur Data Page 1 of 10 misalnya menu interaktif, tampilan tabel yang rapi di konsol, atau UI grafis. Jika UI membutuhkan library di luar ketentuan, konsultasikan terlebih dahulu dengan dosen pengampu.

# Interpretasi MLL-01
```text
                              List Parent
┌────┐    ┌────┬───┬──┐     ┌────┬───┬──┐     ┌────┬───┬──┐     ┌────┬───┬──┐
│    │───►│ P1 │   │  │────►│ P2 │   │  │────►│ P3 │   │  │────►│ P4 │   │  │
└────┘    └────┴─┬─┴──┘     └────┴─┬─┴──┘     └────┴───┴──┘     └────┴─┬─┴──┘
                 │                 │                                   │
                 ▼                 ▼                                   ▼
               ┌───┐             ┌───┐                               ┌───┐
            ┌──┤   │       ┌─────┤   │                   ┌───────────┤   │
            │  ├───┤       │     ├───┤                   │           ├───┤
            │  └─┬─┘       │     └───┘                   │           └─┬─┘
            │    │         │                             │             │
            │    ▼         │                             │             ▼
            │  ┌───┐       │                             │           ┌───┐
            │  │   ├───────┼─┐                           │           │   ├──┐
            │  ├───┤       │ │                           │           ├───┤  │
            │  └─┬─┘       │ │                           │           └───┘  │
            │    │         │ │                           │                  │
            │    ▼         │ │                           │                  │
            │  ┌───┐       │ │                           │                  │
            │  │   ├───────┼─┼────────────┐              │                  │
            │  ├───┤       │ │            │              │                  │
            │  └───┘       │ │            │              │                  │
            ▼              ▼ ▼            ▼              ▼                  ▼
┌────┐    ┌────┬──┐      ┌────┬──┐      ┌────┬──┐      ┌────┬──┐      ┌────┬──┐
│    │───►│ M1 │  │─────►│ M2 │  │─────►│ M3 │  │─────►│ M4 │  │─────►│ M5 │  │
└────┘    └────┴──┘      └────┴──┘      └────┴──┘      └────┴──┘      └────┴──┘
                                 List Child
 ```