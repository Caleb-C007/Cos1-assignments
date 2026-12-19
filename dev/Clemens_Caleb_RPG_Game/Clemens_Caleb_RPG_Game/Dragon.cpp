#include <iostream>
#include "Dragon.h"

Dragon::Dragon(std::string dragonName, int health, int attack, int fireDmg, int gold)
    : Enemy(dragonName, health, attack, gold) {
    fireDamage = fireDmg;
}


int Dragon::breatheFire() {
    std::cout << "\033[33m" << name << " breathes scorching fire for "
        << fireDamage << " bonus damage!\033[0m\n";
    return getAttack() + fireDamage;
}