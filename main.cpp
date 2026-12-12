#include "tubes.h"
#include <iostream>
using namespace std;

void menuPost(adrPost& firstPost) {
    int id, likes;
    string caption;
    adrPost post;

    cout << "\n===== MENU POST =====\n";
    cout << "1. Tambah Post\n";
    cout << "2. Hapus Post\n";
    cout << "3. Cari Post\n";
    cout << "4. Tampilkan Post\n";
    cout << "5. Update Caption\n";
    cout << "6. Like Post\n";
    cout << "0. Kembali\n";

    int pilih = inputInt("Pilih: ");

    switch (pilih) {

        case 1:
            id = nextPostId(firstPost);
            cout << "ID Post otomatis: " << id << endl;

            caption = inputString("Caption: ");
            likes = inputInt("Jumlah Likes: ");

            if (likes < 0) {
                cout << "Likes tidak boleh negatif!\n";
            } else {
                insertPost(firstPost, createPost(id, caption, likes));
            }
            break;

        case 2:
            id = inputInt("ID Post yang dihapus: ");

            if (deletePost(firstPost, id)) {
                cout << "Post berhasil dihapus!\n";
            } else {
                cout << "Post tidak ditemukan!\n";
            }
            break;

        case 3:
            id = inputInt("ID Post yang dicari: ");
            post = findPost(firstPost, id);

            if (post == nullptr) {
                cout << "Post tidak ditemukan!\n";
            } else {
                cout << "ID: " << post->idPost << endl;
                cout << "Caption: " << post->caption << endl;
                cout << "Likes: " << post->jumlahLikes << endl;
            }
            break;

        case 4:
            printPost(firstPost);
            break;

        case 5:
            id = inputInt("ID Post: ");
            caption = inputString("Caption baru: ");

            if (updatePost(firstPost, id, caption)) {
                cout << "Caption berhasil diubah!\n";
            } else {
                cout << "Post tidak ditemukan!\n";
            }
            break;

        case 6:
            id = inputInt("ID Post: ");

            if (likePost(firstPost, id)) {
                cout << "Like berhasil ditambahkan!\n";
            } else {
                cout << "Post tidak ditemukan!\n";
            }
            break;

        case 0:
            break;

        default:
            cout << "Pilihan tidak tersedia!\n";
    }
}


void menuComment(adrPost firstPost) {
    int idPost, id, likes;
    string username, isi;
    adrPost parent;
    adrComment comment;

    cout << "\n===== MENU COMMENT =====\n";
    cout << "1. Tambah Comment\n";
    cout << "2. Hapus Comment\n";
    cout << "3. Cari Comment\n";
    cout << "4. Tampilkan Comment\n";
    cout << "5. Update Comment\n";
    cout << "6. Like Comment\n";
    cout << "0. Kembali\n";

    int pilih = inputInt("Pilih: ");

    switch (pilih) {

        case 0:
            break;

        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            idPost = inputInt("ID Post tujuan: ");
            parent = findPost(firstPost, idPost);

            if (parent == nullptr) {
                cout << "Post tidak ditemukan!\n";
            } else {
                switch (pilih) {

                    case 1:
                        id = nextCommentId(firstPost);
                        cout << "ID Comment otomatis: " << id << endl;

                        username = inputString("Username: ");
                        isi = inputString("Isi Comment: ");
                        likes = inputInt("Jumlah Likes: ");

                        if (likes < 0) {
                            cout << "Likes tidak boleh negatif!\n";
                        } else {
                            if (insertComment(parent,
                                createComment(id, username, isi, likes))) {
                                cout << "Comment berhasil ditambahkan!\n";
                            }
                        }
                        break;

                    case 2:
                        id = inputInt("ID Comment: ");

                        if (deleteComment(parent, id)) {
                            cout << "Comment berhasil dihapus!\n";
                        } else {
                            cout << "Comment tidak ditemukan!\n";
                        }
                        break;

                    case 3:
                        id = inputInt("ID Comment: ");
                        comment = findComment(parent, id);

                        if (comment == nullptr) {
                            cout << "Comment tidak ditemukan!\n";
                        } else {
                            cout << "Username: " << comment->username << endl;
                            cout << "Isi: " << comment->isiKomentar << endl;
                            cout << "Likes: " << comment->jumlahLikes << endl;
                        }
                        break;

                    case 4:
                        printComment(parent);
                        break;

                    case 5:
                        id = inputInt("ID Comment: ");
                        isi = inputString("Isi baru: ");

                        if (updateComment(parent, id, isi)) {
                            cout << "Comment berhasil diubah!\n";
                        } else {
                            cout << "Comment tidak ditemukan!\n";
                        }
                        break;

                    case 6:
                        id = inputInt("ID Comment: ");

                        if (likeComment(parent, id)) {
                            cout << "Like berhasil ditambahkan!\n";
                        } else {
                            cout << "Comment tidak ditemukan!\n";
                        }
                        break;
                }
            }
            break;

        default:
            cout << "Pilihan tidak tersedia!\n";
    }
}


void menuStatistik(adrPost firstPost) {
    cout << "\n===== STATISTIK SOCIAL MEDIA =====\n";

    cout << "Total Post: " << totalPost(firstPost) << endl;

    adrPost liked = mostLikedPost(firstPost);

    if (liked != nullptr) {
        cout << "Post paling banyak likes: "
             << liked->idPost << endl;
        cout << "Jumlah likes: "
             << liked->jumlahLikes << endl;
    }

    adrPost commented = mostCommentedPost(firstPost);

    if (commented != nullptr) {
        cout << "Post paling banyak komentar: "
             << commented->idPost << endl;
        cout << "Jumlah komentar: "
             << countComment(commented) << endl;
    }

    int total = 0;
    adrPost current = firstPost;

    while (current != nullptr) {
        total += countComment(current);
        current = current->next;
    }

    cout << "Total seluruh komentar: " << total << endl;
}


void menuSorting(adrPost& firstPost) {
    int pilih;
    int idPost;
    adrPost parent;

    cout << "\n===== MENU SORTING LIKES =====\n";
    cout << "1. Sorting Post berdasarkan Likes\n";
    cout << "2. Sorting Comment berdasarkan Likes\n";
    cout << "0. Kembali\n";

    pilih = inputInt("Pilih: ");

    switch (pilih) {

        case 1:
            if (firstPost == nullptr) {
                cout << "Belum ada postingan.\n";
            } else {
                sortPostByLikes(firstPost);
                printPost(firstPost);
            }
            break;

        case 2:
            idPost = inputInt("ID Post tujuan: ");
            parent = findPost(firstPost, idPost);

            if (parent == nullptr) {
                cout << "Post tidak ditemukan!\n";
            } else if (parent->firstComment == nullptr) {
                cout << "Belum ada komentar.\n";
            } else {
                sortCommentByLikes(parent);
                printComment(parent);
            }
            break;

        case 0:
            break;

        default:
            cout << "Pilihan tidak tersedia!\n";
    }
}


int main() {
    adrPost firstPost = nullptr;

    dummyData(firstPost);

    int pilih;

    do {
        cout << "\n====================================\n";
        cout << "    SOCIAL MEDIA POST & COMMENT\n";
        cout << "====================================\n";
        cout << "1. Kelola Postingan\n";
        cout << "2. Kelola Komentar\n";
        cout << "3. Tampilkan Seluruh Data\n";
        cout << "4. Statistik Social Media\n";
        cout << "5. Sorting berdasarkan Likes\n";
        cout << "0. Keluar\n";

        pilih = inputInt("Pilih Menu: ");

        switch (pilih) {

            case 1:
                menuPost(firstPost);
                break;

            case 2:
                menuComment(firstPost);
                break;

            case 3:
                printAll(firstPost);
                break;

            case 4:
                menuStatistik(firstPost);
                break;

            case 5:
                menuSorting(firstPost);
                break;

            case 0:
                cout << "Program selesai. Terima kasih!\n";
                break;

            default:
                cout << "Pilihan tidak tersedia!\n";
        }

    } while (pilih != 0);

    clearAll(firstPost);

    return 0;
}
