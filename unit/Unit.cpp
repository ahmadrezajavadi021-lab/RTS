#include "Unit.hpp"
#include "../entity/Player_Wallet.hpp"
#include "../map/Master_map.hpp"
#include "../entity/Game_master.hpp"

#include <unordered_set>
#include <algorithm>
#include <limits>
#include <cmath>

template <typename T>
void apply_regeneration(T& r)
{
    if (r.current >= r.maximum) return;
    auto space = r.maximum - r.current;
    r.current = r.current + std::min<decltype(space)>(r.restore.current , space);
}

void Unit :: update_x_positive ()
{
    position.place.x = position.place.x + 0.1f;
    size_t index_m = static_cast<size_t>((position.place.x * 2) + (position.width * position.place.y * 2));
    if(position.index != index_m)
    {
        if(auto map = master.lock()->get_master_map())
        {
            if(!map->move_unit(*this))
                {position.place.x = position.place.x - 0.1f;}
        }
    }
}

void Unit :: update_x_negative ()
{
    position.place.x = position.place.x - 0.1f;
    size_t index_m = static_cast<size_t>((position.place.x * 2) + (position.width * position.place.y * 2));
    if(position.index != index_m)
    {
        if(auto map = master.lock()->get_master_map())
        {
            if(!map->move_unit(*this))
                {position.place.x = position.place.x + 0.1f;}
        }
    }
}

void Unit :: update_y_positive ()
{
    position.place.y = position.place.y + 0.1f;
    size_t index_m = static_cast<size_t>((position.place.x * 2) + (position.width * position.place.y * 2));
    if(position.index != index_m)
    {
        if(auto map = master.lock()->get_master_map())
        {
            if(!map->move_unit(*this))
                {position.place.y = position.place.y - 0.1f;}
        }
    }
}

void Unit :: update_y_negative ()
{
    position.place.y = position.place.y - 0.1f;
    size_t index_m = static_cast<size_t>((position.place.x * 2) + (position.width * position.place.y * 2));
    if(position.index != index_m)
    {
        if(auto map = master.lock()->get_master_map())
        {
            if(!map->move_unit(*this))
                {position.place.y = position.place.y + 0.1f;}
        }
    }

}

void Unit :: update_passive_HP()
{   apply_regeneration(common.HP);}

void Unit :: update_passive_MP()
{   apply_regeneration(common.MP);}

bool Unit :: apply_effect(Effect & m)
{
    for (const Effect & code : active_effects)
    {
        if (m.id == code.id)
            {return false;}
    }
    active_effects.push_back(m);
    recompute_stats();
    return m.time != std::numeric_limits<float>::infinity();
}

void Unit :: clear_effect (const uint32_t & id_m)
{
    auto it = std::remove_if(active_effects.begin(), active_effects.end(),
        [&id_m](const Effect& f) {
            return f.id == id_m;
        });
    if (it != active_effects.end())
    {
        active_effects.erase(it , active_effects.end());
        recompute_stats();
    }
}

int32_t Unit :: get_buff_debuff_delta (const EFFECT & effect_m)
{
    float number_m = 0;
    for(const Effect& code : active_effects)
    {
        for(const Modifier& cd : code.fect)
        {
            if(effect_m != cd.effect)
                {continue;}
            float num_m = 0;
            if(cd.mode == EFFECT_MODE::SUM)
                {num_m = num_m + cd.number;}
            else if ( cd.mode == EFFECT_MODE::PERCENTAGE)
            {
                switch(effect_m)
                {
                    case EFFECT::ATTACK_SPEED :
                        num_m = cd.number * common.attack_speed.early / 100;
                        break;
                    case EFFECT::BLOCK_LIGHT :
                        num_m = cd.number * common.block_light.early / 100;
                        break;
                    case EFFECT::DEFENSE :
                        num_m = ( cd.number * ( common.defense.early + (( common.Relevant_LVL - 1) * common.defense.increase))) / 100;
                        break;
                    case EFFECT::HEALTH :
                        num_m = ( cd.number * ( common.HP.early + (( common.Relevant_LVL - 1) * common.HP.increase ))) / 100;
                        break;
                    case EFFECT::MAGICAL_RESISTANCE :
                        num_m = ( cd.number * ( common.magical_resistance.early + (( common.Relevant_LVL - 1) * common.magical_resistance.increase ))) / 100;
                        break;
                    case EFFECT::MANA :
                        num_m = ( cd.number * ( common.MP.early + (( common.Relevant_LVL - 1) * common.MP.increase ))) / 100;
                        break;
                    case EFFECT::PHYSICAL_RESISTANCE :
                        num_m = ( cd.number * ( common.physical_resistance.early + (( common.Relevant_LVL - 1) * common.physical_resistance.increase ))) / 100;
                        break;
                    case EFFECT::POWER :
                        num_m = ( cd.number * ( common.power.early + (( common.Relevant_LVL - 1) * common.power.increase))) / 100;
                        break;
                    case EFFECT::POWER_MAGIC :
                        num_m = ( cd.number * ( common.power_magic.early + (( common.Relevant_LVL - 1) * common.power_magic.increase))) / 100;
                        break;
                    case EFFECT::SPEED :
                        num_m = ( cd.number * ( common.speed.early + (( common.Relevant_LVL - 1) * common.speed.increase ))) / 100;
                        break;
                    default:
                        break;
                }
            }
            if(cd.type == EFFECT_TYPE::BUFF)
                {number_m = number_m + num_m;}
            if(cd.type == EFFECT_TYPE::DEBUFF)
                {number_m = number_m - num_m;}
        }
    }
    return static_cast<int32_t>(std::round(number_m));
}

uint32_t Unit :: calculate_death_xp() const
{
    switch(common.rank)
    {
        case (1) : return ( 100   + ( 10   * common.Relevant_LVL ) );
        case (2) : return ( 500   + ( 25   * common.Relevant_LVL ) );
        case (3) : return ( 2500  + ( 100  * common.Relevant_LVL ) );
        case (4) : return ( 10000 + ( 500  * common.Relevant_LVL ) );
        case (5) : return ( 30000 + ( 1250 * common.Relevant_LVL ) );
        default  : return 0u;
    }
    return 0u;
}

void Unit :: gain_exp(const uint32_t & exp_m)
{
    int old_lvl_m = common.Relevant_LVL;
    common.experience_current = common.experience_current + exp_m;
    while(common.experience_current >= common.experience_maximum)
    {
        if(common.Relevant_LVL >= common.Required_LVL)
        {
            common.experience_current = common.experience_maximum;
            break;
        }
        else
        {
            common.Relevant_LVL = common.Relevant_LVL + 1;
            common.experience_current = common.experience_current - common.experience_maximum;
        }
        common.experience_maximum = common.experience_early + ((common.Relevant_LVL -1 ) * common.experience_increase);
    }
    if(old_lvl_m != common.Relevant_LVL)
        {recompute_stats();}
}

void Unit :: increase_protection (const DAMAGE_TYPE & type_m , const uint8_t & effect_m)
{
    if( type_m == DAMAGE_TYPE::NONE || type_m == DAMAGE_TYPE::COUNT)
        {return;}
    size_t index = static_cast<size_t>(type_m);
    if(effect_m > 50 && effect_m <= 100)
        {common.elemental_hits[index] = common.elemental_hits[index] + 1;}
    if (common.elemental_hits[index] >= common.protections[index]  + 10 && common.protections[index] >= 0)
    {
        common.elemental_hits[index] = 0;
        common.protections[index] = common.protections[index] + 1;
    }

}

void Unit :: recompute_stats()
{
    if(auto wall = wallet.lock())
    {
        {
            size_t index = static_cast<size_t>(RES_INDEX::ATTACK_RANGE);
            float imp = 0.0f;
            if ( common.res[index].mode == EFFECT_MODE::SUM )
                {imp = ( wall->get_research_level(common.res[index].resear) * common.res[index].per_level / 100 );}
            if ( common.res[index].mode == EFFECT_MODE::PERCENTAGE )
                {imp = ( common.attack_range.early * wall->get_research_level(common.res[index].resear) * common.res[index].per_level / 100 );}
            common.attack_range.current = common.attack_range.early + imp;
        }
        {
            size_t index = static_cast<size_t>(RES_INDEX::ATTACK_SPEED);
            float imp = 0.0f;
            if ( common.res[index].mode == EFFECT_MODE::SUM )
                {imp = ( wall->get_research_level(common.res[index].resear) * common.res[index].per_level / 100 );}
            if ( common.res[index].mode == EFFECT_MODE::PERCENTAGE )
                {imp = ( common.attack_speed.early * wall->get_research_level(common.res[index].resear) * common.res[index].per_level / 100 );}
            common.attack_speed.current = common.attack_speed.early + imp + get_buff_debuff_delta(EFFECT::ATTACK_SPEED);
        }
        {
            size_t index = static_cast<size_t>(RES_INDEX::BLOCK_ATTACK);
            float imp = 0.0f;
            if ( common.res[index].mode == EFFECT_MODE::SUM )
                {imp = ( wall->get_research_level(common.res[index].resear) * common.res[index].per_level / 100 );}
            if ( common.res[index].mode == EFFECT_MODE::PERCENTAGE )
                {imp = ( common.block_attack.early * wall->get_research_level(common.res[index].resear) * common.res[index].per_level / 100 );}
            common.block_attack.current = common.block_attack.early + imp;
        }
        {
            size_t index = static_cast<size_t>(RES_INDEX::BLOCK_LIGHT);
            float imp = 0.0f;
            if ( common.res[index].mode == EFFECT_MODE::SUM )
                {imp = ( wall->get_research_level(common.res[index].resear) * common.res[index].per_level / 100 );}
            if ( common.res[index].mode == EFFECT_MODE::PERCENTAGE )
                {imp = ( common.block_light.early* wall->get_research_level(common.res[index].resear) * common.res[index].per_level / 100 );}
            common.block_light.current = common.block_light.early + imp + get_buff_debuff_delta(EFFECT::BLOCK_LIGHT);

        }
        {
            size_t index = static_cast<size_t>(RES_INDEX::DEFENSE);
            uint32_t imp = 0;
            if ( common.res[index].mode == EFFECT_MODE::SUM )
                {imp = ( wall->get_research_level(common.res[index].resear) * common.res[index].per_level );}
            if ( common.res[index].mode == EFFECT_MODE::PERCENTAGE )
                {imp = ( common.defense.early* wall->get_research_level(common.res[index].resear) * common.res[index].per_level / 100 );}
            common.defense.current = common.defense.early + ( common.Relevant_LVL - 1 ) * common.defense.increase + imp + get_buff_debuff_delta(EFFECT::DEFENSE);
        }
        {
            size_t index = static_cast<size_t>(RES_INDEX::HEALTH);
            uint32_t imp = 0;
            if ( common.res[index].mode == EFFECT_MODE::SUM )
                {imp = ( wall->get_research_level(common.res[index].resear) * common.res[index].per_level );}
            if ( common.res[index].mode == EFFECT_MODE::PERCENTAGE )
                {imp = ( common.HP.early * wall->get_research_level(common.res[index].resear) * common.res[index].per_level / 100 );}
            common.HP.maximum = common.HP.early + ( common.Relevant_LVL - 1 ) * common.HP.increase + imp + get_buff_debuff_delta(EFFECT::HEALTH);
        }
        {
            size_t index = static_cast<size_t>(RES_INDEX::HP_RESTORE);
            uint32_t imp = 0;
            if ( common.res[index].mode == EFFECT_MODE::SUM )
                {imp = ( wall->get_research_level(common.res[index].resear) * common.res[index].per_level );}
            if ( common.res[index].mode == EFFECT_MODE::PERCENTAGE )
                {imp = common.HP.restore.early * wall->get_research_level(common.res[index].resear) * common.res[index].per_level / 100 ;}
            common.HP.restore.current = common.HP.restore.early + imp;
        }
        {
            size_t index = static_cast<size_t>(RES_INDEX::MAGICAL_RESISTANCE);
            uint32_t imp = 0;
            if ( common.res[index].mode == EFFECT_MODE::SUM )
                {imp = ( wall->get_research_level(common.res[index].resear) * common.res[index].per_level );}
            if ( common.res[index].mode == EFFECT_MODE::PERCENTAGE )
                {imp = ( common.magical_resistance.early* wall->get_research_level(common.res[index].resear) * common.res[index].per_level / 100 );}
            common.magical_resistance.current = common.magical_resistance.early + ( common.Relevant_LVL - 1 ) * common.magical_resistance.increase + imp + get_buff_debuff_delta(EFFECT::MAGICAL_RESISTANCE);
        }
        {
            size_t index = static_cast<size_t>(RES_INDEX::MANA);
            uint32_t imp = 0;
            if ( common.res[index].mode == EFFECT_MODE::SUM )
                {imp = ( wall->get_research_level(common.res[index].resear) * common.res[index].per_level );}
            if ( common.res[index].mode == EFFECT_MODE::PERCENTAGE )
                {imp = ( common.MP.early * wall->get_research_level(common.res[index].resear) * common.res[index].per_level / 100 );}
            common.MP.maximum = common.MP.early + ( common.Relevant_LVL - 1 ) * common.MP.increase + imp + get_buff_debuff_delta(EFFECT::MANA);
        }
        {
            size_t index = static_cast<size_t>(RES_INDEX::MP_RESTORE);
            uint32_t imp = 0;
            if ( common.res[index].mode == EFFECT_MODE::SUM )
                {imp = ( wall->get_research_level(common.res[3].resear) * common.res[index].per_level );}
            if ( common.res[index].mode == EFFECT_MODE::PERCENTAGE )
                {imp = ( common.MP.restore.early * wall->get_research_level(common.res[index].resear) * common.res[index].per_level / 100 );}
            common.MP.restore.current = common.MP.restore.early + imp;
        }
        {
            size_t index = static_cast<size_t>(RES_INDEX::PHYSICAL_RESISTANCE);
            uint32_t imp = 0;
            if ( common.res[index].mode == EFFECT_MODE::SUM )
                {imp = ( wall->get_research_level(common.res[index].resear) * common.res[index].per_level );}
            if ( common.res[index].mode == EFFECT_MODE::PERCENTAGE )
                {imp = ( common.physical_resistance.early* wall->get_research_level(common.res[index].resear) * common.res[index].per_level / 100 );}
            common.physical_resistance.current = common.physical_resistance.early + ( common.Relevant_LVL - 1 ) * common.physical_resistance.increase + imp + get_buff_debuff_delta(EFFECT::PHYSICAL_RESISTANCE);
        }
        {
            size_t index = static_cast<size_t>(RES_INDEX::POWER);
            uint32_t imp = 0;
            if ( common.res[index].mode == EFFECT_MODE::SUM )
                {imp = ( wall->get_research_level(common.res[index].resear) * common.res[index].per_level );}
            if ( common.res[index].mode == EFFECT_MODE::PERCENTAGE )
                {imp = ( common.power.early* wall->get_research_level(common.res[index].resear) * common.res[index].per_level / 100 );}
            common.power.current = common.power.early + ( common.Relevant_LVL - 1 ) * common.power.increase + imp + get_buff_debuff_delta(EFFECT::POWER);
        }
        {
            size_t index = static_cast<size_t>(RES_INDEX::POWER_MAGIC);
            uint32_t imp = 0;
            if ( common.res[index].mode == EFFECT_MODE::SUM )
                {imp = ( wall->get_research_level(common.res[index].resear) * common.res[index].per_level );}
            if ( common.res[index].mode == EFFECT_MODE::PERCENTAGE )
                {imp = ( common.power_magic.early* wall->get_research_level(common.res[index].resear) * common.res[index].per_level / 100 );}
            common.power_magic.current = common.power_magic.early + ( common.Relevant_LVL - 1 ) * common.power_magic.increase + imp + get_buff_debuff_delta(EFFECT::POWER_MAGIC);
        }
        {
            size_t index = static_cast<size_t>(RES_INDEX::SPEED);
            uint32_t imp = 0;
            if ( common.res[index].mode == EFFECT_MODE::SUM )
                {imp = ( wall->get_research_level(common.res[index].resear) * common.res[index].per_level );}
            if ( common.res[index].mode == EFFECT_MODE::PERCENTAGE )
                {imp = ( common.speed.early* wall->get_research_level(common.res[index].resear) * common.res[index].per_level / 100 );}
            common.speed.current = common.speed.early + ( common.Relevant_LVL - 1 ) * common.speed.increase + imp + get_buff_debuff_delta(EFFECT::SPEED);
        }
        if ( common.ok == false && wall->hero_effect() != std::nullopt)
        {
            switch(*wall->hero_effect())
            {
                case (EFFECT_HERO::IQ) :
                {
                    common.Required_LVL = lvlexp(common.rank)[0] * 2;
                    break;
                }

                case (EFFECT_HERO::LEVEL) :
                {
                    if (static_cast<uint8_t>(common.IQ) + 1 > static_cast<uint8_t>(AI_BEHAVIOR::ADAPTIVE))
                        {common.IQ = AI_BEHAVIOR::ADAPTIVE;}
                    else
                        {common.IQ = static_cast<AI_BEHAVIOR>(static_cast<uint8_t>(common.IQ) + 1);}
                    break;
                }

            }
            common.ok = true;
        }
    }
}

void Unit :: evolution(uint8_t)
{

}

const Unit_Position & Unit :: get_Position() const
{   return position;}

void Unit :: index(size_t a)
{   position.index = a;}

void Unit :: element(DAMAGE_TYPE type)
{
    if (DAMAGE_TYPE::COUNT != type)
        {common.element_type = type;}
}
void Unit :: attack ()
{   common.type_attack = !common.type_attack;}

OWNER Unit::get_owner() const
{   return common.owner;}

GENUS Unit:: get_display_name() const
{   return common.name;}




