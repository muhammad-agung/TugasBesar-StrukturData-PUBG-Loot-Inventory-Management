
#include "loot.h"

void createTree(adrBST &root) {
    root = nullptr;
}

adrBST createNodeBST(Item x) {
    adrBST p = new NodeBST;
    p->info = x;
    p->left = nullptr;
    p->right = nullptr;
    return p;
}

void insertBST(adrBST &root, adrBST p) {
    if (root == nullptr) {
        root = p;
    } else if (p->info.id < root->info.id) {
        insertBST(root->left, p);
    } else if (p->info.id > root->info.id) {
        insertBST(root->right, p);
    }
}

void printLoot(adrBST root) {
    if (root != nullptr) {
        printLoot(root->left);
        cout << "[" << root->info.id << "] " << root->info.nama
             << " (" << root->info.kategori << ", Berat: " << root->info.berat << ")\n";
        printLoot(root->right);
    }
}
