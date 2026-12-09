#ifndef UNIT_STATS_HPP
#define UNIT_STATS_HPP

#include <array>
#include <cstdint>
#include <variant>
#include <optional>

#include "Types.hpp"
#include "Type_Definitions.hpp"
#include "Stat_Growth.hpp"

inline std::array<uint32_t, 3> lvlexp(int rank_m)
{
    std::array<uint32_t, 3> arr_m{};
    switch (rank_m)
    {
        case 0: arr_m = {0, 0, 0};           break;
        case 1: arr_m = {10, 100, 10};       break;
        case 2: arr_m = {10, 250, 25};       break;
        case 3: arr_m = {20, 1500, 150};     break;
        case 4: arr_m = {20, 5000, 500};     break;
        case 5: arr_m = {25, 16000, 1600};   break;
        default: arr_m = {0, 0, 0};          break;
    }
    return arr_m;
}

struct Research_Effect
{
    int32_t        per_level;
    TYPE_RESEARCHS resear;
    EFFECT_MODE    mode;

    Research_Effect();
    Research_Effect(EFFECT_MODE, TYPE_RESEARCHS, int32_t);
};

inline Research_Effect::Research_Effect() {}

inline Research_Effect::Research_Effect(EFFECT_MODE a, TYPE_RESEARCHS b, int32_t c) :
    per_level(c), resear(b), mode(a) {}

struct Unit_Complete
{

    Stat_HPMP HP;
    Stat_HPMP MP;
    Stat_Growth defense;
    Stat_Growth physical_resistance;
    Stat_Growth magical_resistance;

    Stat_Growth power;
    Stat_Growth power_magic;
    Stat_Growth speed;
    Stat_float attack_range;
    Stat_float block_attack;
    Stat_float attack_speed;
    Stat_float block_light;

    std::optional<float> range_attack;

    std::array<int32_t,  ELEMENTS> protections;
    std::array<Research_Effect , static_cast<size_t>(RES_INDEX::COUNT)> res;

    uint32_t experience_maximum  = 0;
    uint32_t experience_current  = 0;
    uint32_t experience_early    = 0;
    uint32_t experience_increase = 0;

    std::array<uint16_t, ELEMENTS> elemental_hits;
    std::array<uint16_t, ELEMENTS> damage_element;
    std::array<uint16_t, ELEMENTS> mana_consumption;

    GENUS name;
    OWNER         owner;
    uint8_t       rank;
    uint8_t       Relevant_LVL  = 1;
    uint8_t       Required_LVL  = 0;
    uint8_t       supply_cost;
    bool          type_attack   = true;
    DAMAGE_TYPE   element_type  = DAMAGE_TYPE::NONE;
    ATTACK_DOMAIN Unit_type;
    AI_BEHAVIOR   IQ;
    bool ok = false;

    Unit_Complete();
};

inline Unit_Complete::Unit_Complete() {}

#endif
