#pragma once
#include <iostream>
#include <vector>
#include <string>
#include"item.h"
#include "Player.h"


class Inventory {

private:
 
    std::vector<Item> mItems;
    int mGold;
    int mMaxSize;

public:
    Inventory(int maxSize = 10, int startingGold = 0)
        : mMaxSize(maxSize), mGold(startingGold) {
    }

    int GetGold() const { return mGold; }

    void SetGold(int gold) { mGold = gold; }
   
    

    std::vector<Item>& GetItems() {
        return mItems;
    }

  

    bool AddItem(const Item& item) {
        if (mItems.size() >= mMaxSize) return false;
        mItems.push_back(item);
        return true;
    }
  
    bool HasItem(const std::string& itemName) const {
        for (const auto& item : mItems) {
            if (item.GetName() == itemName) {
                return true;
            }
        }
        return false;
    }
    bool UseItem(const std::string& itemName) {
        for (size_t i = 0; i < mItems.size(); ++i) {
            if (mItems[i].GetName() == itemName) {
                mItems.erase(mItems.begin() + i);
                return true;
            }
        }
        return false;
    

    }

    bool RemoveItem(const std::string& itemName, Item& outRemovedItem) {
        for (size_t i = 0; i < mItems.size(); ++i) {
            if (mItems[i].GetName() == itemName) {
                outRemovedItem = mItems[i];
                mItems.erase(mItems.begin() + i);
                return true;
            }
        }
        return false;
    }
};
