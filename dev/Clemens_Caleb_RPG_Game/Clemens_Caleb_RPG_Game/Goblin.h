#pragma once
#include "Enemy.h"
class Goblin :public Enemy
{
private:
	int ClubDamage;

public:
	Goblin(std::string GoblinName, int health, int attack, int clubDmg, int goldDrop = 50 + rand() % 101);
	

	int UseClub();
	int specialAttack() override { return UseClub(); }




};

