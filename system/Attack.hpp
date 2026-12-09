#ifndef ATTACK_HPP
#define ATTACK_HPP

#include <variant>
#include <optional>

#include "../core/Types.hpp"
#include "../core/Type_Definitions.hpp"


class Unit;
class Building;
class Dungeon;
class Core;

struct Damage
{
    int16_t damage = 0;
    DAMAGE_TYPE type = DAMAGE_TYPE::COUNT;

};

class Attack
{
    private:
        Damage your_damage (std::reference_wrapper<Unit>);
        Damage your_damage (std::reference_wrapper<Building>);
    public:
        static void damage( ACTOR_ATTACKER , ACTOR );
};

#endif
