#include <iostream>
#include "Player.h"
#include "Shop.h"
#include "Enemy.h"
#include "Dragon.h"
#include "Goblin.h"


enum class MenuChoice
{
    Fight = 1,
    Shop,
    Exit,
};

int main()
{
    bool hasCaughtBreath = false;
    std::string userInput;
    int choiceNum;
    MenuChoice menuInput;
    Inventory player(5, 0);
    Inventory PlayerInventory;
    Shop blacksmith;
    blacksmith.AddStock(Item("Health Elixer",20),5);
    blacksmith.AddStock(Item("Wooden Sword",0),1);
    blacksmith.AddStock(Item("Blue Lightsaber",175),1);
    blacksmith.AddStock(Item("Old Stormtrooper Blaster",70),1);
    blacksmith.AddStock(Item("Beskar Chestplate",200),1);
    blacksmith.AddStock(Item("Stormtrooper Armor",75),1);
    blacksmith.AddStock(Item("Chain Mail",15),1);
    
    int enemyChoice = rand() % 2;

    std::string name;

    std::cout << "Enter your name: ";
    std::getline(std::cin, name);
    if (name.empty())
    {
        name = "Adventure";
    }

    std::cout << "Hello, " << name << "!\n";
    std::cout << "Please enter the shop" " " << name << " " "to claim your free sword" "!\n";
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
            if (player1.GetHealth() <= 0) {
                std::cout << "\033[31mYou are defeated! Visit the shop to recover first.\033[0m\n";
                break;
            }

            std::cout << "\033[33m=== BATTLE START ===\033[0m\n";

            int playerDamage = 10;
            std::string weaponName = "fists";

            if (player.HasItem("Blue Lightsaber")) 
            {
                playerDamage = 55;
                weaponName = "Blue Lightsaber";
            }
            else if (player.HasItem("Old Stormtrooper Blaster")) 
            {
                playerDamage = 27;
                weaponName = "Old Stormtrooper Blaster";
            }
            else if (player.HasItem("Wooden Sword"))
            {
                playerDamage = 15;
                weaponName = "Wooden Sword";

                player1.SetArmor(0);

                if (player.HasItem("Beskar Chestplate"))
                {
                    player1.SetArmor(30);
                }
                else if (player.HasItem("Stormtrooper Armor"))
                {
                    player1.SetArmor(20);
                }
                else if (player.HasItem("Chain Mail"))
                {
                    player1.SetArmor(15);
                }

            }
            Dragon dragon("Dragon",300 , 35, 45);
            Goblin goblin("Forest Goblin", 75, 16, 35);

            Enemy* enemy;

            if (rand() % 2 == 0)
            {
                enemy = &dragon;
            }
            else
            {
                enemy = &goblin;
            }

            std::cout << "A wild " << enemy->getName() << " appears!\n\n";

            bool fled = false;

            while (player1.GetHealth() > 0 && enemy->isAlive()) {
                std::cout << "Your Turn! Choose an action:\n"
                    << "1. Fight\n"
                    << "2. Heal\n"
                    << "3. Run\n"
                    << "Choice: ";

                std::string battleInput;
                std::getline(std::cin, battleInput);

                if (battleInput == "1") {
                    std::cout << "You attack " << enemy->getName() << " with your " << weaponName << "!\n";
                    enemy->takeDamage(playerDamage);

                    if (!enemy->isAlive()) {
                        break;
                    }
                }
                else if (battleInput == "2")
                {
                    if (player.UseItem("Health Elixer"))
                    {
                        std::cout << "\033[32mYou drink a Health Elixer! (+100 HP)\033[0m\n";
                        player1.Heal(100);
                    }
                    else
                    {
                        

                      
                        if (hasCaughtBreath)
                        {
                            std::cout << "You try to catch your breath, but you are already exhausted!\n";
                        }
                        else
                        {
                            std::cout << "You have no Health Elixer! You catch your breath (+10 HP).\n";
                            player1.Heal(10);
                            hasCaughtBreath = true; 
                        }

                    }

                    player1.ShowHealth();
                    continue;   
                
                }
                else if (battleInput == "3") {
                    std::cout << "\033[33mYou ran away safely from " << enemy->getName() << "!\033[0m\n";
                    fled = true;
                    break;
                }
                else {
                    std::cout << "\033[31mInvalid choice! Enter 1, 2, or 3.\033[0m\n\n";
                    continue;
                }

                std::cout << enemy->getName() << " attacks you!\n";
                player1.TakeDamage(enemy->getAttack());
                player1.ShowHealth();
                std::cout << "------------------------\n";
            }

            if (!enemy->isAlive()) {
                int reward = enemy->getGoldDrop();
                player.SetGold(player.GetGold() + reward);

                std::cout << "\033[32mVictory! You defeated " << enemy->getName()
                    << " and looted " << reward << " gold!\033[0m\n";
            }
            else if (!fled && player1.GetHealth() <= 0) {
                std::cout << "\033[31mYou were defeated...\033[0m\n";
            }

            break;


        }

                              
        case MenuChoice::Shop:
        {
            std::cout << "\033[95m Opening shop...\033[0m\n";
            std::cout << "\033[95m Welcome to the Blacksmith!\033[0m\n";
            if (player1.GetHealth() <= 0)
            {
                std::cout << "\033[36mThe shopkeeper patches you up and restores your health!\033[0m\n";
                player1.Heal(100);

            }
              
            blacksmith.Enter(player, name);
            

            std::cout << "\033[33mYou left the shop with " << player.GetGold() << " gold.;\033[0m\n";
            break;
        }
        case MenuChoice::Exit: {
            std::cout << "\033[31mGoodbye!\033[0m\n";
            break;
        }

        default: {
            std::cout << "\033[31mInvalid choice. Please enter 1, 2, or 3.\033[0m\n";
            break;
        }
        }
        } while (menuInput != MenuChoice::Exit);


        return 0;
    }
