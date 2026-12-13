#include <iostream>
#include "loot.h"

using namespace std;

int main() {
    adrBST area;
    InventoryDLL bag;

    createTree(area);
    createList(bag);

    insertBST(area, createNodeBST(makeItem(103, "Medkit", "Healing", 20)));
    insertBST(area, createNodeBST(makeItem(101, "M416", "Weapon", 55)));
    insertBST(area, createNodeBST(makeItem(105, "Vest Lv.2", "Equipment", 40)));
    insertBST(area, createNodeBST(makeItem(102, "AKM", "Weapon", 60)));
    insertBST(area, createNodeBST(makeItem(104, "First Aid", "Healing", 10)));

    cout << "*TEST LOOT AREA (BST)*\n";
    printLoot(area);

    return 0;
}
