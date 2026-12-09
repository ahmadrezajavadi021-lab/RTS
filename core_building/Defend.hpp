#ifndef DEFEND_HPP
#define DEFEND_HPP

#include <array>
#include <cstdint>
#include <cstddef>
#include <optional>

#include "../core/Types.hpp"
#include "../core/Type_Definitions.hpp"

struct Defend
{
    public:
        std::optional<float> range_attack;

        uint16_t power;
        uint16_t power_magic;

        std::array<uint16_t, ELEMENTS> damage_element;
        std::array<uint16_t, ELEMENTS> mana_consumption;

        float block_attack;
        float attack_speed;
        bool type_attack = true;
        DAMAGE_TYPE element_type = DAMAGE_TYPE::NONE;
        ATTACK_DOMAIN Unit_type;
        AI_BEHAVIOR iq = AI_BEHAVIOR::INSTINCTIVE;

        Defend();
        Defend(std::optional<float> , uint16_t , uint16_t , std::array<uint16_t , ELEMENTS> ,
        std::array<uint16_t , ELEMENTS> , float , float , ATTACK_DOMAIN);
};

inline Defend::Defend(){}

inline Defend::Defend(std::optional<float> o , uint16_t a , uint16_t b , std::array<uint16_t , ELEMENTS> c , std::array<uint16_t , ELEMENTS> d , float e , float f , ATTACK_DOMAIN g):
range_attack (o) , power(a) , power_magic(b) , damage_element(c), mana_consumption(d) , block_attack(e), attack_speed(f) , Unit_type(g){}

#endif
