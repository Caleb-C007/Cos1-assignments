#pragma once
#include <iostream>
#include <vector>
#include <string>

class Item {

private:
    std::string mName;
    int mValue;
    int mQuantity;
public:
    Item(std::string name = "", int value = 0 , int quantity = 0 ) : mName(name), mValue(value) , mQuantity(quantity) {}

    std::string GetName() const { return mName; }
    int GetValue() const { return mValue; }
    int getQuantity() { return mQuantity; }

    
};