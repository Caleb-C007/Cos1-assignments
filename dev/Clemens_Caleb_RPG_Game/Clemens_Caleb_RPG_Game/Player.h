#pragma once
#include <iostream>
#include <string>
#include "Item.h"
#include "inventory.h"

class Player {
private:
    std::string mName;
    int mHealth;
    int mMaxHealth;
    int armor = 0;
    
    
    

    


public:
    Player(std::string name = "Hero", int maxHealth = 100)
    {
        mName = name;
        mHealth = maxHealth;
        mMaxHealth = maxHealth;
    }

  
    
    void SetArmor(int amount) { armor = amount; }


    int GetArmor() const { return armor; }
    
    void TakeDamage(int damage)
    {
        int blockedDamage = armor;
        int actualDamage = damage - blockedDamage;

        if (actualDamage < 1)
        {
            actualDamage = 1;
            blockedDamage = damage - 1;
        }

        mHealth -= actualDamage;

        if (mHealth < 0)
        {
            mHealth = 0;
        }

        if (blockedDamage > 0)
        {
            std::cout << "Your armor blocked "
                << blockedDamage
                << " damage! ";
        }

        std::cout << "You took "
            << actualDamage
            << " damage.\n";
    }



    int GetHealth()  
    {
        return mHealth;
    }


    void SetHealth(int health)
    {
        if (health < 0)
        {
            mHealth = 0;
        }
        else if (health > mMaxHealth)
        {
            mHealth = mMaxHealth;
        }
        else
        {
            mHealth = health;
        }
    }


    void Heal(int amount) 
    {
            mHealth += amount;

            if (mHealth > mMaxHealth)
            {
                mHealth = mMaxHealth;
            }
    }

    void ShowHealth()
    {
        std::cout << mName
            << " Health: "
            << mHealth
            << "/"
            << mMaxHealth
            << "\n";
    }
};





