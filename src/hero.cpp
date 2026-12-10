#include "hero.h"
#include <iostream>
Hero::Hero(const std::string& name, int hp, int ac, int bonus, int damage, int perception)
    : Combatant(name, "Hero", hp, ac, bonus, damage, perception) {}
void Hero::describe() const {
    std::cout << name << " | Hero | HP: " << current_hp << " | AC: " << armor_class << " | Initiative: " << initiative << '\n';
}
void Hero::take_turn(Combatant* roster[], int count) {
    Combatant* target = nullptr;
    // Keep the first target when HP is tied.
    for (int i = 0; i < count; ++i) {
        if (roster[i]->get_side() == "Monster" && roster[i]->is_alive() &&
            (!target || roster[i]->get_current_hp() < target->get_current_hp())) target = roster[i];
    }
    if (target) attack(*target);
}
