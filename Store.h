#pragma once
#include <vector>
#include <iostream>
#include "Item.h"
#include "Player.h"
#include "Inventory.h"

class Store {
public:
    std::vector<Item> stock;  // items available to buy

    Store();
    void buildStock();

    // The full store interaction — buy and sell
    void storeMenu(Player& player, Inventory& inventory);

private:
    void showStock(int playerGold);
    void showSellable(Inventory& inventory);
    void buyItem(int index, Player& player, Inventory& inventory);
    void sellItem(int index, Player& player, Inventory& inventory);
};
