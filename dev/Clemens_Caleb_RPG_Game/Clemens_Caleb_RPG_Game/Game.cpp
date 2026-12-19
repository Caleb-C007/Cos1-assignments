#include "Game.h"
#include "Dragon.h"
#include "Goblin.h"
#include <iostream>
#include <cstdlib>
#include <stdexcept>

Game::Game()
    : mInventory(5, 0), mHasCaughtBreath(false)
{
    InitializeShop();
}

void Game::InitializeShop()
{
    mBlacksmith.AddStock(Item("Health Elixer", 20), 5);
    mBlacksmith.AddStock(Item("Wooden Sword", 0), 1);
    mBlacksmith.AddStock(Item("Blue Lightsaber", 175), 1);
    mBlacksmith.AddStock(Item("Old Stormtrooper Blaster", 70), 1);
    mBlacksmith.AddStock(Item("Beskar Chestplate", 200), 1);
    mBlacksmith.AddStock(Item("Stormtrooper Armor", 75), 1);
    mBlacksmith.AddStock(Item("Chain Mail", 15), 1);
}

void Game::SetupPlayer()
{
    std::cout << "Enter your name: ";
    std::getline(std::cin, mPlayerName);

    if (mPlayerName.empty())
    {
        mPlayerName = "Adventure";
    }

    std::cout << "Hello, " << mPlayerName << "!\n";
    std::cout << "Please enter the shop " << mPlayerName << " to claim your free sword!\n";

    mPlayer = Player(mPlayerName, 100);
}

int Game::ReadValidatedInt(const std::string& prompt) const
{
    std::string input;
    while (true)
    {
        std::cout << prompt;
        std::getline(std::cin, input);

        if (input.empty())
        {
            std::cout << "\033[31mInvalid input. Please enter a number.\033[0m\n";
            continue;
        }

        try
        {
            size_t processedChars = 0;
            int value = std::stoi(input, &processedChars);

            // Reject entries containing extra characters (e.g., "1abc" or "2 3")
            if (processedChars != input.length())
            {
                std::cout << "\033[31mInvalid input. Extra characters are not allowed.\033[0m\n";
                continue;
            }

            return value;
        }
        catch (const std::invalid_argument&)
        {
            std::cout << "\033[31mInvalid input. Please enter a valid number.\033[0m\n";
        }
        catch (const std::out_of_range&)
        {
            std::cout << "\033[31mNumber out of range. Try again.\033[0m\n";
        }
    }
}

int Game::GetEquippedWeaponDamage(std::string& outWeaponName) const
{
    if (mInventory.HasItem("Blue Lightsaber"))
    {
        outWeaponName = "Blue Lightsaber";
        return 55;
    }
    if (mInventory.HasItem("Old Stormtrooper Blaster"))
    {
        outWeaponName = "Old Stormtrooper Blaster";
        return 27;
    }
    if (mInventory.HasItem("Wooden Sword"))
    {
        outWeaponName = "Wooden Sword";
        return 15;
    }

    outWeaponName = "fists";
    return 10;
}

void Game::ApplyEquippedArmor()
{
    mPlayer.SetArmor(0);

    if (mInventory.HasItem("Beskar Chestplate"))
    {
        mPlayer.SetArmor(30);
    }
    else if (mInventory.HasItem("Stormtrooper Armor"))
    {
        mPlayer.SetArmor(20);
    }
    else if (mInventory.HasItem("Chain Mail"))
    {
        mPlayer.SetArmor(15);
    }
}

void Game::ExecuteEnemyTurn(Enemy* enemy)
{
    // 35% chance to use special attack during the enemy's turn
    if (std::rand() % 100 < 35)
    {
        int specialDmg = enemy->specialAttack();
        mPlayer.TakeDamage(specialDmg);
    }
    else
    {
        std::cout << enemy->getName() << " attacks you!\n";
        mPlayer.TakeDamage(enemy->getAttack());
    }

    mPlayer.ShowHealth();
    std::cout << "------------------------\n";
}

void Game::HandleFight()
{
    if (mPlayer.GetHealth() <= 0)
    {
        std::cout << "\033[31mYou are defeated! Visit the shop to recover first.\033[0m\n";
        return;
    }

    std::cout << "\033[33m=== BATTLE START ===\033[0m\n";

    std::string weaponName;
    int playerDamage = GetEquippedWeaponDamage(weaponName);
    ApplyEquippedArmor();

    Dragon dragon("Dragon", 300, 35, 45);
    Goblin goblin("Forest Goblin", 75, 16, 35);

    Enemy* enemy = (std::rand() % 2 == 0)
        ? static_cast<Enemy*>(&dragon)
        : static_cast<Enemy*>(&goblin);

    std::cout << "A wild " << enemy->getName() << " appears!\n\n";

    bool fled = false;

    while (mPlayer.GetHealth() > 0 && enemy->isAlive())
    {
        std::cout << "Your Turn! Choose an action:\n"
            << "1. Fight\n"
            << "2. Heal\n"
            << "3. Run\n";

        int battleChoice = ReadValidatedInt("Choice: ");

        if (battleChoice == 1)
        {
            std::cout << "You attack " << enemy->getName() << " with your " << weaponName << "!\n";
            enemy->takeDamage(playerDamage);

            if (!enemy->isAlive())
            {
                break;
            }
        }
        else if (battleChoice == 2)
        {
            if (mInventory.UseItem("Health Elixer"))
            {
                std::cout << "\033[32mYou drink a Health Elixer! (+100 HP)\033[0m\n";
                mPlayer.Heal(100);
            }
            else
            {
                if (mHasCaughtBreath)
                {
                    std::cout << "You try to catch your breath, but you are already exhausted!\n";
                }
                else
                {
                    std::cout << "You have no Health Elixer! You catch your breath (+10 HP).\n";
                    mPlayer.Heal(10);
                    mHasCaughtBreath = true;
                }
            }

            mPlayer.ShowHealth();
            // No 'continue' here—enemy gets its turn after you heal!
        }
        else if (battleChoice == 3)
        {
            std::cout << "\033[33mYou ran away safely from " << enemy->getName() << "!\033[0m\n";
            fled = true;
            break;
        }
        else
        {
            std::cout << "\033[31mInvalid choice! Enter 1, 2, or 3.\033[0m\n\n";
            continue;
        }

        ExecuteEnemyTurn(enemy);
    }

    if (!enemy->isAlive())
    {
        int reward = enemy->getGoldDrop();
        mInventory.SetGold(mInventory.GetGold() + reward);

        std::cout << "\033[32mVictory! You defeated " << enemy->getName()
            << " and looted " << reward << " gold!\033[0m\n";
    }
    else if (!fled && mPlayer.GetHealth() <= 0)
    {
        std::cout << "\033[31mYou were defeated...\033[0m\n";
    }
}

void Game::HandleShop()
{
    std::cout << "\033[95mOpening shop...\033[0m\n";
    std::cout << "\033[95mWelcome to the Blacksmith!\033[0m\n";

    if (mPlayer.GetHealth() <= 0)
    {
        std::cout << "\033[36mThe shopkeeper patches you up and restores your health!\033[0m\n";
        mPlayer.Heal(100);
    }

    mBlacksmith.Enter(mInventory, mPlayerName);

    std::cout << "\033[33mYou left the shop with " << mInventory.GetGold() << " gold.\033[0m\n";
}

void Game::Run()
{
    SetupPlayer();

    MenuChoice menuInput;

    do
    {
        std::cout << "\033[32m=== MAIN MENU ===\033[0m\n";
        std::cout << "\033[32m1. Fight\033[0m\n";
        std::cout << "\033[32m2. Shop\033[0m\n";
        std::cout << "\033[32m3. Exit\033[0m\n";

        int choiceNum = ReadValidatedInt("\033[32mEnter your choice: \033[0m");
        menuInput = static_cast<MenuChoice>(choiceNum);

        switch (menuInput)
        {
        case MenuChoice::Fight:
            HandleFight();
            break;

        case MenuChoice::Shop:
            HandleShop();
            break;

        case MenuChoice::Exit:
            std::cout << "\033[31mGoodbye!\033[0m\n";
            break;

        default:
            std::cout << "\033[31mInvalid choice. Please enter 1, 2, or 3.\033[0m\n";
            break;
        }
    } while (menuInput != MenuChoice::Exit);
}

