#include "tubes.h"
#include <iostream>
using namespace std;

adrPost createPost(int id, string caption, int likes) {
    adrPost newPost = new Post;

    newPost->idPost = id;
    newPost->caption = caption;
    newPost->jumlahLikes = likes;
    newPost->firstComment = nullptr;
    newPost->next = nullptr;

    return newPost;
}

void insertPost(adrPost& firstPost, adrPost newPost) {
    adrPost current;

    if (newPost == nullptr) {
        return;
    }

    if (findPost(firstPost, newPost->idPost) != nullptr) {
        cout << "ID postingan sudah digunakan!\n";
        delete newPost;
        return;
    }

    if (firstPost == nullptr) {
        firstPost = newPost;
    } else {
        current = firstPost;

        while (current->next != nullptr) {
            current = current->next;
        }

        current->next = newPost;
    }

    cout << "Postingan berhasil ditambahkan!\n";
}

bool deletePost(adrPost& firstPost, int id) {
    adrPost current = firstPost;
    adrPost previous = nullptr;
    adrComment comment;
    adrComment temp;

    while (current != nullptr && current->idPost != id) {
        previous = current;
        current = current->next;
    }

    if (current == nullptr) {
        return false;
    }

    if (previous == nullptr) {
        firstPost = current->next;
    } else {
        previous->next = current->next;
    }

    comment = current->firstComment;

    while (comment != nullptr) {
        temp = comment;
        comment = comment->next;
        delete temp;
    }

    delete current;
    return true;
}

adrPost findPost(adrPost firstPost, int id) {
    adrPost current = firstPost;

    while (current != nullptr && current->idPost != id) {
        current = current->next;
    }

    return current;
}

void printPost(adrPost firstPost) {
    adrPost current;

    if (firstPost == nullptr) {
        cout << "Belum ada postingan.\n";
        return;
    }

    current = firstPost;

    cout << "\n===== DAFTAR POSTINGAN =====\n";

    while (current != nullptr) {
        cout << "ID Post       : " << current->idPost << endl;
        cout << "Caption       : " << current->caption << endl;
        cout << "Jumlah Likes  : " << current->jumlahLikes << endl;
        cout << "Jumlah Comment: " << countComment(current) << endl;
        cout << "----------------------------\n";

        current = current->next;
    }
}

adrComment createComment(int id, string username,
                         string isi, int likes) {
    adrComment newComment = new Comment;

    newComment->idComment = id;
    newComment->username = username;
    newComment->isiKomentar = isi;
    newComment->jumlahLikes = likes;
    newComment->next = nullptr;

    return newComment;
}

bool insertComment(adrPost parent, adrComment newComment) {
    adrComment current;

    if (parent == nullptr) {
        delete newComment;
        return false;
    }

    if (newComment == nullptr) {
        return false;
    }

    if (findComment(parent, newComment->idComment) != nullptr) {
        cout << "ID komentar sudah digunakan!\n";
        delete newComment;
        return false;
    }

    if (parent->firstComment == nullptr) {
        parent->firstComment = newComment;
    } else {
        current = parent->firstComment;

        while (current->next != nullptr) {
            current = current->next;
        }

        current->next = newComment;
    }

    return true;
}

bool deleteComment(adrPost parent, int idComment) {
    adrComment current;
    adrComment previous = nullptr;

    if (parent == nullptr) {
        return false;
    }

    current = parent->firstComment;

    while (current != nullptr &&
           current->idComment != idComment) {
        previous = current;
        current = current->next;
    }

    if (current == nullptr) {
        return false;
    }

    if (previous == nullptr) {
        parent->firstComment = current->next;
    } else {
        previous->next = current->next;
    }

    delete current;
    return true;
}

adrComment findComment(adrPost parent, int idComment) {
    adrComment current;

    if (parent == nullptr) {
        return nullptr;
    }

    current = parent->firstComment;

    while (current != nullptr &&
           current->idComment != idComment) {
        current = current->next;
    }

    return current;
}

void printComment(adrPost parent) {
    adrComment current;

    if (parent == nullptr) {
        cout << "Postingan tidak ditemukan!\n";
        return;
    }

    cout << "\nKomentar Post ID: " << parent->idPost << endl;

    current = parent->firstComment;

    if (current == nullptr) {
        cout << "Belum ada komentar.\n";
        return;
    }

    while (current != nullptr) {
        cout << "ID Comment : " << current->idComment << endl;
        cout << "Username   : " << current->username << endl;
        cout << "Komentar   : " << current->isiKomentar << endl;
        cout << "Likes      : " << current->jumlahLikes << endl;
        cout << "----------------------------\n";

        current = current->next;
    }
}

void printAll(adrPost firstPost) {
    adrPost post;
    adrComment comment;

    if (firstPost == nullptr) {
        cout << "Data masih kosong!\n";
        return;
    }

    post = firstPost;

    cout << "\n===== SELURUH DATA SOCIAL MEDIA =====\n";

    while (post != nullptr) {
        cout << "\nPOST ID: " << post->idPost << endl;
        cout << "Caption: " << post->caption << endl;
        cout << "Likes  : " << post->jumlahLikes << endl;

        cout << "Daftar Komentar:\n";

        comment = post->firstComment;

        if (comment == nullptr) {
            cout << "Belum ada komentar.\n";
        }

        while (comment != nullptr) {
            cout << "ID       : " << comment->idComment << endl;
            cout << "Username : " << comment->username << endl;
            cout << "Isi      : " << comment->isiKomentar << endl;
            cout << "Likes    : " << comment->jumlahLikes << endl;

            comment = comment->next;
        }

        cout << "--------------------------------\n";
        post = post->next;
    }
}

bool updatePost(adrPost firstPost, int id, string captionBaru) {
    adrPost post = findPost(firstPost, id);

    if (post == nullptr) {
        return false;
    }

    post->caption = captionBaru;
    return true;
}

bool updateComment(adrPost parent, int idComment, string isiBaru) {
    adrComment comment = findComment(parent, idComment);

    if (comment == nullptr) {
        return false;
    }

    comment->isiKomentar = isiBaru;
    return true;
}

bool likePost(adrPost firstPost, int id) {
    adrPost post = findPost(firstPost, id);

    if (post == nullptr) {
        return false;
    }

    post->jumlahLikes++;
    return true;
}

bool likeComment(adrPost parent, int idComment) {
    adrComment comment = findComment(parent, idComment);

    if (comment == nullptr) {
        return false;
    }

    comment->jumlahLikes++;
    return true;
}

int countComment(adrPost parent) {
    int total = 0;
    adrComment current;

    if (parent == nullptr) {
        return 0;
    }

    current = parent->firstComment;

    while (current != nullptr) {
        total++;
        current = current->next;
    }

    return total;
}

int totalPost(adrPost firstPost) {
    int total = 0;
    adrPost current = firstPost;

    while (current != nullptr) {
        total++;
        current = current->next;
    }

    return total;
}

adrPost mostLikedPost(adrPost firstPost) {
    adrPost best;
    adrPost current;

    if (firstPost == nullptr) {
        return nullptr;
    }

    best = firstPost;
    current = firstPost->next;

    while (current != nullptr) {
        if (current->jumlahLikes > best->jumlahLikes) {
            best = current;
        }

        current = current->next;
    }

    return best;
}

adrPost mostCommentedPost(adrPost firstPost) {
    adrPost best;
    adrPost current;

    if (firstPost == nullptr) {
        return nullptr;
    }

    best = firstPost;
    current = firstPost->next;

    while (current != nullptr) {
        if (countComment(current) > countComment(best)) {
            best = current;
        }

        current = current->next;
    }

    return best;
}

void clearAll(adrPost& firstPost) {
    adrPost temp;
    adrComment comment;
    adrComment tempComment;

    while (firstPost != nullptr) {
        temp = firstPost;
        firstPost = firstPost->next;

        comment = temp->firstComment;

        while (comment != nullptr) {
            tempComment = comment;
            comment = comment->next;
            delete tempComment;
        }

        delete temp;
    }
}

void sortPostByLikes(adrPost& firstPost) {
    adrPost a;
    adrPost b;
    adrPost* link;
    bool swapped;

    if (firstPost == nullptr) {
        cout << "Belum ada postingan!\n";
        return;
    }

    do {
        swapped = false;
        link = &firstPost;

        while (*link != nullptr && (*link)->next != nullptr) {
            a = *link;
            b = a->next;

            if (a->jumlahLikes < b->jumlahLikes) {
                a->next = b->next;
                b->next = a;
                *link = b;

                link = &b->next;
                swapped = true;
            } else {
                link = &a->next;
            }
        }

    } while (swapped);

    cout << "\nPost berhasil diurutkan berdasarkan likes!\n";
}

void sortCommentByLikes(adrPost parent) {
    adrComment a;
    adrComment b;
    adrComment* link;
    bool swapped;

    if (parent == nullptr) {
        cout << "Postingan tidak ditemukan!\n";
        return;
    }

    if (parent->firstComment == nullptr) {
        cout << "Belum ada komentar!\n";
        return;
    }

    do {
        swapped = false;
        link = &parent->firstComment;

        while (*link != nullptr && (*link)->next != nullptr) {
            a = *link;
            b = a->next;

            if (a->jumlahLikes < b->jumlahLikes) {
                a->next = b->next;
                b->next = a;
                *link = b;

                link = &b->next;
                swapped = true;
            } else {
                link = &a->next;
            }
        }

    } while (swapped);

    cout << "\nComment berhasil diurutkan berdasarkan likes!\n";
}
