#pragma once
#include <iostream>
#include <string>
#include "Item.h"

class Player {
private:
    std::string mName;
    int mHealth;
    int mMaxHealth;
    
    
    
    

    


public:
    Player(std::string name = "Hero", int maxHealth = 100) 
    {
        mName = name;
        mMaxHealth = maxHealth;
        mHealth = maxHealth;

    }

  
    

    


    int GetHealth()  
    {
        return mHealth;
    }


    void SetHealth(int health) 
    {
        if (health > mMaxHealth) 
        {
            mHealth = mMaxHealth;
        }
        else if (health < 0) 
        {
            mHealth = 0;
        }
        else 
        {
            mHealth = health;
        }
    }


    void TakeDamage(int amount) 
    {
        SetHealth(mHealth - amount);
    }

    void Heal(int amount) 
    {
        SetHealth(mHealth + amount);
    }

    void ShowHealth()  
    {
        std::cout << mName << " Health: " << mHealth << "/" << mMaxHealth << "\n";
    }
};






