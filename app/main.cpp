#include "hero.h"
#include "monster.h"
#include "roster.h"
#include <iostream>
#include <cstdlib>
int main() {
    std::srand(1437);
    const int count = 5;
    Combatant* roster[10] = {
        new Hero("Valeros",24,18,9,8,5),
        new Hero("Merisiel",15,18,7,7,7),
        new Monster("Giant Rat",8,15,7,4,5),
        new Monster("Giant Spider",16,17,9,5,7),
        new Monster("Skeleton Guard",4,16,6,4,2)
    };
    for (int i = 0; i < count; ++i) roster[i]->roll_initiative();
    sort_by_initiative(roster,count);
    int round = 0;
    std::string choice;
    std::cout << "=== Otari Encounter Roster ===\n";
    while (true) {
        std::cout << "\n1. Print roster\n2. Run one combat round\n3. Find a combatant by name\n4. Quit\nChoice: ";
        if (!std::getline(std::cin,choice) || choice == "4") break;
        if (choice == "1") print_roster(roster,count);
        else if (choice == "2") {
            if (combat_over(roster,count)) { std::cout << "Combat is already over.\n"; continue; }
            std::cout << "Round " << ++round << '\n';
            run_round(roster,count);
            if (combat_over(roster,count)) {
                bool heroes = false;
                for (int i = 0; i < count; ++i)
                    if (roster[i]->is_alive() && roster[i]->get_side() == "Hero") heroes = true;
                std::cout << (heroes ? "Heroes" : "Monsters") << " win!\n";
            }
        } else if (choice == "3") {
            std::string name;
            std::cout << "Exact name: ";
            if (!std::getline(std::cin,name)) break;
            int index = find_by_name(roster,count,name);
            if (index == -1) std::cout << "Not found.\n";
            else roster[index]->describe();
        } else std::cout << "Invalid choice.\n";
    }
    // The roster owns these objects, so release each one once.
    for (int i = 0; i < count; ++i) delete roster[i];
    return 0;
}
#include "hero.h"
#include "monster.h"
#include "roster.h"
#include <iostream>
#include <cstdlib>
int main() {
    std::srand(1437);
    const int count = 5;
    Combatant* roster[10] = {
        new Hero("Valeros",24,18,9,8,5),
        new Hero("Merisiel",15,18,7,7,7),
        new Monster("Giant Rat",8,15,7,4,5),
        new Monster("Giant Spider",16,17,9,5,7),
        new Monster("Skeleton Guard",4,16,6,4,2)
    };
    for (int i = 0; i < count; ++i) roster[i]->roll_initiative();
    sort_by_initiative(roster,count);
    int round = 0;
    std::string choice;
    std::cout << "=== Otari Encounter Roster ===\n";
    while (true) {
        std::cout << "\n1. Print roster\n2. Run one combat round\n3. Find a combatant by name\n4. Quit\nChoice: ";
        if (!std::getline(std::cin,choice) || choice == "4") break;
        if (choice == "1") print_roster(roster,count);
        else if (choice == "2") {
            if (combat_over(roster,count)) { std::cout << "Combat is already over.\n"; continue; }
            std::cout << "Round " << ++round << '\n';
            run_round(roster,count);
            if (combat_over(roster,count)) {
                bool heroes = false;
                for (int i = 0; i < count; ++i)
                    if (roster[i]->is_alive() && roster[i]->get_side() == "Hero") heroes = true;
                std::cout << (heroes ? "Heroes" : "Monsters") << " win!\n";
            }
        } else if (choice == "3") {
            std::string name;
            std::cout << "Exact name: ";
            if (!std::getline(std::cin,name)) break;
            int index = find_by_name(roster,count,name);
            if (index == -1) std::cout << "Not found.\n";
            else roster[index]->describe();
        } else std::cout << "Invalid choice.\n";
    }
    // The roster owns these objects, so release each one once.
    for (int i = 0; i < count; ++i) delete roster[i];
    return 0;
}

