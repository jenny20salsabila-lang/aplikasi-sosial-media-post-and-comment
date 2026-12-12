# Social Media Post & Comment Management

**Tugas Besar Mata Kuliah Struktur Data (C++)**

Aplikasi console untuk mengelola postingan dan komentar media sosial menggunakan struktur data Multi Linked List model List to List. Postingan (Post) berperan sebagai parent dan komentar (Comment) sebagai child. Setiap Post menyimpan pointer firstComment ke daftar komentar miliknya, sehingga relasi satu postingan dengan banyak komentar tetap terjaga.

## Anggota Kelompok

| Nama                    | NIM          | Kelas    |
| Ranindya Amalia Syahira | 103032500020 | IT-49-01 |
| Jenny Salsabila         | 103032500122 | IT-49-01 |

## Fitur

- **Post:** tambah, hapus (beserta komentarnya), cari berdasarkan ID, tampilkan, update caption, like.
- **Comment:** tambah, hapus, cari, tampilkan, update isi, like (selalu pada Post yang dipilih).
- **Tampilan dan statistik:** tampilkan seluruh data, total Post, total Comment, Post dengan like terbanyak, dan Post dengan komentar terbanyak.
- Memori dibebaskan lewat `clearAll()` sebelum program berakhir.

## Struktur Data

```cpp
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

`adrPost` dan `adrComment` adalah pointer hasil `typedef`. Parent List diawali pointer `firstPost`.

## Struktur File

- `tubes.h`: deklarasi tipe data dan prototype subprogram.
- `tubes.cpp`: implementasi operasi Parent List dan Child List.
- `alatbantu.cpp`: fungsi bantu (input, ID otomatis, data awal).
- `main.cpp`: program utama dan menu interaktif.

## Cara Menjalankan

```bash
g++ main.cpp tubes.cpp alatbantu.cpp -o socialmedia
./socialmedia
```

Di Windows, jalankan `socialmedia.exe`.
