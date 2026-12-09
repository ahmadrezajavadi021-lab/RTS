#include "Dungeon.hpp"
#include "../entity/Player_Wallet.hpp"
#include "../system/Entity_Factory.hpp"

void Dungeon :: ready ()
{
    if(auto wall = wallet.lock())
    {
        for (auto index : pattern)
        {
            if (!wall->spend_ok(summ.unit[index].resources))
                {break;;}
            if (summ.members.size() >= summ.maximum_members)
                {break;}
            summoning_add (index);
        }
    }
}

std::optional<float> Dungeon :: summoning_add (const size_t & index)
{
    if(auto wall = wallet.lock())
    {
        if(index >= summ.unit.size())
            {return std::nullopt;}
        if (summ.members.size() >= summ.maximum_members)
            {return std::nullopt;}
        if (!wall->spend_ok(summ.unit[index].resources))
            {return std::nullopt;}
        summ.members.push_back(index);
        wall->spend(summ.unit[index].resources);
        if(1 == summ.members.size())
            {return summoning_try_start_next();}
        return std::nullopt;
    }
    return std::nullopt;
}

bool Dungeon :: summoning_cancel()
{
    if(summ.members.empty())
        {return true;}
    if(auto wall = wallet.lock())
        {wall->add_ether(summ.unit[summ.members[0]].resources);}
    summ.members.erase(summ.members.begin());
    return false;
}

std::optional<float> Dungeon :: summoning_try_start_next()
{
    if(auto wall = wallet.lock())
    {
        if (summ.members.empty())
            {return std::nullopt;}
        if (summ.state != TRAINING_STATE::WAITING)
            {return std::nullopt;}
        if (!wall->add_supply_reserved_ok(summ.unit[summ.members.front()].supply_cost))
            {return std::nullopt;}
        wall->add_supply_reserved(summ.unit[summ.members.front()].supply_cost);
        summ.state = TRAINING_STATE::TRAINING;
        return summ.unit[summ.members.front()].time;
    }
    return std::nullopt;
}

void Dungeon :: summoning_on_training_complete()
{
    if (summ.members.empty())
        {return;}
    if (summ.state != TRAINING_STATE::TRAINING)
        {return;}
    summ.state = TRAINING_STATE::READY;
}

void Dungeon :: summoning_spawn_ready_unit()
{
    if(auto wall = wallet.lock())
    {
        if (summ.members.empty())
            {return;}
        if (summ.state != TRAINING_STATE::READY)
            {return;}
        if (auto mas = master.lock())
            {Entity::entity_unit(mas , wall , summ.unit[summ.members.front()].name , pos.place , spec.owner);}
        wall->consume_reserved_supply(summ.unit[summ.members.front()].supply_cost);
        summ.members.pop_front();
        summ.state = TRAINING_STATE::WAITING;
    }
}

bool Dungeon :: summoning_is_training() const
{   return summ.state == TRAINING_STATE::TRAINING;}

bool Dungeon :: summoning_is_ready() const
{   return summ.state == TRAINING_STATE::READY;}

GENUS Dungeon :: get_genus() const
{   return spec.name;}

DOMAIN Dungeon :: get_domain() const
{   return pos.domain;}

OWNER Dungeon :: get_owner () const
{   return spec.owner;}

const Building_Position & Dungeon :: get_Position () const
{   return pos;}

uint32_t Dungeon :: calculate_death_xp() const
{
    switch (spec.rank)
    {
        case (1) : return 10000;
        case (2) : return 50000;
        case (3) : return 100000;
        default  : return 0;
    }
}
