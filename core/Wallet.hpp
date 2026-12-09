#ifndef WALLET_HPP
#define WALLET_HPP

#include <optional>
#include <memory>
#include <array>
#include <vector>
#include <cstdint>

#include "Types.hpp"

class Unit;
class Commander;
class General;
class Hero;
class Building;
class Player_map;

struct Slot
{
    uint8_t level = 0;
    TRAINING_STATE state = TRAINING_STATE::WAITING;
};

struct Wallet
{
    public:
        std::optional<std::weak_ptr<Hero>>                    hero;
        std::array<std::optional<std::weak_ptr<General>> , 2> general;
        std::vector<std::weak_ptr<Commander>>                 commanders;
        std::vector<std::weak_ptr<Unit>>                      units;
        std::vector<std::weak_ptr<Building>>                  buildings;
        std::weak_ptr<Player_map>                             map;

        uint32_t number_Unit       = 0;
        uint32_t number_Building   = 0;
        uint32_t ether             = 0;
        uint32_t total_ether       = 0;
        uint32_t expenditure_ether = 0;
        uint32_t supply_cap        = 0;
        uint32_t supply_used       = 0;
        uint32_t supply_reserved   = 0;

        std::array<Slot , static_cast<size_t>(TYPE_RESEARCHS::COUNT)> research_states;
        std::optional<EFFECT_HERO> effect;
        std::optional<uint8_t> team;
        OWNER player;

        Wallet ();
};

inline Wallet :: Wallet () {}

#endif
