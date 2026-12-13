#ifndef LOOT_H_INCLUDED
#define LOOT_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct Item {
    int id;
    string nama;
    string kategori;
    int berat;
};

struct Player {
    int hp;
    int maxWeight;
    int currentWeight;
};

typedef struct NodeBST* adrBST;
struct NodeBST {
    Item info;
    adrBST left;
    adrBST right;
};

void createTree(adrBST &root);
adrBST createNodeBST(Item x);
void insertBST(adrBST &root, adrBST p);
adrBST searchBST(adrBST root, int id);
void deleteBST(adrBST &root, int id);
void printLoot(adrBST root);

typedef struct NodeDLL* adrDLL;
struct NodeDLL {
    Item info;
    adrDLL prev;
    adrDLL next;
};

struct InventoryDLL {
    adrDLL first;
    adrDLL last;
};

void createList(InventoryDLL &inv);
adrDLL createElementDLL(Item x);
void insertLastDLL(InventoryDLL &inv, adrDLL p);
adrDLL searchDLL(InventoryDLL inv, int id);
void deleteNodeDLL(InventoryDLL &inv, adrDLL p);
void printInventory(InventoryDLL inv, Player p);

Item makeItem(int id, string nama, string kategori, int berat);
void lootItem(adrBST &area, InventoryDLL &inv, Player &p, int id);
void dropItem(adrBST &area, InventoryDLL &inv, Player &p, int id);
void useHeal(InventoryDLL &inv, Player &p, int id);
void upgradeBag(Player &p);

#endif // LOOT_H_INCLUDED
