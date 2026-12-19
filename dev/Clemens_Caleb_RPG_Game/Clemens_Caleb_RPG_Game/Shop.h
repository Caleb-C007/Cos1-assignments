#pragma once

#include <iostream>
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

public:
    void AddStock(const Item& item, int quantity)
    {
        // Stack quantity if the item already exists in stock
        for (size_t i = 0; i < mStock.size(); ++i)
        {
            if (mStock[i].item.GetName() == item.GetName())
            {
                mStock[i].quantity += quantity;
                return;
            }
        }
        mStock.push_back(ShopItem(item, quantity));
    }

    void DisplayStock() const
    {
        std::cout << "--- Shop Inventory ---\n";

        if (mStock.empty())
        {
            std::cout << "Sold out!\n";
        }
        else
        {
            for (size_t i = 0; i < mStock.size(); ++i)
            {
                std::cout
                    << i + 1 << ". "
                    << mStock[i].item.GetName()
                    << " - "
                    << mStock[i].item.GetValue()
                    << " Gold"
                    << " (" << mStock[i].quantity
                    << " left)\n";
            }
        }

        std::cout << "----------------------\n";
    }

    bool BuyItem(Inventory& player, const std::string& itemName)
    {
        for (size_t i = 0; i < mStock.size(); ++i)
        {
            if (mStock[i].item.GetName() == itemName)
            {
                int cost = mStock[i].item.GetValue();

                if (player.GetGold() < cost)
                {
                    std::cout << "Not enough gold!\n";
                    return false;
                }

                if (!player.AddItem(mStock[i].item))
                {
                    std::cout << "Inventory full!\n";
                    return false;
                }

                player.SetGold(player.GetGold() - cost);
                mStock[i].quantity--;

                if (mStock[i].quantity <= 0)
                {
                    mStock.erase(mStock.begin() + i);
                }

                std::cout
                    << "Bought "
                    << itemName
                    << " for "
                    << cost
                    << " gold.\n";

                return true;
            }
        }

        std::cout << "Item not found.\n";
        return false;
    }

    bool SellItem(Inventory& player, const std::string& itemName)
    {
        Item soldItem;

        if (player.RemoveItem(itemName, soldItem))
        {
            int sellPrice = soldItem.GetValue() / 2;

            player.SetGold(player.GetGold() + sellPrice);
            AddStock(soldItem, 1); // Reuses AddStock so identical items stack

            std::cout
                << "Sold "
                << itemName
                << " for "
                << sellPrice
                << " gold.\n";

            return true;
        }

        std::cout << "You don't have that item.\n";
        return false;
    }

    void Enter(Inventory& player, const std::string& playerName)
    {
        bool openShop = true;

        while (openShop)
        {
            std::cout
                << "\n"
                << playerName
                << "'s SHOP (Gold: "
                << player.GetGold()
                << ")\n";

            std::cout << "1. Buy Item\n";
            std::cout << "2. Sell Item\n";
            std::cout << "3. Back To Menu\n";
            std::cout << "Choice: ";

            int shopChoice = 0;

            while (true)
            {
                try
                {
                    std::string input;
                    std::getline(std::cin, input);
                    shopChoice = std::stoi(input);
                    break;
                }
                catch (...)
                {
                    std::cout << "Invalid input. Please enter a number: ";
                }
            }

            switch (shopChoice)
            {
            case 1:
            {
                DisplayStock();
                if (mStock.empty()) break;

                std::cout << "Enter item number: ";
                int itemChoice = 0;

                try
                {
                    std::string itemInput;
                    std::getline(std::cin, itemInput);
                    itemChoice = std::stoi(itemInput);
                }
                catch (...)
                {
                    std::cout << "Invalid item number.\n";
                    break;
                }

                if (itemChoice < 1 || itemChoice > static_cast<int>(mStock.size()))
                {
                    std::cout << "Invalid item number.\n";
                    break;
                }

                BuyItem(player, mStock[itemChoice - 1].item.GetName());
                break;
            }

            case 2:
            {
                std::string itemName;
                std::cout << "Enter item name to sell: ";

                while (true)
                {
                    std::getline(std::cin, itemName);
                    if (!itemName.empty())
                    {
                        break;
                    }
                }

                SellItem(player, itemName);
                break;
            }

            case 3:
            {
                openShop = false;
                break;
            }

            default:
                std::cout << "Invalid choice.\n";
                break;
            }
        }
    }
};
