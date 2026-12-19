#pragma once

#include <string>

class Player
{
private:
    std::string mName;
    int mHealth;
    int mMaxHealth;
    int mArmor = 0;

public:
    Player(std::string name = "Adventure", int maxHealth = 100);

    void SetArmor(int amount);
    int GetArmor() const;
    void TakeDamage(int damage);
    int GetHealth() const;
    void SetHealth(int health);
    void Heal(int amount);
    void ShowHealth() const;
};

