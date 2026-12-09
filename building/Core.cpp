#include "Core.hpp"
#include "../entity/Player_Wallet.hpp"

#include <optional>

std::optional<float> Core :: research_start (const TYPE_RESEARCHS & id_m)
{
    if (rese.name.has_value())
        {return std::nullopt;}

    for (size_t i = 0 ; i < 9 ; i = i + 1)
    {
        if (rese.type[i].id_research == id_m)
        {
            if(auto wall = wallet.lock())
            {
                if (wall->is_research_active(id_m))
                    {return std::nullopt;}
                uint8_t num = wall->get_research_level(id_m);
                if ( num < rese.type[i].max_level_research && wall->spend_ok(rese.type[i].upgrade[num].ether))
                {
                    wall->spend(rese.type[i].upgrade[num].ether);
                    wall->start_research(id_m);
                    rese.name = id_m;
                    return rese.type[i].upgrade[num].time_research;
                }
            }

        }
    }
    return std::nullopt;
}

void Core :: research_upgrade()
{
    if (!rese.name.has_value())
        {return;}
    if(auto wall = wallet.lock())
    {
        TYPE_RESEARCHS type_m = rese.name.value();
        wall->complete_research(type_m);
        wall->advance_research(type_m);
        rese.name = std::nullopt;
    }
}

void Core :: research_cancel()
{
    if (!rese.name.has_value())
        {return;}
    if(auto wall = wallet.lock())
    {
        for(size_t i = 0 ; i < 9 ; i = i + 1)
        {
            if(rese.type[i].id_research == rese.name)
            {
                wall->add_ether(rese.type[i].upgrade[wall->get_research_level(rese.name.value())].ether);
                break;
            }
        }
        wall->cancel_research(rese.name.value());
        rese.name = std::nullopt;
    }
}

float Core :: resources_time() const
{
    if(auto wall = wallet.lock())
        {wall->add_ether(reso.ether);}
    return reso.time_resources;
}

void Core :: supply_add()
{
    if(supp.supply_applied == false)
    {
        if (auto wall = wallet.lock())
        {
            supp.supply_applied = true;
            wall->add_supply_cap(supp.supply);
        }
    }
}

DOMAIN Core :: get_domain() const
{   return pos.domain;}

GENUS Core :: get_genus() const
{   return spec.name;}

OWNER Core :: get_owner () const
{   return spec.owner;}



const Building_Position & Core :: get_Position () const
{   return pos;}
