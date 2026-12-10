#pragma once
#include "combatant.h"
class Monster : public Combatant {
public:
    Monster(const std::string& name, int hp, int ac, int bonus, int damage, int perception);
    void take_turn(Combatant* roster[], int count) override;
    void describe() const override;
};
