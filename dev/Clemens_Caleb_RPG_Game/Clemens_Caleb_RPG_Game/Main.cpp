#include <iostream>
#include "Player.h"
#include "Shop.h"
#include "Enemy.h"
#include "Dragon.h"


enum class MenuChoice
{
    Fight = 1,
    Shop,
    Exit,
};

int main()
{
    std::string userInput;
    int choiceNum;
    MenuChoice menuInput;
    Inventory player(5, 100);
    Inventory PlayerInventory;
    Shop blacksmith;
    blacksmith.AddStock(Item("blue lightsaber", 60));
    blacksmith.AddStock(Item("old storm trooper blaster", 40));
    blacksmith.AddStock(Item("Health elixer", 20));

    std::string name;

    std::cout << "Enter your name: ";
    std::getline(std::cin, name);

    std::cout << "Hello, " << name << "!\n";
    Player player1(name, 100);



    do {
            std::cout << "\033[32m == = MAIN MENU == =;\033[0m\n";
            std::cout << "\033[32m 1. Fight;\033[0m\n";
            std::cout << "\033[32m 2. Shop;\033[0m\n";
            std::cout << "\033[32m 3. Exit;\033[0m\n";
            std::cout << "\033[32m Enter your choice;\033[0m\n";

        std::getline(std::cin, userInput);
        try {
            choiceNum = std::stoi(userInput);
        }
        catch (...) {
            choiceNum = 0;
        }


        menuInput = static_cast<MenuChoice>(choiceNum);

        switch (menuInput) {

        case MenuChoice::Fight: {
            std::cout << "\033[33m=== BATTLE START ===\033[0m\n";

            
            int playerDamage = 10; 
            std::string weaponName = "fists";

            if (player.HasItem("blue lightsaber")) {
                playerDamage = 45;
                weaponName = "blue lightsaber";
            }
            else if (player.HasItem("old storm trooper blaster")) {
                playerDamage = 25;
                weaponName = "old storm trooper blaster";
            }

            Dragon enemy("Red Dragon", 100, 15, 25);
            std::cout << "A wild " << enemy.getName() << " appears!\n\n";

            bool fled = false;

            while (player1.GetHealth() > 0 && enemy.isAlive()) {
               
                std::cout << "Your Turn! Choose an action:\n"
                    << "1. Fight\n"
                    << "2. Heal\n"
                    << "3. Run\n"
                    << "Choice: ";

                std::string battleInput;
                std::getline(std::cin, battleInput);

                if (battleInput == "1") {
                   
                    std::cout << "You attack " << enemy.getName() << " with your " << weaponName << "!\n";
                    enemy.takeDamage(playerDamage);

                    if (!enemy.isAlive()) {
                        std::cout << "\033[32mVictory! You defeated " << enemy.getName() << "!\033[0m\n";
                        break;
                    }
                }
                else if (battleInput == "2") {
                   
                    if (player.UseItem("Health elixer")) {
                        std::cout << "\033[32mYou drink a Health elixer! (+40 HP)\033[0m\n";
                        player1.Heal(40);
                    }
                    else {
                        std::cout << "You have no Health elixer! You catch your breath (+10 HP).\n";
                        player1.Heal(10);
                    }
                    player1.ShowHealth();
                }
                else if (battleInput == "3") {
                   
                    std::cout << "\033[33mYou ran away safely from " << enemy.getName() << "!\033[0m\n";
                    fled = true;
                    break;
                }
                else {
                    std::cout << "\033[31mInvalid choice! Enter 1, 2, or 3.\033[0m\n\n";
                    continue; 
                }

                
                std::cout << enemy.getName() << " attacks you!\n";
                player1.TakeDamage(enemy.getAttack());
                player1.ShowHealth();
                std::cout << "------------------------\n";
            }

            if (!fled && player1.GetHealth() <= 0) {
                std::cout << "\033[31mYou were defeated...\033[0m\n";
            }

            break;
        }


           
            player1.ShowHealth();

            break;
        case MenuChoice::Shop:
            std::cout << "Opening shop...\n";
            std::cout << "Welcome to the Blacksmith!\n";
            blacksmith.Enter(player,name);
            std::cin.ignore();
            blacksmith.AddStock(Item("blue lightsaber", 60));
            blacksmith.AddStock(Item("old storm trooper blaster", 40));
            blacksmith.AddStock(Item("Health elixer", 20));
            

            std::cout << "\033[33mYou left the shop with " << player.GetGold() << " gold.;\033[0m\n";
            break;
        case MenuChoice::Exit:
            std::cout << "\033[31m Goodbye!\033[0m\n";
            
            break;
        default:
            std::cout << "\033[31m Invalid choice. Please enter 1, 2,or 3.\033[0m\n";
          
            break;
        }
    } while (menuInput != MenuChoice::Exit);

   



};
