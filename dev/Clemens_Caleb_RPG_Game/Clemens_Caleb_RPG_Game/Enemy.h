#pragma once
#include <string>
#include <cstdlib> 

class Enemy {
protected:
    std::string name;
    int hp;
    int attackPower;
    int goldDrop;
    int attack; 

public:
    Enemy(std::string enemyName, int health, int attack, int gold = 50 + rand() % 101);
    virtual ~Enemy() = default;
    

    void takeDamage(int amount);
    bool isAlive() const;

    std::string getName() const;
    int getHp() const;
    int getAttack() const;
    int getGoldDrop() const;

   
    virtual int specialAttack() { return getAttack(); }
};




