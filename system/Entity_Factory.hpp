#ifndef ENTITY_FACTORY_HPP
#define ENTITY_FACTORY_HPP

#include <variant>
#include <memory>

#include "../core/Types.hpp"
#include "../core/Type_Definitions.hpp"
#include "../core/Vector2.hpp"

class Unit;
class Game_master;
class Player_Wallet;
class Player_map;

struct Entity
{
    public:
        static bool entity_unit(std::shared_ptr<Game_master> , std::shared_ptr<Player_Wallet> , GENUS , Vector2& , OWNER);
        static bool entity_building(std::shared_ptr<Game_master> , std::shared_ptr<Player_Wallet> , GENUS , Vector2& , OWNER);
        static bool entity_evolution(std::shared_ptr<Game_master> , Unit&);
};

#endif
