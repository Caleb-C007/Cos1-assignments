#pragma once
#pragma once
#include <iostream>
#include <vector>
#include <string>

class Item {

private:
    std::string mName;
    int mValue;

public:
    Item(std::string name = "", int value = 0) : mName(name), mValue(value) {}

    std::string GetName() const { return mName; }
    int GetValue() const { return mValue; }
};