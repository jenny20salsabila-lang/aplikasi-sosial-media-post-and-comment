#include "tubes.h"
#include <iostream>
using namespace std;

int inputInt(string pesan) {
    int angka;
    string sisa;
    bool valid;
    int i;

    while (true) {
        cout << pesan;

        if (cin >> angka) {
            getline(cin, sisa);
            valid = true;
            i = 0;

            while (i < (int)sisa.length()) {
                if (sisa[i] != ' ' && sisa[i] != '\t') {
                    valid = false;
                }
                i++;
            }

            if (valid) {
                return angka;
            }
        } else {
            cin.clear();
            cin.ignore(10000, '\n');
        }

        cout << "Input harus berupa angka!\n";
    }
}

string inputString(string pesan) {
    string teks;
    bool valid;
    int i;

    while (true) {
        cout << pesan;
        getline(cin, teks);

        valid = false;
        i = 0;

        while (i < (int)teks.length()) {
            if (teks[i] != ' ' && teks[i] != '\t') {
                valid = true;
            }
            i++;
        }

        if (valid) {
            return teks;
        }

        cout << "Input tidak boleh kosong!\n";
    }
}

int nextPostId(adrPost firstPost) {
    static int lastID = 100;
    adrPost current = firstPost;

    while (current != nullptr) {
        switch (current->idPost > lastID) {
            case true:
                lastID = current->idPost;
                break;
            case false:
                break;
        }

        current = current->next;
    }

    lastID++;
    return lastID;
}

int nextCommentId(adrPost firstPost) {
    static int lastID = 0;
    adrPost currentPost = firstPost;
    adrComment currentComment;

    while (currentPost != nullptr) {
        currentComment = currentPost->firstComment;

        while (currentComment != nullptr) {
            switch (currentComment->idComment > lastID) {
                case true:
                    lastID = currentComment->idComment;
                    break;
                case false:
                    break;
            }

            currentComment = currentComment->next;
        }

        currentPost = currentPost->next;
    }

    lastID++;
    return lastID;
}

void dummyData(adrPost& firstPost) {

    insertPost(firstPost, createPost(101, "Belajar Struktur Data", 120));
    insertComment(findPost(firstPost, 101),
        createComment(1, "Andi", "Semangat belajarnya!", 15));
    insertComment(findPost(firstPost, 101),
        createComment(2, "Sinta", "Materinya cukup menarik", 10));

    insertPost(firstPost, createPost(102, "Liburan ke Bali", 250));
    insertComment(findPost(firstPost, 102),
        createComment(3, "Budi", "Pemandangannya bagus!", 25));
    insertComment(findPost(firstPost, 102),
        createComment(4, "Rina", "Jadi ingin liburan juga", 18));
    insertComment(findPost(firstPost, 102),
        createComment(5, "Dika", "Bali memang indah", 12));

    insertPost(firstPost, createPost(103, "Tips Belajar C++", 180));
    insertComment(findPost(firstPost, 103),
        createComment(6, "Andi", "Tipsnya sangat membantu", 20));
    insertComment(findPost(firstPost, 103),
        createComment(7, "Nisa", "Terima kasih informasinya", 8));

    insertPost(firstPost, createPost(104, "Hari Pertama Kuliah", 90));
    insertComment(findPost(firstPost, 104),
        createComment(8, "Rani", "Semangat kuliahnya!", 5));

    insertPost(firstPost, createPost(105, "Mengerjakan Tugas Besar", 300));
    insertComment(findPost(firstPost, 105),
        createComment(9, "Fajar", "Tugasnya cukup menantang", 30));
    insertComment(findPost(firstPost, 105),
        createComment(10, "Dinda", "Semoga mendapatkan nilai bagus", 14));
    insertComment(findPost(firstPost, 105),
        createComment(11, "Budi", "Jangan lupa istirahat", 9));
    insertComment(findPost(firstPost, 105),
        createComment(12, "Sinta", "Semangat menyelesaikannya!", 11));

    insertPost(firstPost, createPost(106, "Belajar Multi Linked List", 150));
    insertComment(findPost(firstPost, 106),
        createComment(13, "Andi", "Linked List memang menarik", 16));

    insertPost(firstPost, createPost(107, "Akhir Pekan Produktif", 200));
    insertComment(findPost(firstPost, 107),
        createComment(14, "Rina", "Produktif sekali!", 7));

    cout << "\nSemua data dummy berhasil dimasukkan!\n";
}
