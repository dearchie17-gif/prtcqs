// Q10: Directory Tree using sibling-child linked structure

#include <iostream>
#include <string>
#include <sstream>
#include <vector>
using namespace std;

struct DirNode {
    string name;
    bool isFile;
    DirNode* child;
    DirNode* sibling;

    DirNode(const string& n, bool file)
        : name(n), isFile(file), child(nullptr), sibling(nullptr) {}
};

class DirectoryTree {
private:
    DirNode* root;

    // Split path like "folder/subfolder/file.txt"
    vector<string> splitPath(const string& path) {
        vector<string> parts;
        stringstream ss(path);
        string token;
        while (getline(ss, token, '/'))
            if (!token.empty()) parts.push_back(token);
        return parts;
    }

    // Find or create child with given name (not a file)
    DirNode* findOrCreateFolder(DirNode* parent, const string& name) {
        DirNode* curr = parent->child;
        DirNode* prev = nullptr;
        while (curr) {
            if (curr->name == name && !curr->isFile) return curr;
            prev = curr;
            curr = curr->sibling;
        }
        DirNode* newNode = new DirNode(name, false);
        if (!prev) parent->child = newNode;
        else        prev->sibling = newNode;
        return newNode;
    }

    void addLeaf(DirNode* parent, const string& name, bool isFile) {
        DirNode* curr = parent->child;
        DirNode* prev = nullptr;
        while (curr) {
            if (curr->name == name) { cout << name << " already exists." << endl; return; }
            prev = curr;
            curr = curr->sibling;
        }
        DirNode* newNode = new DirNode(name, isFile);
        if (!prev) parent->child = newNode;
        else        prev->sibling = newNode;
    }

    void listHelper(DirNode* node, int depth) const {
        if (!node) return;
        for (int i = 0; i < depth; i++) cout << "  ";
        cout << (node->isFile ? "[F] " : "[D] ") << node->name << endl;
        listHelper(node->child,   depth + 1);
        listHelper(node->sibling, depth);
    }

    DirNode* deleteHelper(DirNode* node, const string& name) {
        if (!node) return nullptr;
        if (node->name == name) {
            DirNode* sibling = node->sibling;
            freeTree(node->child);
            delete node;
            return sibling;
        }
        node->child   = deleteHelper(node->child,   name);
        node->sibling = deleteHelper(node->sibling, name);
        return node;
    }

    void freeTree(DirNode* node) {
        if (!node) return;
        freeTree(node->child);
        freeTree(node->sibling);
        delete node;
    }

public:
    DirectoryTree() {
        root = new DirNode("root", false);
    }

    void createFolder(const string& path) {
        auto parts = splitPath(path);
        DirNode* curr = root;
        for (size_t i = 0; i < parts.size(); i++) {
            if (i == parts.size() - 1)
                addLeaf(curr, parts[i], false);
            else
                curr = findOrCreateFolder(curr, parts[i]);
        }
    }

    void createFile(const string& path) {
        auto parts = splitPath(path);
        DirNode* curr = root;
        for (size_t i = 0; i < parts.size() - 1; i++)
            curr = findOrCreateFolder(curr, parts[i]);
        addLeaf(curr, parts.back(), true);
    }

    void list() const {
        cout << "\n--- Directory Listing ---" << endl;
        listHelper(root, 0);
    }

    void deleteNode(const string& name) {
        if (root->name == name) { cout << "Cannot delete root." << endl; return; }
        root->child = deleteHelper(root->child, name);
        cout << name << " deleted (if it existed)." << endl;
    }

    ~DirectoryTree() { freeTree(root); }
};

int main() {
    DirectoryTree dt;

    dt.createFolder("home/user/documents");
    dt.createFolder("home/user/downloads");
    dt.createFolder("home/user/pictures");
    dt.createFile("home/user/documents/resume.pdf");
    dt.createFile("home/user/documents/notes.txt");
    dt.createFile("home/user/downloads/setup.exe");

    dt.list();

    dt.deleteNode("downloads");
    dt.list();

    return 0;
}
