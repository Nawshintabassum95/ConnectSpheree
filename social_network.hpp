#ifndef SOCIAL_NETWORK_HPP
#define SOCIAL_NETWORK_HPP

#include "structures.hpp"
#include "algorithms.hpp"
#include "hashtable.hpp"
#include "bst.hpp"
#include "graph.hpp"
#include "models.hpp"
#include <string>
#include <fstream>
#include <sstream>
using namespace std;

// SOCIAL NETWORK MANAGER

class SocialNetwork {
private:
    DynamicArray<User*>      users;
    DynamicArray<Post*>      posts;
    HashTable<string, int>   usernameToID;
    BST<int, User*>          userBST;
    Graph                    friendGraph;
    int                      nextPostID;
    int                      nextCommentID;

    static const int MAX_USERS = 200;

    // ── internal: load comments recursively from save file ────────────
    // Format per line:  COMMENT cid|authorID|postID|parentCID|timestamp|text
    // parentCID == -1 means top-level comment on the post
    void loadCommentsFromBlock(ifstream& in, DynamicArray<Post*>& postArr) {
        string line;
        while (getline(in, line)) {
            if (line == "END_COMMENTS") break;
            // parse: cid|authorID|postID|parentCID|timestamp|text
            // use stringstream with getline on '|'
            istringstream ss(line);
            string tok;
            int cid, authorID, postID, parentCID, timestamp;
            string text;
            try {
                getline(ss, tok, '|'); cid       = stoi(tok);
                getline(ss, tok, '|'); authorID  = stoi(tok);
                getline(ss, tok, '|'); postID    = stoi(tok);
                getline(ss, tok, '|'); parentCID = stoi(tok);
                getline(ss, tok, '|'); timestamp = stoi(tok);
                getline(ss, text);                // rest is the text
            } catch (...) { continue; }

            // find the post
            int idx = binarySearch(postArr, postID, [](Post* p){ return p->postID; });
            if (idx == -1) continue;
            Post* p = postArr[idx];

            Comment* c = new Comment(cid, authorID, text, timestamp);
            if (nextCommentID <= cid) nextCommentID = cid + 1;

            if (parentCID == -1) {
                p->addComment(c);
            } else {
                Comment* parent = findCommentInPost(p, parentCID);
                if (parent) parent->addReply(c);
                else p->addComment(c);
            }
        }
    }

public:
    SocialNetwork() : friendGraph(MAX_USERS, false), nextPostID(0), nextCommentID(0) {}

    ~SocialNetwork() {
        for (int i = 0; i < users.size(); i++) delete users[i];
        for (int i = 0; i < posts.size(); i++) delete posts[i];
    }

    // USER MANAGEMENT
    bool addUser(const string& username, const string& fullName) {
        if (username.empty() || fullName.empty()) {
            cout << "Error: username and full name cannot be empty.\n"; return false;
        }
        if (usernameToID.contains(username)) {
            cout << "Error: username '" << username << "' already exists.\n"; return false;
        }
        int id = users.size();
        if (id >= MAX_USERS) { cout << "Error: max user limit reached.\n"; return false; }
        User* u = new User(id, username, fullName);
        users.push_back(u);
        usernameToID.insert(username, id);
        userBST.insert(id, u);
        cout << "Added user #" << id << " (@" << username << ")\n";
        return true;
    }

    int getUserIDByUsername(const string& username) const {
        int id; return usernameToID.find(username, id) ? id : -1;
    }

    User* getUser(int id) const {
        if (id < 0 || id >= users.size()) return nullptr;
        return users[id];
    }

    //FRIENDSHIP 
    bool addFriendship(int u, int v) {
        if (!getUser(u)) { cout << "Error: User" << u << " does not exist.\n"; return false; }
        if (!getUser(v)) { cout << "Error: User" << v << " does not exist.\n"; return false; }
        if (u == v)      { cout << "Error: cannot befriend yourself.\n"; return false; }
        if (friendGraph.isAdjacent(u, v)) { cout << "Error: User" << u << " and User" << v << " are already friends.\n"; return false; }
        friendGraph.addEdge(u, v);
        users[u]->friendCount++;
        users[v]->friendCount++;
        cout << "Friendship added: User" << u << " (@" << users[u]->username
             << ") <-> User" << v << " (@" << users[v]->username << ")\n";
        return true;
    }

    // NEW: UNFRIEND
    // Removes the edge from the graph and decrements both users'
    // friendCount. Uses Graph::removeEdge() added to graph.hpp.
    bool removeFriendship(int u, int v) {
        if (!getUser(u)) { cout << "Error: User" << u << " does not exist.\n"; return false; }
        if (!getUser(v)) { cout << "Error: User" << v << " does not exist.\n"; return false; }
        if (u == v)      { cout << "Error: invalid — same user.\n"; return false; }
        if (!friendGraph.isAdjacent(u, v)) {
            cout << "Error: User" << u << " and User" << v << " are not friends.\n"; return false;
        }
        friendGraph.removeEdge(u, v);
        if (users[u]->friendCount > 0) users[u]->friendCount--;
        if (users[v]->friendCount > 0) users[v]->friendCount--;
        cout << "Unfriended: User" << u << " (@" << users[u]->username
             << ") -X- User" << v << " (@" << users[v]->username << ")\n";
        return true;
    }

    // LIST FRIENDS 
    void listFriends(int u) const {
        if (!getUser(u)) { cout << "Error: User" << u << " does not exist.\n"; return; }
        const DynamicArray<int>& nb = friendGraph.neighbors(u);
        cout << "Friends of User" << u << " (@" << users[u]->username << "):\n";
        if (nb.size() == 0) { cout << "  (no friends yet)\n"; return; }
        for (int i = 0; i < nb.size(); i++) {
            int v = nb[i];
            if (getUser(v))
                cout << "  User" << v << " (@" << users[v]->username << ")\n";
        }
    }

    // BFS shortest path
    void degreesOfSeparation(int u, int v) const {
        if (!getUser(u)) { cout << "Error: User" << u << " does not exist.\n"; return; }
        if (!getUser(v)) { cout << "Error: User" << v << " does not exist.\n"; return; }
        if (u == v)      { cout << "Same user — 0 degrees.\n"; return; }
        DynamicArray<int> parent;
        DynamicArray<int> dist = friendGraph.bfs(u, &parent);
        if (dist[v] == -1) {
            cout << "User" << u << " and User" << v << " are not connected.\n"; return;
        }
        DynamicArray<int> path = friendGraph.reconstructPath(parent, u, v);
        cout << "Degrees of separation: " << dist[v] << "\nPath: ";
        for (int i = 0; i < path.size(); i++) {
            if (getUser(path[i]))
                cout << "User" << path[i] << "(@" << users[path[i]]->username << ")";
            if (i != path.size() - 1) cout << " -> ";
        }
        cout << "\n";
    }

    struct Recommendation { int userID; int mutualCount; };
    struct RecCompare {
        bool operator()(const Recommendation& a, const Recommendation& b) const {
            return a.mutualCount > b.mutualCount;
        }
    };

    void recommendFriends(int u, int topK = 5) const {
        if (!getUser(u)) { cout << "Error: User" << u << " does not exist.\n"; return; }
        DynamicArray<int> dist = friendGraph.bfs(u);
        Heap<Recommendation, RecCompare> heap((RecCompare()));
        for (int v = 0; v < friendGraph.vertexCount(); v++) {
            if (v == u || !getUser(v)) continue;
            if (dist[v] == 2) {
                int mutual = countMutualFriends(u, v);
                heap.push({v, mutual});
            }
        }
        cout << "Friend recommendations for User" << u << ":\n";
        int shown = 0;
        while (!heap.empty() && shown < topK) {
            Recommendation r = heap.top(); heap.pop();
            cout << "  -> User" << r.userID << " (@" << users[r.userID]->username
                 << ") | mutual friends=" << r.mutualCount << "\n";
            shown++;
        }
        if (shown == 0) cout << "  (no recommendations found)\n";
    }

    int countMutualFriends(int u, int v) const {
        const DynamicArray<int>& nb = friendGraph.neighbors(u);
        int count = 0;
        for (int i = 0; i < nb.size(); i++)
            if (friendGraph.isAdjacent(nb[i], v)) count++;
        return count;
    }

    void detectCommunities() const {
        DynamicArray<DynamicArray<int>> communities = friendGraph.findCommunities();
        int num = 1;
        for (int i = 0; i < communities.size(); i++) {
            // skip isolated vertices with no user registered
            bool hasUser = false;
            for (int j = 0; j < communities[i].size(); j++)
                if (getUser(communities[i][j])) { hasUser = true; break; }
            if (!hasUser) continue;
            cout << "Community " << num++ << ": ";
            bool first = true;
            for (int j = 0; j < communities[i].size(); j++) {
                int uid = communities[i][j];
                if (!getUser(uid)) continue;
                if (!first) cout << ", ";
                cout << "User" << uid << "(@" << users[uid]->username << ")";
                first = false;
            }
            cout << "\n";
        }
    }

    //POSTS
    int createPost(int authorID, const string& content, int timestamp) {
        if (!getUser(authorID)) { cout << "Error: User" << authorID << " does not exist.\n"; return -1; }
        if (content.empty())   { cout << "Error: post content cannot be empty.\n"; return -1; }
        int id = nextPostID++;
        Post* p = new Post(id, authorID, content, timestamp);
        posts.push_back(p);
        users[authorID]->postIDs.pushBack(id);
        cout << "Created Post#" << id << " by User" << authorID << "\n";
        return id;
    }

    Post* getPost(int postID) const {
        if (postID < 0 || postID >= nextPostID) return nullptr;
        int idx = binarySearch(posts, postID, [](Post* p) { return p->postID; });
        return idx == -1 ? nullptr : posts[idx];
    }

    void likePost(int postID) {
        Post* p = getPost(postID);
        if (p) { p->like(); cout << "Post#" << postID << " liked. Total likes=" << p->likes << "\n"; }
        else    cout << "Error: Post#" << postID << " not found.\n";
    }

    int addComment(int postID, int authorID, const string& text,
                   int timestamp, int parentCommentID = -1) {
        Post* p = getPost(postID);
        if (!p)                { cout << "Error: Post#" << postID << " not found.\n"; return -1; }
        if (!getUser(authorID)){ cout << "Error: User" << authorID << " does not exist.\n"; return -1; }
        if (text.empty())      { cout << "Error: comment text cannot be empty.\n"; return -1; }

        Comment* c = new Comment(nextCommentID++, authorID, text, timestamp);

        if (parentCommentID == -1) {
            p->addComment(c);
        } else {
            Comment* parent = findCommentInPost(p, parentCommentID);
            if (parent) {
                parent->addReply(c);
                cout << "Added reply Comment#" << c->commentID
                     << " under Comment#" << parentCommentID << "\n";
            } else {
                cout << "Warning: parent comment #" << parentCommentID
                     << " not found on Post#" << postID << " — adding as top-level.\n";
                p->addComment(c);
            }
        }
        cout << "Comment#" << c->commentID << " added to Post#" << postID << "\n";
        return c->commentID;
    }

    Comment* findCommentRecursive(Comment* c, int targetID) const {
        if (c->commentID == targetID) return c;
        DynamicArray<Comment*> children = c->replies.inorder();
        for (int i = 0; i < children.size(); i++) {
            Comment* found = findCommentRecursive(children[i], targetID);
            if (found) return found;
        }
        return nullptr;
    }

    Comment* findCommentInPost(Post* p, int targetID) const {
        for (int i = 0; i < p->topLevelComments.size(); i++) {
            Comment* found = findCommentRecursive(p->topLevelComments[i], targetID);
            if (found) return found;
        }
        return nullptr;
    }

    void printCommentThread(int postID) const {
        Post* p = getPost(postID);
        if (!p) { cout << "Error: Post#" << postID << " not found.\n"; return; }
        if (p->topLevelComments.size() == 0) { cout << "No comments on Post#" << postID << "\n"; return; }
        cout << "Comment thread for Post#" << postID << ":\n";
        for (int i = 0; i < p->topLevelComments.size(); i++)
            p->topLevelComments[i]->printThread(1);
    }

    // SORTING
    void printPostsByTime() const {
        if (posts.size() == 0) { cout << "No posts yet.\n"; return; }
        DynamicArray<Post*> sorted = posts;
        mergeSort(sorted, [](Post* a, Post* b){ return a->timestamp < b->timestamp; });
        cout << "All posts sorted by time (merge sort):\n";
        for (int i = 0; i < sorted.size(); i++) sorted[i]->printSummary();
    }

    struct PostCompare {
        bool operator()(Post* a, Post* b) const {
            return a->engagementScore() > b->engagementScore();
        }
    };

    void printTrendingPosts(int topK = 5) const {
        if (posts.size() == 0) { cout << "No posts yet.\n"; return; }
        Heap<Post*, PostCompare> heap((PostCompare()));
        for (int i = 0; i < posts.size(); i++) heap.push(posts[i]);
        cout << "Top " << topK << " trending posts:\n";
        int shown = 0;
        while (!heap.empty() && shown < topK) {
            heap.top()->printSummary(); heap.pop(); shown++;
        }
    }

    struct UserCompare {
        bool operator()(User* a, User* b) const {
            return a->influenceScore() > b->influenceScore();
        }
    };

    void printInfluentialUsers() const {
        if (users.size() == 0) { cout << "No users yet.\n"; return; }
        DynamicArray<User*> sorted = users;
        quickSort(sorted, (UserCompare()));
        cout << "Users ranked by influence (quick sort):\n";
        for (int i = 0; i < sorted.size(); i++) sorted[i]->printSummary();
    }

    void printUsersSortedByID() const {
        DynamicArray<User*> sorted = userBST.inorder();
        cout << "All users (BST in-order by ID):\n";
        for (int i = 0; i < sorted.size(); i++) sorted[i]->printSummary();
    }

    void demoOnboardingTaskOrder() const {
        Graph taskGraph(6, true);
        taskGraph.addEdge(0,1); taskGraph.addEdge(0,2);
        taskGraph.addEdge(1,3); taskGraph.addEdge(2,3);
        taskGraph.addEdge(3,4); taskGraph.addEdge(3,5);
        taskGraph.addEdge(4,5);
        DynamicArray<int> order = taskGraph.topologicalSort();
        string names[6] = {"CreateAccount","SetProfilePicture","AddBio",
                            "FindFriends","JoinGroups","ViewFeed"};
        cout << "Onboarding task order (topological sort):\n";
        if (order.size() == 0) { cout << "  Cycle detected.\n"; return; }
        for (int i = 0; i < order.size(); i++)
            cout << "  " << (i+1) << ". " << names[order[i]] << "\n";
    }

    struct LeastActiveCompare {
        bool operator()(User* a, User* b) const {
            return a->postIDs.size() < b->postIDs.size();
        }
    };

    void printLeastActiveUsers(int topK = 3) const {
        if (users.size() == 0) { cout << "No users yet.\n"; return; }
        Heap<User*, LeastActiveCompare> heap((LeastActiveCompare()));
        for (int i = 0; i < users.size(); i++) heap.push(users[i]);
        cout << "Least active users (min-heap):\n";
        int shown = 0;
        while (!heap.empty() && shown < topK) {
            User* u = heap.top(); heap.pop();
            cout << "  User" << u->userID << " (@" << u->username
                 << ") | posts=" << u->postIDs.size() << "\n";
            shown++;
        }
    }

    //FILE I/O: SAVE
    // Format:
    //   USERS <n>
    //   id|username|fullname
    //   ...
    //   FRIENDSHIPS
    //   u v
    //   ...
    //   END_FRIENDSHIPS
    //   POSTS <n>
    //   postID|authorID|timestamp|likes|content
    //   ...
    //   COMMENTS
    //   cid|authorID|postID|parentCID|timestamp|text
    //   ...
    //   END_COMMENTS
    bool saveToFile(const string& filename) const {
        ofstream out(filename);
        if (!out.is_open()) { cout << "Error: cannot open '" << filename << "' for writing.\n"; return false; }

        // Users
        out << "USERS " << users.size() << "\n";
        for (int i = 0; i < users.size(); i++)
            out << users[i]->userID << "|" << users[i]->username << "|" << users[i]->fullName << "\n";

        // Friendships
        out << "FRIENDSHIPS\n";
        for (int u = 0; u < friendGraph.vertexCount(); u++) {
            const DynamicArray<int>& nb = friendGraph.neighbors(u);
            for (int i = 0; i < nb.size(); i++) {
                int v = nb[i];
                if (v > u) out << u << " " << v << "\n";
            }
        }
        out << "END_FRIENDSHIPS\n";

        // Posts
        out << "POSTS " << posts.size() << "\n";
        for (int i = 0; i < posts.size(); i++)
            out << posts[i]->postID << "|" << posts[i]->authorID << "|"
                << posts[i]->timestamp << "|" << posts[i]->likes << "|"
                << posts[i]->content << "\n";

        // Comments — DFS through every post's comment tree
        out << "COMMENTS\n";
        for (int i = 0; i < posts.size(); i++) {
            Post* p = posts[i];
            // Use a manual stack (DLL) to avoid recursion; store (comment*, parentCID)
            // We just do a simple recursive write helper via a lambda-style loop
            // using our Stack
            Stack<Comment*> stk;
            Stack<int> parentIDs;
            for (int j = p->topLevelComments.size() - 1; j >= 0; j--) {
                stk.push(p->topLevelComments[j]);
                parentIDs.push(-1);
            }
            while (!stk.empty()) {
                Comment* c = stk.top(); stk.pop();
                int pid2   = parentIDs.top(); parentIDs.pop();
                out << c->commentID << "|" << c->authorID << "|" << p->postID
                    << "|" << pid2 << "|" << c->timestamp << "|" << c->text << "\n";
                DynamicArray<Comment*> children = c->replies.inorder();
                for (int j = children.size() - 1; j >= 0; j--) {
                    stk.push(children[j]);
                    parentIDs.push(c->commentID);
                }
            }
        }
        out << "END_COMMENTS\n";

        out.close();
        cout << "Network saved to '" << filename << "'\n";
        return true;
    }

    //FILE I/O: LOAD
    bool loadFromFile(const string& filename) {
        ifstream in(filename);
        if (!in.is_open()) return false; // file doesn't exist yet — OK

        string line, token;
        // USERS
        getline(in, line);
        if (line.substr(0, 5) != "USERS") { cout << "Bad save file format.\n"; return false; }
        int numUsers = stoi(line.substr(6));
        for (int i = 0; i < numUsers; i++) {
            getline(in, line);
            istringstream ss(line);
            string sidStr, uname, fname;
            getline(ss, sidStr, '|');
            getline(ss, uname, '|');
            getline(ss, fname);
            // add user silently (bypass duplicate check since this is reload)
            int id = users.size();
            User* u = new User(id, uname, fname);
            users.push_back(u);
            usernameToID.insert(uname, id);
            userBST.insert(id, u);
        }

        // FRIENDSHIPS
        getline(in, line); // "FRIENDSHIPS"
        while (getline(in, line) && line != "END_FRIENDSHIPS") {
            istringstream ss(line);
            int u, v; ss >> u >> v;
            if (getUser(u) && getUser(v) && !friendGraph.isAdjacent(u, v)) {
                friendGraph.addEdge(u, v);
                users[u]->friendCount++;
                users[v]->friendCount++;
            }
        }

        // POSTS
        getline(in, line); // "POSTS n"
        int numPosts = stoi(line.substr(6));
        for (int i = 0; i < numPosts; i++) {
            getline(in, line);
            istringstream ss(line);
            string tok;
            int postID, authorID, timestamp, likes;
            string content;
            getline(ss, tok, '|'); postID    = stoi(tok);
            getline(ss, tok, '|'); authorID  = stoi(tok);
            getline(ss, tok, '|'); timestamp = stoi(tok);
            getline(ss, tok, '|'); likes     = stoi(tok);
            getline(ss, content);
            Post* p = new Post(postID, authorID, content, timestamp);
            p->likes = likes;
            posts.push_back(p);
            if (getUser(authorID)) users[authorID]->postIDs.pushBack(postID);
            if (nextPostID <= postID) nextPostID = postID + 1;
        }

        // COMMENTS
        getline(in, line); // "COMMENTS"
        loadCommentsFromBlock(in, posts);

        in.close();
        cout << "Network loaded from '" << filename << "': "
             << users.size() << " users, " << posts.size() << " posts.\n";
        return true;
    }

    int userCount() const { return users.size(); }
    int postCount() const { return posts.size(); }
};

#endif // SOCIAL_NETWORK_HPP
