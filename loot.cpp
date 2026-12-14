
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
Item makeItem(int id, string nama, string kategori, int berat) {
    Item x = {id, nama, kategori, berat};
    return x;
}

void createList(InventoryDLL &inv) {
    inv.first = nullptr;
    inv.last = nullptr;
}

adrDLL createElementDLL(Item x) {
    adrDLL p = new NodeDLL;
    p->info = x;
    p->prev = nullptr;
    p->next = nullptr;
    return p;
}

void insertLastDLL(InventoryDLL &inv, adrDLL p) {
    if (inv.first == nullptr) {
        inv.first = p;
        inv.last = p;
    } else {
        p->prev = inv.last;
        inv.last->next = p;
        inv.last = p;
    }
}

void printInventory(InventoryDLL inv, Player p) {
    cout << "\n--- BACKPACK (" << p.currentWeight << "/" << p.maxWeight
         << " | HP: " << p.hp << "/100) ---\n";
    if (inv.first == nullptr) {
        cout << "Tas kosong.\n";
        return;
    }
    adrDLL curr = inv.first;
    while (curr != nullptr) {
        cout << "[" << curr->info.id << "] " << curr->info.nama
             << " (" << curr->info.kategori << ", Berat: " << curr->info.berat << ")\n";
        curr = curr->next;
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
adrDLL searchDLL(InventoryDLL inv, int id) {
    adrDLL curr = inv.first;
    while (curr != nullptr) {
        if (curr->info.id == id) return curr;
        curr = curr->next;
    }
    return nullptr;
}

void deleteNodeDLL(InventoryDLL &inv, adrDLL p) {
    if (p == nullptr) return;
    if (p == inv.first && p == inv.last) {
        inv.first = nullptr;
        inv.last = nullptr;
    } else if (p == inv.first) {
        inv.first = p->next;
        inv.first->prev = nullptr;
    } else if (p == inv.last) {
        inv.last = p->prev;
        inv.last->next = nullptr;
    } else {
        p->prev->next = p->next;
        p->next->prev = p->prev;
    }
    delete p;
}
void useHeal(InventoryDLL &inv, Player &p, int id) {
    adrDLL found = searchDLL(inv, id);
    if (found == nullptr || found->info.kategori != "Healing") {
        cout << "Item Healing tidak valid.\n";
        return;
    }
    p.hp += 30;
    if (p.hp > 100) p.hp = 100;
    p.currentWeight -= found->info.berat;
    cout << "Menggunakan " << found->info.nama << ". HP sekarang: " << p.hp << "\n";
    deleteNodeDLL(inv, found);
}

void upgradeBag(Player &p) {
    if (p.maxWeight >= 200) {
        cout << "Kapasitas tas sudah maksimal (200).\n";
        return;
    }
    p.maxWeight += 50;
    cout << "Tas di-upgrade! Kapasitas sekarang: " << p.maxWeight << "\n";
}
void lootItem(adrBST &area, InventoryDLL &inv, Player &p, int id) {
    adrBST found = searchBST(area, id);
    if (found == nullptr) {
        cout << "Item tidak ada di area.\n";
        return;
    }
    if (p.currentWeight + found->info.berat > p.maxWeight) {
        cout << "Tas penuh! Upgrade tas atau drop item lain.\n";
        return;
    }
    Item diambil = found->info;
    p.currentWeight += diambil.berat;
    insertLastDLL(inv, createElementDLL(diambil));
    deleteBST(area, id);
    cout << diambil.nama << " masuk ke tas.\n";
}

void dropItem(adrBST &area, InventoryDLL &inv, Player &p, int id) {
    adrDLL found = searchDLL(inv, id);
    if (found == nullptr) {
        cout << "Item tidak ada di tas.\n";
        return;
    }
    Item dibuang = found->info;
    p.currentWeight -= dibuang.berat;
    deleteNodeDLL(inv, found);
    insertBST(area, createNodeBST(dibuang));
    cout << dibuang.nama << " di-drop ke area.\n";
}
