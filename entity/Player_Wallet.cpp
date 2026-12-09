#include "Player_Wallet.hpp"

#include "../unit/Unit.hpp"
#include "../unit/Hero.hpp"
#include "../unit/General.hpp"
#include "../unit/Commander.hpp"

#include "../building/Building.hpp"
#include "../building/Core.hpp"
#include "../building/Dungeon.hpp"

#include "../system/Dead_entity.hpp"

#include <algorithm>
#include <vector>
#include <variant>
#include <functional>
#include <cmath>
#include <numbers>
#include <unordered_set>

static void light_cells(Vector2 pos , float radius_world , uint16_t grid_w , uint16_t grid_h , std::vector<bool>& visible)
{
    if (radius_world <= 0.0f)
        {return;}

    const float gx = pos.x * 2.0f;
    const float gy = pos.y * 2.0f;
    const float radius_cells = radius_world * 2.0f;
    int32_t min_x = static_cast<int32_t>(std::floor(gx - radius_cells));
    int32_t max_x = static_cast<int32_t>(std::ceil (gx + radius_cells));
    int32_t min_y = static_cast<int32_t>(std::floor(gy - radius_cells));
    int32_t max_y = static_cast<int32_t>(std::ceil (gy + radius_cells));

    if (min_x < 0)       min_x = 0;
    if (min_y < 0)       min_y = 0;
    if (max_x >= grid_w) max_x = grid_w - 1;
    if (max_y >= grid_h) max_y = grid_h - 1;
    if (min_x > max_x || min_y > max_y)
        {return;}

    const float r2 = radius_cells * radius_cells;
    for (int32_t cy = min_y; cy <= max_y; ++cy)
    {
        for (int32_t cx = min_x; cx <= max_x; ++cx)
        {
            const float dx = (static_cast<float>(cx) + 0.5f) - gx;
            const float dy = (static_cast<float>(cy) + 0.5f) - gy;
            if (dx * dx + dy * dy <= r2)
            {
                const size_t idx = static_cast<size_t>(cx) + static_cast<size_t>(grid_w) * static_cast<size_t>(cy);
                visible[idx] = true;
            }
        }
    }
}

void Player_Wallet :: add_Commander(std::shared_ptr<Commander> m)
{
    wallet.commanders.push_back(m);
    wallet.number_Unit = static_cast<uint32_t>(wallet.commanders.size() + wallet.units.size());
}

bool Player_Wallet :: add_General(std::shared_ptr<General> m)
{
    if(!wallet.general[0].has_value())
    {
        wallet.general[0] = m;
        return true;
    }
    else if(!wallet.general[1].has_value())
    {
        wallet.general[1] = m;
        return true;
    }
    else
        {return false;}
}

bool Player_Wallet :: add_Hero(std::shared_ptr<Hero> m)
{
    if(wallet.hero.has_value())
        {return false;}
    wallet.hero = m;
    return true;
}

void Player_Wallet :: add_Unit(std::shared_ptr<Unit> m)
{
    wallet.units.push_back(m);
    wallet.number_Unit = static_cast<uint32_t>(wallet.commanders.size() + wallet.units.size());
}

void Player_Wallet :: add_Building(std::shared_ptr<Building> m)
{
    wallet.buildings.push_back(m);
    wallet.number_Building = static_cast<uint32_t>(wallet.buildings.size());
}

void Player_Wallet :: upgrade_dead()
{
    if (wallet.hero.has_value())
    {
        auto hero = wallet.hero->lock();
        if (!hero)
            {wallet.hero = std::nullopt;}
    }

    if (wallet.general[0].has_value())
    {
        auto general_1 = wallet.general[0]->lock();
        if (!general_1)
            {wallet.general[0] = std::nullopt;}
    }
    if (wallet.general[1].has_value())
    {
        auto general_2 = wallet.general[1]->lock();
        if (!general_2)
            {wallet.general[1] = std::nullopt;}
    }
    wallet.buildings.erase(
        std::remove_if(wallet.buildings.begin(), wallet.buildings.end(),
            [](const std::weak_ptr<Building>& wp) { return wp.expired(); }),
        wallet.buildings.end()
    );
    wallet.commanders.erase(
        std::remove_if(wallet.commanders.begin(), wallet.commanders.end(),
            [](const std::weak_ptr<Commander>& wp) { return wp.expired(); }),
        wallet.commanders.end()
    );
    wallet.units.erase(
        std::remove_if(wallet.units.begin(), wallet.units.end(),
            [](const std::weak_ptr<Unit>& wp) { return wp.expired(); }),
        wallet.units.end()
    );
}

void Player_Wallet :: add_ether (const uint32_t & ether_m)
{
    wallet.ether = wallet.ether + ether_m;
    wallet.total_ether = wallet.total_ether + ether_m;
}

bool Player_Wallet :: spend_ok (const uint32_t & ether_m) const
{   return wallet.ether >= ether_m;}

void Player_Wallet :: spend (const uint32_t & ether_m)
{
    if(spend_ok(ether_m))
    {
        wallet.ether = wallet.ether - ether_m;
        wallet.expenditure_ether = wallet.expenditure_ether + ether_m;
    }
}

bool Player_Wallet :: add_supply_reserved_ok(const uint32_t & supply_m) const
{   return wallet.supply_cap >= wallet.supply_used + wallet.supply_reserved + supply_m;}

void Player_Wallet :: add_supply_reserved(const uint32_t & supply_m)
{
    if(add_supply_reserved_ok(supply_m))
        {wallet.supply_reserved = wallet.supply_reserved + supply_m;}
}

void Player_Wallet :: release_supply_reserved(const uint32_t & supply_m)
{
    if(wallet.supply_reserved > supply_m)
        {wallet.supply_reserved = wallet.supply_reserved - supply_m;}
    else
        {wallet.supply_reserved = 0;}
}

bool Player_Wallet::add_supply_used_ok(const uint32_t& supply_m) const
{   return wallet.supply_cap >= wallet.supply_used + wallet.supply_reserved + supply_m;}

void Player_Wallet::add_supply_used(const uint32_t& supply_m)
{   wallet.supply_used = wallet.supply_used + supply_m;}

void Player_Wallet :: release_supply_used(const uint32_t & supply_m)
{
    if(wallet.supply_used > supply_m)
        {wallet.supply_used = wallet.supply_used - supply_m;}
    else
        {wallet.supply_used = 0;}
}

void Player_Wallet :: consume_reserved_supply(const uint32_t& supply_m)
{
    if(wallet.supply_cap >= wallet.supply_used + supply_m && wallet.supply_reserved >= supply_m)
    {
        wallet.supply_used = wallet.supply_used + supply_m;
        wallet.supply_reserved = wallet.supply_reserved - supply_m;
    }
    else if (wallet.supply_cap >= wallet.supply_used + supply_m)
    {
        wallet.supply_used = wallet.supply_used + supply_m;
        wallet.supply_reserved = 0;
    }
    else if (wallet.supply_reserved >= supply_m)
    {
        wallet.supply_used = wallet.supply_cap;
        wallet.supply_reserved = wallet.supply_reserved - supply_m;
    }
    else
    {
        wallet.supply_used = wallet.supply_cap;
        wallet.supply_reserved = 0;
    }
}

void Player_Wallet :: add_supply_cap(const uint32_t & supply_m)
{   wallet.supply_cap = wallet.supply_cap + supply_m;}

void Player_Wallet :: release_supply_cap(const uint32_t & supply_m)
{
    if(wallet.supply_cap > supply_m)
        {wallet.supply_cap = wallet.supply_cap - supply_m;}
    else
        {wallet.supply_cap = 0;}
}

std::optional<double> Player_Wallet  :: supply_ping() const
{
    if(wallet.supply_used < wallet.supply_cap)
        {return std::nullopt;}
    double ping_m = (wallet.supply_used - wallet.supply_cap) / 100.0;
    if(ping_m > 0.5)
        {return 0.5;}
    return ping_m;
}

uint8_t Player_Wallet::get_research_level (TYPE_RESEARCHS type_m) const
{   return wallet.research_states[static_cast<size_t>(type_m)].level;}

TRAINING_STATE Player_Wallet::get_research_state (TYPE_RESEARCHS type_m) const
{   return wallet.research_states[static_cast<size_t>(type_m)].state;}

bool Player_Wallet::is_research_waiting (TYPE_RESEARCHS type_m) const
{return wallet.research_states[static_cast<size_t>(type_m)].state == TRAINING_STATE::WAITING;}

bool Player_Wallet::is_research_active (TYPE_RESEARCHS type_m) const
{return wallet.research_states[static_cast<size_t>(type_m)].state == TRAINING_STATE::TRAINING;}

bool Player_Wallet::is_research_unlocked (TYPE_RESEARCHS type_m) const
{return wallet.research_states[static_cast<size_t>(type_m)].state == TRAINING_STATE::READY;}

void Player_Wallet::start_research (TYPE_RESEARCHS type_m)
{
    if(wallet.research_states[static_cast<size_t>(type_m)].state == TRAINING_STATE::WAITING)
        {wallet.research_states[static_cast<size_t>(type_m)].state = TRAINING_STATE::TRAINING;}
}

void Player_Wallet::complete_research (TYPE_RESEARCHS type_m)
{
    if(wallet.research_states[static_cast<size_t>(type_m)].state == TRAINING_STATE::TRAINING)
        {wallet.research_states[static_cast<size_t>(type_m)].state = TRAINING_STATE::READY;}
}

void Player_Wallet::cancel_research (TYPE_RESEARCHS type_m)
{
    if(wallet.research_states[static_cast<size_t>(type_m)].state == TRAINING_STATE::TRAINING)
        {wallet.research_states[static_cast<size_t>(type_m)].state = TRAINING_STATE::WAITING;}
}

void Player_Wallet::set_research_level (TYPE_RESEARCHS type_m , uint8_t level)
{   wallet.research_states[static_cast<size_t>(type_m)].level = level;}

void Player_Wallet::advance_research (TYPE_RESEARCHS type_m)
{
    if(wallet.research_states[static_cast<size_t>(type_m)].state == TRAINING_STATE::READY)
    {
        wallet.research_states[static_cast<size_t>(type_m)].level = wallet.research_states[static_cast<size_t>(type_m)].level + 1;
        wallet.research_states[static_cast<size_t>(type_m)].state = TRAINING_STATE::WAITING;
        upgrade();
    }
}

void Player_Wallet :: visible_upgrade (std::vector<bool> & visible)
{
    if (!wallet.hero.has_value())
        {return;}
    auto hero = wallet.hero->lock();
    if (!hero)
        {return;}

    uint8_t width = hero->get_Position().width;
    std::fill (visible.begin() , visible.end() , false);
    uint32_t grid_w = static_cast<uint32_t>(std::ceil( width * 2.0f));
    uint32_t grid_h = static_cast<uint32_t>(std::ceil(static_cast<float>(visible.size()) / width * 2.0f));
    light_cells(hero->get_Position().place , hero->common.block_light.current , grid_w , grid_h , visible);
    for (size_t index = 0 ; index < 2 ; index = index + 1)
    {
        if (!wallet.general[index].has_value())
        {break;}
        auto general = wallet.general[index]->lock();
        if (general)
            {light_cells(general->get_Position().place , general->common.block_light.current , grid_w , grid_h , visible);}
    }
    for (size_t index = 0 ; index < wallet.commanders.size() ; index = index + 1)
    {
        if (auto code = wallet.commanders[index].lock())
            {light_cells(code->get_Position().place , code->common.block_light.current , grid_w , grid_h , visible);}
    }
    for (size_t index = 0 ; index < wallet.units.size() ; index = index + 1)
    {
        if (auto code = wallet.units[index].lock())
            {light_cells(code->get_Position().place , code->common.block_light.current , grid_w , grid_h , visible);}
    }
}

void Player_Wallet::upgrade ()
{
    for(size_t index = 0 ; index < wallet.units.size() ; index = index + 1)
    {
        if (auto code = wallet.units[index].lock())
        {code->recompute_stats();}
    }
    for(size_t index = 0 ; index < wallet.buildings.size() ; index = index + 1)
    {
        if (auto code = wallet.buildings[index].lock())
            {}
    }
}

OWNER Player_Wallet::get_owner () const
{   return wallet.player;}

std::weak_ptr<Player_map> Player_Wallet :: get_map()
{   return wallet.map;}

std::optional<EFFECT_HERO> Player_Wallet::hero_effect () const
{   return wallet.effect;}


