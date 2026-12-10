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

#endif // LOOT_H_INCLUDED
