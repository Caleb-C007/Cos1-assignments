#pragma once
#include "Inventory.h"
#include"Item.h"
class Shop
{

private:
    std::vector<Item> mStock;

public:


    void AddStock(const Item& item) {
        mStock.push_back(item);





    }
    void DisplayStock() const {
        std::cout << "--- Shop Inventory ---\n";
        for (size_t i = 0; i < mStock.size(); ++i) {
            std::cout << i + 1 << ". " << mStock[i].GetName()
                << " - " << mStock[i].GetValue() << " Gold\n";
        }
        std::cout << "----------------------\n";




    }


    bool BuyItem(Inventory& player, const std::string& itemName) {
        for (size_t i = 0; i < mStock.size(); ++i) {
            if (mStock[i].GetName() == itemName) {
                int cost = mStock[i].GetValue();


                if (player.GetGold() < cost) {
                    std::cout << "Not enough gold to buy " << itemName << "!\n";
                    return false;
                }


                if (!player.AddItem(mStock[i])) {
                    std::cout << "Your inventory is full!\n";
                    return false;
                }


                player.SetGold(player.GetGold() - cost);
                mStock.erase(mStock.begin() + i);
                std::cout << "Bought " << itemName << " for " << cost << " gold.\n";
                return true;
            }
        }
        std::cout << "Item not found in shop.\n";
        return false;
    }


    bool SellItem(Inventory& player, const std::string& itemName) {
        Item soldItem;

        if (player.RemoveItem(itemName, soldItem)) {

            int sellPrice = soldItem.GetValue() / 2;
            player.SetGold(player.GetGold() + sellPrice);
            mStock.push_back(soldItem);

            std::cout << "Sold " << itemName << " for " << sellPrice << " gold.\n";
            return true;
        }

        std::cout << "You don't have a " << itemName << " to sell.\n";
        return false;
    }
   

    void Enter(Inventory& player, const std::string& playerName)
    {
        bool OpenShop = true;
        while (OpenShop) {
            std::cout << "\n--- " << playerName << "'s SHOP & INVENTORY --- (Gold: " << player.GetGold() << ")\n"
                << "1. View Stock\n"
                << "2. Buy Item\n"
                << "3. Sell Item\n"
                << "4. back to menu\n"
                << "Choose an option: ";


            int shopChoice;
            if (!(std::cin >> shopChoice)) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Invalid input. Please enter a number.\n";
                continue;
            }

            std::string itemName;
            switch (shopChoice) {
            case 1:
                DisplayStock();

                break;

            case 2:
                DisplayStock();
                std::cout << "Enter item name to buy: ";
                std::getline(std::cin >> std::ws, itemName);
                BuyItem(player, itemName);
                break;

            case 3:
                std::cout << "Enter item name to sell: ";
                std::getline(std::cin >> std::ws, itemName);
                SellItem(player, itemName);
                break;

            case 4:
                OpenShop = false;
                break;

            default:
                std::cout << "Invalid choice.\n";
                break;
            }
        }
    }
};