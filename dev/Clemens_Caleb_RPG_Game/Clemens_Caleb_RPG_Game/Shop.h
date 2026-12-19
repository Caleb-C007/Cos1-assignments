#pragma once
#include <string>
#include <vector>
#include "Inventory.h"
#include "Item.h"

class Shop
{
private:
    struct ShopItem
    {
        Item item;
        int quantity;

        ShopItem(const Item& i, int q)
            : item(i), quantity(q)
        {
        }
    };

    std::vector<ShopItem> mStock;

    // Helper for strict integer validation
    int ReadValidatedInt(const std::string& prompt) const;

public:
    void AddStock(const Item& item, int quantity);
    void DisplayStock() const;
    bool BuyItem(Inventory& player, const std::string& itemName);
    bool SellItem(Inventory& player, const std::string& itemName);
    void Enter(Inventory& player, const std::string& playerName);
};
