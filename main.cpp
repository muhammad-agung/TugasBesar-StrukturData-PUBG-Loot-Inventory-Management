#include <iostream>
#include "loot.h"

using namespace std;

int main() {
    adrBST area;
    InventoryDLL bag;
    Player player = {60, 100, 0};

    createTree(area);
    createList(bag);

    insertBST(area, createNodeBST(makeItem(103, "Medkit", "Healing", 20)));
    insertBST(area, createNodeBST(makeItem(101, "M416", "Weapon", 55)));
    insertBST(area, createNodeBST(makeItem(105, "Vest Lv.2", "Equipment", 40)));
    insertBST(area, createNodeBST(makeItem(102, "AKM", "Weapon", 60)));
    insertBST(area, createNodeBST(makeItem(104, "First Aid", "Healing", 10)));

    int pilih, id;
    do {
        cout << "\n=== PUBG LOOT & INVENTORY ===\n";
        cout << "HP: " << player.hp << "/100 | Tas: " << player.currentWeight << "/" << player.maxWeight << "\n";
        cout << "1. Lihat Loot Area (BST)\n";
        cout << "2. Ambil Loot\n";
        cout << "3. Lihat Backpack (DLL)\n";
        cout << "4. Pakai Healing\n";
        cout << "5. Upgrade Kapasitas Tas\n";
        cout << "6. Drop Item\n";
        cout << "0. Keluar\n";
        cout << "Pilih: ";
        cin >> pilih;

        switch (pilih) {
            case 1:
                cout << "\n--- LOOT AREA ---\n";
                if (area == nullptr) cout << "Loot habis.\n";
                else printLoot(area);
                break;
            case 2:
                cout << "ID Loot: "; cin >> id;
                lootItem(area, bag, player, id);
                break;
            case 3:
                printInventory(bag, player);
                break;
            case 4:
                cout << "ID Healing: "; cin >> id;
                useHeal(bag, player, id);
                break;
            case 5:
                upgradeBag(player);
                break;
            case 6:
                cout << "ID Item di tas: "; cin >> id;
                dropItem(area, bag, player, id);
                break;
            case 0:
                cout << "Keluar.\n";
                break;
            default:
                cout << "Menu tidak valid.\n";
        }
    } while (pilih != 0);

    return 0;
}
