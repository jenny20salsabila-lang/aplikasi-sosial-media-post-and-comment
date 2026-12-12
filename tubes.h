#ifndef TUBES_H
#define TUBES_H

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

adrPost createPost(int id, string caption, int likes);
void insertPost(adrPost& firstPost, adrPost newPost);
bool deletePost(adrPost& firstPost, int id);
adrPost findPost(adrPost firstPost, int id);
void printPost(adrPost firstPost);

adrComment createComment(int id, string username, string isi, int likes);
bool insertComment(adrPost parent, adrComment newComment);
bool deleteComment(adrPost parent, int idComment);
adrComment findComment(adrPost parent, int idComment);
void printComment(adrPost parent);

void printAll(adrPost firstPost);
bool updatePost(adrPost firstPost, int id, string captionBaru);
bool updateComment(adrPost parent, int idComment, string isiBaru);
bool likePost(adrPost firstPost, int id);
bool likeComment(adrPost parent, int idComment);

int countComment(adrPost parent);
int totalPost(adrPost firstPost);
adrPost mostLikedPost(adrPost firstPost);
adrPost mostCommentedPost(adrPost firstPost);

void clearAll(adrPost& firstPost);

int inputInt(string pesan);
string inputString(string pesan);
int nextPostId(adrPost firstPost);
int nextCommentId(adrPost firstPost);
void dummyData(adrPost& firstPost);

void sortPostByLikes(adrPost& firstPost);
void sortCommentByLikes(adrPost parent);

#endif
