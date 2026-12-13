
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

adrBST searchBST(adrBST root, int id) {
    if (root == nullptr || root->info.id == id) return root;
    if (id < root->info.id) return searchBST(root->left, id);
    return searchBST(root->right, id);
}

void deleteBST(adrBST &root, int id) {
    if (root == nullptr) return;
    if (id < root->info.id) {
        deleteBST(root->left, id);
    } else if (id > root->info.id) {
        deleteBST(root->right, id);
    } else {
        if (root->left == nullptr) {
            adrBST temp = root->right;
            delete root;
            root = temp;
        } else if (root->right == nullptr) {
            adrBST temp = root->left;
            delete root;
            root = temp;
        } else {
            adrBST succ = root->right;
            while (succ->left != nullptr) succ = succ->left;
            root->info = succ->info;
            deleteBST(root->right, succ->info.id);
        }
    }
}
