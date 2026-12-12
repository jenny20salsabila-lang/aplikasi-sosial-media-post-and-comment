# Social Media Post & Comment Management

**Tugas Besar Mata Kuliah Struktur Data (C++)**

Aplikasi berbasis console untuk mengelola postingan dan komentar media sosial menggunakan struktur data **Multi Linked List model List to List**. Post berperan sebagai Parent dan Comment sebagai Child. Setiap Post memiliki pointer `firstComment` yang menghubungkan postingan dengan daftar komentar miliknya.

## Anggota Kelompok
1. Jenny Salsabila - 103032500122 (IT-49-01)
2. Ranindya Amalia Syahira - 103032500020 (IT-49-01)

## Fitur Program
### 1. Pengelolaan Post
- Menambahkan Post dengan ID otomatis.
- Menghapus Post beserta seluruh Comment yang terhubung.
- Mencari Post berdasarkan ID.
- Menampilkan seluruh Post.
- Memperbarui caption Post.
- Menambahkan 1 Likes pada Post.

### 2. Pengelolaan Comment
- Menambahkan Comment pada Post yang dipilih dengan ID otomatis.
- Menghapus Comment berdasarkan ID.
- Mencari Comment berdasarkan ID pada Post tertentu.
- Menampilkan seluruh Comment pada Post yang dipilih.
- Memperbarui isi Comment.
- Menambahkan 1 Likes pada Comment.

### 3. Tampilan dan Statistik
- Menampilkan seluruh Post beserta Comment masing-masing.
- Menghitung total Post.
- Menghitung total seluruh Comment.
- Menampilkan Post dengan jumlah Likes terbanyak.
- Menampilkan Post dengan jumlah Comment terbanyak.

### 4. Sorting Berdasarkan Likes
- Mengurutkan Post berdasarkan jumlah Likes dari terbesar ke terkecil.
- Mengurutkan Comment berdasarkan jumlah Likes dari terbesar ke terkecil pada Post yang dipilih.

## Struktur Data
Program menggunakan Multi Linked List dengan model List to List, yaitu:
- **Parent List:** Menyimpan kumpulan data Post.
- **Child List:** Menyimpan kumpulan data Comment yang terhubung dengan masing-masing Post.

Deklarasi struktur data yang digunakan:
```cpp
#include <string>
using namespace std;
typedef struct Comment* adrComment;
typedef struct Post* adrPost;

struct Comment {
    int idComment;
    string username;
    string isiKomentar;
    int jumlahLikes;
    adrComment next;
};

struct Post {
    int idPost;
    string caption;
    int jumlahLikes;
    adrComment firstComment;
    adrPost next;
};
```
Pointer `firstPost` digunakan sebagai awal Parent List, sedangkan `firstComment` digunakan untuk menghubungkan Post dengan Child List miliknya.

## Struktur File
Program terdiri dari empat file utama:

- **tubes.h**: Berisi deklarasi tipe data, struktur Post dan Comment, serta prototype fungsi dan prosedur.
- **tubes.cpp**: Berisi implementasi operasi Multi Linked List, seperti tambah, hapus, cari, update, tampil, statistik, dan sorting.
- **alatbantu.cpp**: Berisi fungsi bantuan untuk input, pembuatan ID otomatis, dan pengisian data dummy.
- **main.cpp**: Berisi fungsi utama program serta pengaturan menu Post, Comment, Statistik, dan Sorting.

## Data Awal Program
Saat pertama kali dijalankan, program secara otomatis memasukkan data dummy menggunakan fungsi `dummyData()`.
Data awal terdiri dari:
- 7 Post.
- 14 Comment.

Data tersebut digunakan sebagai contoh untuk mencoba fitur pengelolaan postingan, komentar, statistik, dan sorting.


## Cara Menjalankan Program
Pastikan compiler C++ seperti GCC sudah tersedia.
**1. Kompilasi program**

```bash
g++ main.cpp tubes.cpp alatbantu.cpp -o socialmedia
```

**2. Menjalankan program di Linux**

```bash
./socialmedia
```

**3. Menjalankan program di Windows (CMD)**

```bash
socialmedia.exe
```

**4. Menjalankan program di Windows (PowerShell)**

```bash
.\socialmedia.exe
```

## Pengelolaan Memori

Program menggunakan alokasi memori dinamis dengan `new` untuk membuat node Post dan Comment. Fungsi `clearAll()` dipanggil sebelum program berakhir untuk membebaskan seluruh node yang masih tersimpan sehingga penggunaan memori dapat dikelola dengan baik.

## Batasan Program

- Program dijalankan melalui console.
- Data hanya tersimpan selama program berjalan dan belum menggunakan database atau penyimpanan permanen.
- Data awal berupa dummy data yang dimasukkan secara otomatis ketika program dijalankan.
- Pengelolaan Comment dilakukan berdasarkan Post yang dipilih.
