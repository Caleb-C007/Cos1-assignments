#pragma once
#include "Enemy.h"

class Dragon : public Enemy {
private:
    int fireDamage;


public:
    Dragon(std::string dragonName, int health, int attack, int fireDmg , int goldDrop = 50 + rand() % 101);
    

   
    int breatheFire();
    int specialAttack() override { return breatheFire(); }

   
   
    

   
};