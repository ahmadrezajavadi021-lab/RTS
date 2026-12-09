#include "Building.hpp"

#include "../map/Master_map.hpp"
#include "../entity/Game_master.hpp"
#include "../entity/Player_Wallet.hpp"
#include "../system/Dead_entity.hpp"
#include "../system/Entity_Factory.hpp"
#include "../map/Player_map.hpp"

#include <cstddef>

template <typename T>
void apply_regeneration(T& resource_m)
{
    if (resource_m.current < resource_m.maximum)
    {resource_m.current = std::min(resource_m.current + resource_m.restore.current, resource_m.maximum);}
}

void Building :: update_passive_HP ()
{   apply_regeneration(spec.HP);}

void Building :: update_passive_MP ()
{   apply_regeneration(spec.MP);}

std::optional<float> Building :: start_construction()
{
    if(auto wall = wallet.lock())
    {
        if (type == BUILDING_PHASE::PLANNING)
        {
            if(wall->spend_ok(resources))
            {
                if (auto player_map = wall->get_map().lock())
                {
                    if(auto map = master.lock()->get_master_map())
                    {
                        if (map->place_building(*this))
                        {
                            player_map->planning_build_release(*this);
                            wall->spend(resources);
                            type = BUILDING_PHASE::CONSTRUCTION;
                            return remaining_build_time;
                        }
                    }
                }

            }
        }
    }
    return std::nullopt;
}

std::optional<float> Building :: complete_construction()
{
    std::optional<float> time_m = std::nullopt;
    if (type == BUILDING_PHASE::CONSTRUCTION)
    {
        type = BUILDING_PHASE::OPERATIONAL;
        std::visit([&](auto && code)
        {
            if constexpr (std::is_same_v<std::decay_t<decltype(code)>, Supply>)
            {
                supply_add();
            }
            else if constexpr (std::is_same_v<std::decay_t<decltype(code)>, Resources>)
            {
                time_m = code.time_resources;
            }
        } , build);
    }
    return time_m;
}

std::optional<float> Building :: initiate_deconstruction()
{
    if(auto wall = wallet.lock())
    {
        if (type == BUILDING_PHASE::PLANNING)
        {
            Dead::dead_building(*this);
        }
        else if (type == BUILDING_PHASE::CONSTRUCTION)
        {
            wall->add_ether(resources / 4);
            Dead::dead_building(*this);
        }
        else if (type == BUILDING_PHASE::OPERATIONAL)
        {
            type = BUILDING_PHASE::DECONSTRUCTING;
            return remaining_build_time;
        }
        else if (type == BUILDING_PHASE::DECONSTRUCTING)
            {return std::nullopt;}
    }
    return std::nullopt;
}

void Building :: apply_mid_deconstruction_refund()
{
    if(auto wall = wallet.lock())
    {
        if(type != BUILDING_PHASE::DECONSTRUCTING)
        {return;}
        wall->add_ether(resources / 2);
        Dead::dead_building(*this);
    }
}

void Building :: supply_add ()
{
    if(type != BUILDING_PHASE::OPERATIONAL)
        {return;}
    if(auto wall = wallet.lock())
    {

        std::visit([&] (auto && code)
        {
            if constexpr (std::is_same_v<std::decay_t<decltype(code)>, Supply>)
                {
                    if(code.supply_applied == false)
                    {
                        code.supply_applied = true;
                        wall->add_supply_cap(code.supply);
                    }
                }
            else
                {return;}
        } , build);
    }
    return;
}

std::optional<float> Building :: summoning_add(const size_t & index)
{
    if(type != BUILDING_PHASE::OPERATIONAL)
        {return std::nullopt;}
    if(auto wall = wallet.lock())
    {
        return std::visit( [&](auto& code) -> std::optional<float>
        {
            if constexpr (std::is_same_v<std::decay_t<decltype(code)>, Summoning>)
            {
                if(index >= code.unit.size())
                    {return std::nullopt;}
                if (code.members.size() >= static_cast<size_t>(code.maximum_members))
                    {return std::nullopt;}
                if (!wall->spend_ok(code.unit[index].resources))
                    {return std::nullopt;}
                code.members.push_back(index);
                wall->spend(code.unit[index].resources);
                if(1 == code.members.size())
                {return summoning_try_start_next();}
                return std::nullopt;
            }
            else
                {return std::nullopt;}
        } , build );
    }
    return std::nullopt;
}

std::optional<float> Building :: summoning_cancel(const size_t & index)
{
    if(type != BUILDING_PHASE::OPERATIONAL)
        {return std::nullopt;}
    if(auto wall = wallet.lock())
    {
        return std::visit( [&](auto& code) -> std::optional<float>
        {
            if constexpr (std::is_same_v<std::decay_t<decltype(code)>, Summoning>)
            {
                if (index >= code.members.size())
                    {return std::nullopt;}
                if (index == 0)
                {
                    if (code.state != TRAINING_STATE::WAITING)
                    {
                        if (code.state == TRAINING_STATE::READY)
                        {
                            summoning_spawn_ready_unit();
                            return summoning_try_start_next();
                        }
                        wall->release_supply_reserved(code.unit[code.members[index]].supply_cost);
                    }
                    code.state = TRAINING_STATE::WAITING;
                }
                wall->add_ether(code.unit[code.members[index]].resources);
                code.members.erase(code.members.begin() + index);
                if (index == 0)
                    {return summoning_try_start_next();}
                return std::nullopt;
            }
            else
                {return std::nullopt;}
        } , build);
    }
    return std::nullopt;
}

std::optional<float> Building :: summoning_try_start_next()
{
    if(type != BUILDING_PHASE::OPERATIONAL)
        {return std::nullopt;}

    if(auto wall = wallet.lock())
    {
        return std::visit([&](auto& code) -> std::optional<float>
        {
            if constexpr (std::is_same_v<std::decay_t<decltype(code)>, Summoning>)
            {
                if (code.members.empty())
                    {return std::nullopt;}
                if (code.state != TRAINING_STATE::WAITING)
                    {return std::nullopt;}
                if (!wall->add_supply_reserved_ok(code.unit[code.members.front()].supply_cost))
                    {return std::nullopt;}
                wall->add_supply_reserved(code.unit[code.members.front()].supply_cost);
                code.state = TRAINING_STATE::TRAINING;
                return code.unit[code.members.front()].time;
            }
            else
                {return std::nullopt;}
        }, build);
    }
    return std::nullopt;
}

void Building :: summoning_on_training_complete()
{
    if(type != BUILDING_PHASE::OPERATIONAL)
        {return;}
    std::visit([&](auto& code)
    {
        if constexpr (std::is_same_v<std::decay_t<decltype(code)>, Summoning>)
        {
            if (code.members.empty())
                {return;}
            if (code.state != TRAINING_STATE::TRAINING)
                {return;}
            code.state = TRAINING_STATE::READY;
        }
    }, build);
}

void Building :: summoning_spawn_ready_unit()
{
    if(type != BUILDING_PHASE::OPERATIONAL)
        {return;}
    if(auto wall = wallet.lock())
    {
        std::visit([&](auto& code)
        {
            if constexpr (std::is_same_v<std::decay_t<decltype(code)>, Summoning>)
            {
                if (code.members.empty())
                    {return;}
                if (code.state != TRAINING_STATE::READY)
                    {return;}
                if(auto mas = master.lock())
                    {Entity::entity_unit(mas , wall , code.unit[code.members.front()].name , pos.place , spec.owner);}
                wall->consume_reserved_supply(code.unit[code.members.front()].supply_cost);
                code.members.pop_front();
                code.state = TRAINING_STATE::WAITING;
            }
        }, build);
    }
}

bool Building :: summoning_is_training() const
{
    if(type != BUILDING_PHASE::OPERATIONAL)
        {return false;}
    return std::visit([&](auto& code) -> bool
    {
        if constexpr (std::is_same_v<std::decay_t<decltype(code)>, Summoning>)
            {return code.state == TRAINING_STATE::TRAINING;}
        else
            {return false;}
    }, build);
}

bool Building :: summoning_is_ready() const
{
    if(type != BUILDING_PHASE::OPERATIONAL)
        {return false;}
    return std::visit([&](auto& code) -> bool
    {
        if constexpr (std::is_same_v<std::decay_t<decltype(code)>, Summoning>)
            {return code.state == TRAINING_STATE::READY;}
        else
            {return false;}
    }, build);
}

std::optional<float> Building :: resources_time() const
{
    if(type != BUILDING_PHASE::OPERATIONAL)
        {return std::nullopt;}
    return std::visit( [&](auto& code) -> std::optional<float>
    {
        if constexpr (std::is_same_v<std::decay_t<decltype(code)>, Resources>)
        {
            if (auto wall = wallet.lock())
            {
                    wall->add_ether(code.ether);
                    return code.time_resources;
            }
            return std::nullopt;
        }
        else
            {return std::nullopt;}
    } , build);
}

std::optional<float> Building :: research_start (const TYPE_RESEARCHS & id_m)
{
    if(type != BUILDING_PHASE::OPERATIONAL)
        {return std::nullopt;}
    if(auto wall = wallet.lock())
    {
        if (wall->is_research_active(id_m))
            {return std::nullopt;}
        return std::visit( [&](auto& code) -> std::optional<float>
        {
            if constexpr (std::is_same_v<std::decay_t<decltype(code)>, Research>)
            {
                if (code.name.has_value())
                    {return std::nullopt;}
                for (size_t i = 0 ; i < 9 ; i = i + 1)
                {
                    if (code.type[i].id_research == id_m)
                    {
                        uint8_t num = wall->get_research_level(id_m);
                        if (num < code.type[i].max_level_research && wall->spend_ok(code.type[i].upgrade[num].ether))
                        {
                            wall->spend(code.type[i].upgrade[num].ether);
                            wall->start_research(id_m);
                            code.name = id_m;
                            return code.type[i].upgrade[num].time_research;
                        }
                    }
                }
                return std::nullopt;
            }
            else
                {return std::nullopt;}
        } , build);
    }
    return std::nullopt;
}

void Building :: research_upgrade()
{
    if(type != BUILDING_PHASE::OPERATIONAL)
        {return;}
    if(auto wall = wallet.lock())
    {
        std::visit([&](auto& code)
        {
            if constexpr (std::is_same_v<std::decay_t<decltype(code)>, Research>)
            {
                if (code.name.has_value())
                {
                    TYPE_RESEARCHS type_m = code.name.value();
                    wall->complete_research(type_m);
                    wall->advance_research(type_m);
                    code.name = std::nullopt;
                }
            }
        }, build);
    }
}

void Building :: research_cancel()
{
    if(type != BUILDING_PHASE::OPERATIONAL)
        {return;}
    if(auto wall = wallet.lock())
    {
        std::visit([&](auto& code)
        {
            if constexpr (std::is_same_v<std::decay_t<decltype(code)>, Research>)
            {
                if (!code.name.has_value())
                    {return;}
                for(size_t i = 0 ; i < 9 ; i = i + 1)
                {
                    if(code.type[i].id_research == code.name)
                    {
                        wall->add_ether(code.type[i].upgrade[wall->get_research_level(code.name.value())].ether);
                        break;
                    }
                }
                wall->cancel_research(code.name.value());
                code.name = std::nullopt;
            }
        }, build);
    }
}

void Building :: defend_type()
{
    if(type != BUILDING_PHASE::OPERATIONAL)
        {return;}
    std::visit([&](auto& code)
    {
        if constexpr (std::is_same_v<std::decay_t<decltype(code)>, Defend>)
            {code.type_attack = !code.type_attack;}
    }, build);
}

void Building :: defend_element(DAMAGE_TYPE element)
{
    if(type != BUILDING_PHASE::OPERATIONAL)
        {return;}
    std::visit([&](auto& code)
    {
        if constexpr (std::is_same_v<std::decay_t<decltype(code)>, Defend>)
        {
            if (element != DAMAGE_TYPE::COUNT)
                {code.element_type = element;}
        }
    }, build);
}

BUILDING_PHASE Building :: get () const
{   return type;}

BUILDING Building :: get_build () const
{   return code;}

DOMAIN Building :: get_domain () const
{   return pos.domain;}

GENUS Building :: get_genus () const
{   return spec.name;}

OWNER Building :: get_owner() const
{   return spec.owner;}

const Building_Position & Building::get_Position() const
{   return pos;}

uint32_t Building :: calculate_death_xp () const
{
    switch(spec.rank)
    {
        case (1) : return 1000u;
        case (2) : return 2500u;
        case (3) : return 5000u;
        case (4) : return 12500u;
        case (5) : return 25000u;
        default  : return 0u;
    }
}
