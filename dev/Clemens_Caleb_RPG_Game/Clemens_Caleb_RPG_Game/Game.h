#pragma once
#include <string>
#include "Player.h"
#include "Inventory.h"
#include "Shop.h"
#include "Enemy.h"

enum class MenuChoice
{
    Fight = 1,
    Shop,
    Exit
};

class Game
{
private:
    Player mPlayer;
    Inventory mInventory;
    Shop mBlacksmith;
    std::string mPlayerName;
    bool mHasCaughtBreath;

    void InitializeShop();
    void SetupPlayer();
    int ReadValidatedInt(const std::string& prompt) const;

    void HandleFight();
    void HandleShop();
    int GetEquippedWeaponDamage(std::string& outWeaponName) const;
    void ApplyEquippedArmor();
    void ExecuteEnemyTurn(Enemy* enemy);

public:
    Game();
    void Run();
};

#pragma once
