#include <iostream>
#include "Player.h"
#include "Shop.h"


enum class MenuChoice
{
    Heal = 1,
    Fight,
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
            std::cout << "\033[32m 1. Heal;\033[0m\n";
            std::cout << "\033[32m 2. Fight;\033[0m\n";
            std::cout << "\033[32m 3. Shop;\033[0m\n";
            std::cout << "\033[32m 4. Exit;\033[0m\n";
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
        case MenuChoice::Heal:
            std::cout << "Healing...\n";
            player1.Heal(20);
            player1.ShowHealth();
            break;
        case MenuChoice::Fight:
            std::cout << "Fighting...\n";
            player1.ShowHealth();
            break;
        case MenuChoice::Shop:
            std::cout << "Opening shop...\n";
            blacksmith.Enter(PlayerInventory);
            blacksmith.AddStock(Item("blue lightsaber", 60));
            blacksmith.AddStock(Item("old storm trooper blaster", 40));
            blacksmith.AddStock(Item("Health elixer", 20));
            std::cout << "Welcome to the Blacksmith!\n";
            blacksmith.Enter(player);

            std::cout << "\033[33mYou left the shop with " << player.GetGold() << " gold.;\033[0m\n";
            std::cout << "\nYou left the shop with " << player.GetGold() << " gold.\n";
            break;
        case MenuChoice::Exit:
            std::cout << "\033[31m Goodbye!\033[0m\n";
            
            break;
        default:
            std::cout << "\033[31m Invalid choice. Please enter 1, 2,3 Or 4.\033[0m\n";
          
            break;
        }
    } while (menuInput != MenuChoice::Exit);
};
