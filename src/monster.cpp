#include "monster.h"
#include <iostream>
Monster::Monster(const std::string& name, int hp, int ac, int bonus, int damage, int perception)
    : Combatant(name, "Monster", hp, ac, bonus, damage, perception) {}
void Monster::describe() const {
    std::cout << name << " | Monster | HP: " << current_hp << " | AC: " << armor_class << " | Initiative: " << initiative << '\n';
}
void Monster::take_turn(Combatant* roster[], int count) {
    for (int i = 0; i < count; ++i) {
        if (roster[i]->get_side() == "Hero" && roster[i]->is_alive()) {
            attack(*roster[i]);
            return;
        }
    }
}
