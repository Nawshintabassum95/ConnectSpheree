#include "social_network.hpp"
#include <iostream>
#include <limits>
#include <climits>
#include <string>
using namespace std;

bool readInt(const string& prompt, int& out, int minVal = INT_MIN, int maxVal = INT_MAX) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) return false;
        if (line.empty()) { cout << "  Input cannot be empty. Try again.\n"; continue; }
        bool allDigits = true;
        int start = 0;
        if (line[0] == '-') start = 1;
        for (int i = start; i < (int)line.size(); i++) {
            if (line[i] < '0' || line[i] > '9') { allDigits = false; break; }
        }
        if (!allDigits || line.size() == (size_t)(start)) {
            cout << "  Invalid input — please enter a whole number.\n"; continue;
        }
        try {
            long long val = stoll(line);
            if (val < minVal || val > maxVal) {
                cout << "  Out of range (" << minVal << " to " << maxVal << "). Try again.\n";
                continue;
            }
            out = (int)val;
            return true;
        } catch (...) {
            cout << "  Number too large. Try again.\n";
        }
    }
}

bool readStr(const string& prompt, string& out, bool allowEmpty = false) {
    cout << prompt;
    if (!getline(cin, out)) return false;
    if (!allowEmpty && out.empty()) {
        cout << "  Input cannot be empty.\n"; return false;
    }
    return true;
}

void seedDemoData(SocialNetwork& net) {
    net.addUser("belly",   "Efat Belly");
    net.addUser("nawshin", "Nawshin Tabassum");
    net.addUser("eva",     "Eva Podder");
    net.addUser("shreya",  "Nishat Tasin");
    net.addUser("rimve",   "Rubaiyat Rimve");
    net.addUser("afra",    "Afra Yasmin");
    net.addUser("raain",   "Madiha Rahman");

    net.addFriendship(0, 1);
    net.addFriendship(0, 2);
    net.addFriendship(1, 3);
    net.addFriendship(2, 3);
    net.addFriendship(3, 4);
    net.addFriendship(5, 6);

    int p1 = net.createPost(0, "Excited about my new project!", 100);
    int p2 = net.createPost(1, "Beautiful sunset today.",       101);
    int p3 = net.createPost(2, "Anyone up for football this weekend?", 102);
    int p4 = net.createPost(0, "Just learned graph algorithms!", 103);

    net.likePost(p1); net.likePost(p1); net.likePost(p1);
    net.likePost(p2);
    net.likePost(p4); net.likePost(p4);

    int c1 = net.addComment(p1, 1, "Congrats Belly!", 105);
    net.addComment(p1, 2, "That's great, good luck!", 106, c1);
    net.addComment(p1, 3, "Awesome news.", 107);
    net.addComment(p3, 0, "Count me in!", 110);
}

void printMenu() {
    cout << "\n========== ConnectSphere Menu ==========\n";
    cout << " 1.  Add user\n";
    cout << " 2.  Add friendship\n";
    cout << " 3.  Create post\n";
    cout << " 4.  Like a post\n";
    cout << " 5.  Add comment/reply\n";
    cout << " 6.  View comment thread\n";
    cout << " 7.  Degrees of separation\n";
    cout << " 8.  Friend recommendations\n";
    cout << " 9.  Detect communities\n";
    cout << "10.  Trending posts\n";
    cout << "11.  Influential users\n";
    cout << "12.  Users by ID\n";
    cout << "13.  Posts by time\n";
    cout << "14.  Lookup user by username\n";
    cout << "15.  Find post by ID\n";
    cout << "16.  Onboarding task order\n";
    cout << "17.  Least active users\n";
    cout << "18.  Save network to file\n";
    cout << "19.  Unfriend\n";
    cout << "20.  List friends of a user\n";
    cout << " 0.  Exit\n";
    cout << "=========================================\n";
    cout << "Choice: ";
}

static const string SAVE_FILE = "connectsphere_data.txt";

int main() {
    SocialNetwork net;

    cout << "=== ConnectSphere ===\n";
    if (!net.loadFromFile(SAVE_FILE)) {
        cout << "No save file found — loading demo data.\n\n";
        seedDemoData(net);
    } else {
        cout << "\n";
    }

    int choice = -1;
    do {
        printMenu();
        if (!readInt("", choice, 0, 20)) break;

        switch (choice) {
            case 1: {
                string uname, fname;
                if (!readStr("Username: ", uname)) break;
                if (!readStr("Full name: ", fname)) break;
                net.addUser(uname, fname);
                break;
            }
            case 2: {
                int u, v;
                if (!readInt("User ID 1: ", u, 0)) break;
                if (!readInt("User ID 2: ", v, 0)) break;
                net.addFriendship(u, v);
                break;
            }
            case 3: {
                int author, time;
                string content;
                if (!readInt("Author User ID: ", author, 0)) break;
                if (!readStr("Content: ", content)) break;
                if (!readInt("Timestamp (int): ", time, 0)) break;
                net.createPost(author, content, time);
                break;
            }
            case 4: {
                int pid;
                if (!readInt("Post ID: ", pid, 0)) break;
                net.likePost(pid);
                break;
            }
            case 5: {
                int pid, author, ts, parentCID;
                string text;
                if (!readInt("Post ID: ", pid, 0)) break;
                if (!readInt("Author User ID: ", author, 0)) break;
                if (!readStr("Comment text: ", text)) break;
                if (!readInt("Timestamp (integer): ", ts, 0)) break;
                if (!readInt("Parent comment ID (-1 for top-level): ", parentCID, -1)) break;
                net.addComment(pid, author, text, ts, parentCID);
                break;
            }
            case 6: {
                int pid;
                if (!readInt("Post ID: ", pid, 0)) break;
                net.printCommentThread(pid);
                break;
            }
            case 7: {
                int u, v;
                if (!readInt("User ID 1: ", u, 0)) break;
                if (!readInt("User ID 2: ", v, 0)) break;
                net.degreesOfSeparation(u, v);
                break;
            }
            case 8: {
                int u;
                if (!readInt("User ID: ", u, 0)) break;
                net.recommendFriends(u);
                break;
            }
            case 9:  net.detectCommunities();      break;
            case 10: net.printTrendingPosts();      break;
            case 11: net.printInfluentialUsers();   break;
            case 12: net.printUsersSortedByID();    break;
            case 13: net.printPostsByTime();        break;
            case 14: {
                string uname;
                if (!readStr("Username: ", uname)) break;
                int id = net.getUserIDByUsername(uname);
                if (id == -1) cout << "User '" << uname << "' not found.\n";
                else          net.getUser(id)->printSummary();
                break;
            }
            case 15: {
                int pid;
                if (!readInt("Post ID: ", pid, 0)) break;
                Post* p = net.getPost(pid);
                if (p) p->printSummary();
                else   cout << "Error: Post#" << pid << " not found.\n";
                break;
            }
            case 16: net.demoOnboardingTaskOrder(); break;
            case 17: net.printLeastActiveUsers();   break;
            case 18: {
                string fname;
                cout << "Filename (Enter for default '" << SAVE_FILE << "'): ";
                getline(cin, fname);
                if (fname.empty()) fname = SAVE_FILE;
                net.saveToFile(fname);
                break;
            }
            case 19: {
                int u, v;
                if (!readInt("User ID 1: ", u, 0)) break;
                if (!readInt("User ID 2: ", v, 0)) break;
                net.removeFriendship(u, v);
                break;
            }
            case 20: {
                int u;
                if (!readInt("User ID: ", u, 0)) break;
                net.listFriends(u);
                break;
            }
            case 0: {
                net.saveToFile(SAVE_FILE);
                cout << "Goodbye!\n";
                break;
            }
            default:
                cout << "Invalid choice. Please enter 0-20.\n";
        }
    } while (choice != 0);

    return 0;
}
