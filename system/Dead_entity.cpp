#include "Dead_entity.hpp"

#include "../unit/Commander.hpp"
#include "../unit/General.hpp"
#include "../unit/Hero.hpp"
#include "../unit/Unit.hpp"

#include "../building/Building.hpp"
#include "../building/Core.hpp"
#include "../building/Dungeon.hpp"

#include "../entity/Game_master.hpp"
#include "../entity/Player_Wallet.hpp"
#include "../map/Master_map.hpp"
#include "../map/Player_map.hpp"

#include <memory>

void Dead :: dead_commander (Commander& code)
{
    if(auto wallet = code.wallet.lock())
        {wallet->release_supply_used(code.common.supply_cost);}
    unit_ref ref = std::ref<Commander>(code);
    code.master.lock()->Commander_delete(code);
    code.master.lock()->map_->remove_unit(ref);
}

void Dead :: dead_general (General& code)
{
    if(auto wallet = code.wallet.lock())
    {
        unit_ref ref = std::ref<General>(code);
        code.master.lock()->General_delete(code);
        code.master.lock()->map_->remove_unit(ref);
        wallet->upgrade_dead();
    }

}

void Dead :: dead_hero (Hero& code)
{
    if(auto wallet = code.wallet.lock())
    {
        unit_ref ref = std::ref<Hero>(code);
        code.master.lock()->General_delete(code);
        code.master.lock()->map_->remove_unit(ref);
        wallet->upgrade_dead();
    }
}

void Dead :: dead_unit (Unit & code)
{
    if(auto wallet = code.wallet.lock())
        {wallet->release_supply_used(code.common.supply_cost);}
    unit_ref ref = std::ref<Unit>(code);
    code.master.lock()->Unit_delete(code);
    code.master.lock()->map_->remove_unit(ref);
}

void Dead :: dead_building (Building & code)
{
    switch (code.get())
    {
        case BUILDING_PHASE::PLANNING :
        {
            code.master.lock()->Building_delete(code);
            code.wallet.lock()->wallet.map.lock()->planning_build_release(code);
        }
        case BUILDING_PHASE::CONSTRUCTION :
        {
            build_ref ref = std::ref<Building>(code);
            code.master.lock()->Building_delete(code);
            code.master.lock()->map_->remove_building(ref);
        }
        case BUILDING_PHASE::OPERATIONAL :
        case BUILDING_PHASE::DECONSTRUCTING :
        {
            std::visit([&](auto & cd)
            {
                if constexpr (std::is_same_v<std::decay_t<decltype(code)>, Supply>)
                {
                    code.wallet.lock()->release_supply_used(cd.supply);

                }
                if constexpr (std::is_same_v<std::decay_t<decltype(code)>, Summoning>)
                {
                    if(!cd.members.empty())
                        {code.summoning_cancel(cd.members[0]);}
                }
                if constexpr (std::is_same_v<std::decay_t<decltype(code)>, Resources>)
                {

                }
                if constexpr (std::is_same_v<std::decay_t<decltype(code)>, Research>)
                {
                    if(cd.name != std::nullopt)
                        {code.research_cancel();}
                }
                if constexpr (std::is_same_v<std::decay_t<decltype(code)>, Defend>)
                {

                }

            } , code.build);
            build_ref ref = std::ref<Building>(code);
            code.master.lock()->Building_delete(code);
            code.master.lock()->map_->remove_building(ref);
        }
    }
}

void Dead :: dead_core (Core & code)
{
    if(auto wall = code.wallet.lock())
    {
        wall->upgrade_dead();
        if(wall->wallet.hero.has_value())
        {
            if(auto hero = wall->wallet.hero.value().lock())
                {dead_hero(*hero);}
        }
        if (wall->wallet.general[0].has_value())
        {
            if(auto general =wall->wallet.general[0].value().lock())
            {dead_general(*general);}
        }
        if (wall->wallet.general[1].has_value())
        {
            if(auto general =wall->wallet.general[1].value().lock())
            {dead_general(*general);}
        }
        for (auto commander : wall->wallet.commanders)
            {dead_commander(*commander.lock());}
        for (auto unit : wall->wallet.units)
            {dead_unit(*unit.lock());}
    }
    build_ref ref = std::ref<Core>(code);
    code.master.lock()->Core_delete(code);
    code.master.lock()->map_->remove_building(ref);
}

uint32_t Dead :: dead_dungeon (Dungeon & code)
{
    while(code.summ.members.empty())
        {code.summoning_cancel();}
    build_ref ref = std::ref<Dungeon>(code);
    code.master.lock()->Dungeon_delete(code);
    code.master.lock()->map_->remove_building(ref);
    return code.wallet.lock()->wallet.ether;
}


