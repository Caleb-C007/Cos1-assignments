#include "Enemy.h"
#include <iostream>

Enemy::Enemy(std::string enemyName, int health, int attack, int gold) {
    name = enemyName;
    hp = health;
    attackPower = attack;
    goldDrop = gold;
}

int Enemy::getGoldDrop() const { return goldDrop; }



void Enemy::takeDamage(int amount) {
    hp -= amount;
    if (hp < 0) {
        hp = 0;
    }
    std::cout << "\033[31m" << name << " takes " << amount << " damage! (HP: " << hp << ")\033[0m\n";
}

bool Enemy::isAlive() const {
    return hp > 0;
}

std::string Enemy::getName() const { return name; }
int Enemy::getHp() const { return hp; }
int Enemy::getAttack() const { return attackPower; }
