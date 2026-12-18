#include "Goblin.h"
#include <iostream>
Goblin::Goblin(std::string goblinName, int health, int attack, int clubDmg, int gold)
    : Enemy(goblinName, health, attack, gold) {
    ClubDamage = clubDmg;
}


int Goblin::UseClub() {
    std::cout << name << " swings its club!\n";
    std::cout << "\033[33m" << name << " sets club on fire for "
        << ClubDamage << " bonus damage!\033[0m\n";
    return getAttack() + ClubDamage; 

}
Goblin goblin("Forest Goblin", 50, 10, 15, 25);

