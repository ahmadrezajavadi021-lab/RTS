#include "AI/AI_STUPID.hpp"

#include "bot/bot.hpp"

#include "building/Building.hpp"
#include "building/Core.hpp"
#include "building/Dungeon.hpp"

#include "core/Address.hpp"
#include "core/Effect.hpp"
#include "core/General_Stats.hpp"
#include "core/Position.hpp"
#include "core/Specifications.hpp"
#include "core/Stat_Growth.hpp"
#include "core/Time_Reservation.hpp"
#include "core/Type_Definitions.hpp"
#include "core/Types.hpp"
#include "core/Unit_Stats.hpp"
#include "core/Vector2.hpp"
#include "core/Wallet.hpp"

#include "core_building/Defend.hpp"
#include "core_building/Research.hpp"
#include "core_building/Resources.hpp"
#include "core_building/Summoning.hpp"
#include "core_building/Supply.hpp"

#include "entity/Game_master.hpp"
#include "entity/Player_Wallet.hpp"

#include "map/map_loader.hpp"
#include "map/Master_map.hpp"
#include "map/Player_map.hpp"

#include "system/Attack.hpp"
#include "system/Building_Creator.hpp"
#include "system/Building_Selection_Bridge.hpp"
#include "system/Dead_entity.hpp"
#include "system/Entity_Factory.hpp"
#include "system/Evolution.hpp"
#include "system/Graphic.hpp"
#include "system/move.hpp"
#include "system/Star.hpp"

#include "unit/Unit.hpp"
#include "unit/Commander.hpp"
#include "unit/General.hpp"
#include "unit/Hero.hpp"

#include <iostream>

int main()
{
    std::cout << "std::optional<float> = " << sizeof(std::optional<float>) <<  "\n Stat_float = " << sizeof(Stat_float) << std::endl;
    int a;
    std::cin >> a;
    return 0;
}
