#include "Game_master.hpp"

#include "../unit/Unit.hpp"
#include "../building/Building.hpp"
#include "../map/Player_map.hpp"
#include "../map/Master_map.hpp"

void Game_master :: Commander_add (std::shared_ptr<Commander> code)
{   commander_.push_back(code);}

void Game_master :: General_add (std::shared_ptr<General> code)
{   general_.push_back(code);}

void Game_master :: Hero_add (std::shared_ptr<Hero> code)
{   hero_.push_back(code);}

void Game_master :: Unit_add (std::shared_ptr<Unit> code)
{   units_.push_back(code);}

void Game_master :: Building_add (std::shared_ptr<Building> code)
{   buildings_.push_back(code);}

void Game_master :: Core_add (std::shared_ptr<Core> code)
{   core_.push_back(code);}

void Game_master :: Dungeon_add (std::shared_ptr<Dungeon> code)
{   dungeon_.push_back(code);}

void Game_master :: Player_Wallet_add (std::shared_ptr<Player_Wallet> code)
{   player_wallets_.push_back(code);}

void Game_master :: Player_map_add (std::shared_ptr<Player_map> code)
{   player_maps_.push_back(code);}

bool Game_master :: Commander_delete (Commander & code)
{   return erase_from (commander_ , code);}

bool Game_master :: General_delete (General & code)
{   return erase_from (general_ , code);}

bool Game_master :: Hero_delete (Hero & code)
{   return erase_from_fast (hero_ , code);}

bool Game_master :: Unit_delete(Unit & code)
{   return erase_from (units_ , code);}

bool Game_master::Building_delete(Building & code)
{   return erase_from (buildings_ , code);}

bool Game_master :: Core_delete (Core & code)
{   return erase_from_fast (core_ , code);}

bool Game_master :: Dungeon_delete (Dungeon & code)
{   return erase_from (dungeon_ , code);}

bool Game_master::Player_Wallet_delete(Player_Wallet & code)
{   return erase_from_fast (player_wallets_ , code);}

bool Game_master::Player_map_delete(Player_map & code)
{   return erase_from_fast (player_maps_ , code);}

std::shared_ptr<Master_map> Game_master::get_master_map() const
{   return map_;}

const Effect& Game_master::id_effect(uint32_t index) const
{
    for(const Effect & code : effect_)
    {
        if(index == code.id)
            {return code;}
    }
    return effect_[0];
}

void Game_master::game_delete(std::shared_ptr<Master_map> m)
{
    std::vector<std::shared_ptr<Commander>>().swap(commander_);
    std::vector<std::shared_ptr<General>>().swap(general_);
    std::vector<std::shared_ptr<Hero>>().swap(hero_);
    std::vector<std::shared_ptr<Unit>>().swap(units_);

    std::vector<std::shared_ptr<Building>>().swap(buildings_);
    std::vector<std::shared_ptr<Core>>().swap(core_);
    std::vector<std::shared_ptr<Dungeon>>().swap(dungeon_);

    std::vector<std::shared_ptr<Player_Wallet>>().swap(player_wallets_);
    std::vector<std::shared_ptr<Player_map>>().swap(player_maps_);
    map_ = m;
}
