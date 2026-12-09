#include "Attack.hpp"

#include "../building/Building.hpp"
#include "../building/Core.hpp"
#include "../building/Dungeon.hpp"

#include "../unit/Commander.hpp"
#include "../unit/General.hpp"
#include "../unit/Hero.hpp"
#include "../unit/Unit.hpp"

#include <variant>

Damage Attack :: your_damage (std::reference_wrapper<Unit> nit)
{
    return Damage{};
}

Damage Attack :: your_damage (std::reference_wrapper<Building> ding)
{
    return Damage{};
}

void Attack :: damage( ACTOR_ATTACKER attacker , ACTOR enemy)
{
    std::visit([](auto & code)
    {
        if constexpr (std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Unit>>)
        {

        }
        if constexpr (std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Hero>>)
        {

        }
        if constexpr (std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<General>>)
        {

        }
        if constexpr (std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Commander>>)
        {

        }
        if constexpr (std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Building>>)
        {
            if(BUILDING::DEFEND != code.get().get_build())
                {return;}
        }
        if constexpr (std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Damage>>)
        {

        }
    } , attacker);

}
