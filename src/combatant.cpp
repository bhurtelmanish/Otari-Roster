#include "combatant.h"
#include <iostream>
#include <cstdlib>
Combatant::Combatant(const std::string& name, const std::string& side, int hp, int ac, int bonus, int damage, int perception)
    : name(name), side(side), max_hp(hp), current_hp(hp), armor_class(ac), attack_bonus(bonus), damage(damage), initiative_modifier(perception), initiative(0) {}
bool Combatant::is_alive() const { return current_hp > 0; }
void Combatant::take_damage(int amount) {
    if (amount > 0) current_hp -= amount;
    if (current_hp < 0) current_hp = 0;
}
void Combatant::roll_initiative() { initiative = std::rand() % 20 + 1 + initiative_modifier; }
void Combatant::attack(Combatant& target) {
    int roll = std::rand() % 20 + 1;
    int total = roll + attack_bonus;
    std::cout << name << " attacks " << target.name << ": rolled " << roll << " + " << attack_bonus << " = " << total << " vs AC " << target.armor_class << ": ";
    if (total >= target.armor_class) {
        target.take_damage(damage);
        std::cout << "HIT for " << damage << " damage (" << target.name << " HP: " << target.current_hp << ")\n";
    } else std::cout << "MISS\n";
}
const std::string& Combatant::get_name() const { return name; }
const std::string& Combatant::get_side() const { return side; }
int Combatant::get_initiative() const { return initiative; }
int Combatant::get_current_hp() const { return current_hp; }
