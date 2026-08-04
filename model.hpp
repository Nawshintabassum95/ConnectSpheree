#ifndef MODELS_HPP
#define MODELS_HPP

#include "structures.hpp"
#include "bst.hpp"
#include <string>
using namespace std;

// COMMENT
// Comments form a tree: each comment can have child replies stored
// in a BST keyed by timestamp (so replies display in chronological
// order via in-order traversal).

class Comment {
public:
    int commentID;
    int authorID;
    string text;
    int timestamp;
    BST<int, Comment*> replies; // keyed by timestamp

    Comment() : commentID(-1), authorID(-1), text(""), timestamp(0) {}

    Comment(int id, int author, const string& txt, int time)
        : commentID(id), authorID(author), text(txt), timestamp(time) {}

    void addReply(Comment* reply) {
        replies.insert(reply->timestamp, reply);
    }

    // Recursively print this comment and all nested replies (DFS via BST in-order)
    void printThread(int depth = 0) const {
        for (int i = 0; i < depth; i++) cout << "    ";
        cout << "- [Comment#" << commentID << "] User" << authorID
             << ": " << text << " (t=" << timestamp << ")" << endl;

        DynamicArray<Comment*> children = replies.inorder();
        for (int i = 0; i < children.size(); i++) {
            children[i]->printThread(depth + 1);
        }
    }

    ~Comment() {
        DynamicArray<Comment*> children = replies.inorder();
        for (int i = 0; i < children.size(); i++) delete children[i];
    }
};

// POST

class Post {
public:
    int postID;
    int authorID;
    string content;
    int timestamp;
    int likes;
    DynamicArray<Comment*> topLevelComments;

    Post() : postID(-1), authorID(-1), content(""), timestamp(0), likes(0) {}

    Post(int id, int author, const string& txt, int time)
        : postID(id), authorID(author), content(txt), timestamp(time), likes(0) {}

    void addComment(Comment* c) { topLevelComments.push_back(c); }

    void like() { likes++; }

    // Engagement score used for trending ranking:
    // likes weighted higher, plus number of top-level comments
    int engagementScore() const {
        return likes * 2 + topLevelComments.size() * 3;
    }

    void printSummary() const {
        cout << "Post#" << postID << " by User" << authorID
             << " | \"" << content << "\""
             << " | likes=" << likes
             << " | comments=" << topLevelComments.size()
             << " | t=" << timestamp
             << " | score=" << engagementScore() << endl;
    }
};

// USER

class User {
public:
    int userID;
    string username;
    string fullName;
    DoublyLinkedList<int> postIDs; // post history (doubly linked list)
    int friendCount; // updated externally based on graph degree

    User() : userID(-1), username(""), fullName(""), friendCount(0) {}

    User(int id, const string& uname, const string& fname)
        : userID(id), username(uname), fullName(fname), friendCount(0) {}

    // Influence score: combination of friend count and total posts
    int influenceScore() const {
        return friendCount * 5 + postIDs.size() * 2;
    }

    void printSummary() const {
        cout << "User#" << userID << " (@" << username << ") - " << fullName
             << " | friends=" << friendCount
             << " | posts=" << postIDs.size()
             << " | influence=" << influenceScore() << endl;
    }
};

#endif // MODELS_HPP
