#ifndef TYPE_DEFINITIONS_HPP
#define TYPE_DEFINITIONS_HPP

#include <variant>
#include <vector>
#include "types.hpp"

class Building;
class Core;
class Dungeon;

class Commander;
class General;
class Hero;
class Unit;

struct Damage;

inline constexpr std::size_t ELEMENTS = static_cast<std::size_t>(DAMAGE_TYPE::COUNT);
using GENUS = std::variant <GENUS_DEMON , GENUS_DWARF , GENUS_ELF , GENUS_GOBLIN , GENUS_HUMAN , GENUS_ORC>;
inline constexpr float CMP_EPSILON = 0.00001f;

using unit_ref = std::variant<
    std::reference_wrapper<Commander> ,
    std::reference_wrapper<General> ,
    std::reference_wrapper<Hero> ,
    std::reference_wrapper<Unit>>;

using build_ref = std::variant<
    std::reference_wrapper<Building>,
    std::reference_wrapper<Core>,
    std::reference_wrapper<Dungeon>>;

using ACTOR = std::variant< std::monostate ,
    std::reference_wrapper<Building> ,
    std::reference_wrapper<Core> ,
    std::reference_wrapper<Dungeon> ,
    std::reference_wrapper<Commander> ,
    std::reference_wrapper<General> ,
    std::reference_wrapper<Hero> ,
    std::reference_wrapper<Unit>>;

using ACTOR_UNIT = std::vector< std::variant <
    std::reference_wrapper<Commander> ,
    std::reference_wrapper<General> ,
    std::reference_wrapper<Hero> ,
    std::reference_wrapper<Unit>>>;

using ACTOR_ATTACKER = std::variant<
    std::reference_wrapper<Damage> ,
    std::reference_wrapper<Commander> ,
    std::reference_wrapper<General> ,
    std::reference_wrapper<Hero> ,
    std::reference_wrapper<Unit> ,
    std::reference_wrapper<Building>>;

using SOLDIER = std::vector<std::variant<std::reference_wrapper<Commander> , std::reference_wrapper<Unit>>>;

#endif
