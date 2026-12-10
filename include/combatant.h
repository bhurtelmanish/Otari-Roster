#pragma once
#include <string>
class Combatant {
protected:
    std::string name, side;
    int max_hp, current_hp, armor_class, attack_bonus, damage, initiative_modifier, initiative;
public:
    Combatant(const std::string& name, const std::string& side, int hp, int ac, int bonus, int damage, int perception);
    virtual ~Combatant() = default;
    virtual void take_turn(Combatant* roster[], int count) = 0;
    virtual void describe() const = 0;
    bool is_alive() const;
    void take_damage(int amount);
    void roll_initiative();
    void attack(Combatant& target);
    const std::string& get_name() const;
    const std::string& get_side() const;
    int get_initiative() const;
    int get_current_hp() const;
};
