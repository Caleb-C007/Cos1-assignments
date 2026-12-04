#pragma once
#include <string>

    class Enemy {
    protected:
        std::string name;
        int hp;
        int attackPower;
        int goldDrop;

    public:
        Enemy(std::string enemyName, int health, int attack ,int gold = 0);
        virtual ~Enemy() = default; 

        void takeDamage(int amount);
        bool isAlive() const;

        std::string getName() const;
        int getHp() const;
        int getAttack() const;
        int getGoldDrop() const;
    };



