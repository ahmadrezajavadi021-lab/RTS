#ifndef GAME_MASTER_HPP
#define GAME_MASTER_HPP

#include <vector>
#include <memory>
#include <algorithm>

#include "../core/Effect.hpp"

class Unit;
class Commander;
class General;
class Hero;

class Building;
class Core;
class Dungeon;

class Player_Wallet;
class Player_map;
class Master_map;

class Game_master
{
    private:
        std::vector<std::shared_ptr<Commander>>     commander_;
        std::vector<std::shared_ptr<General>>       general_;
        std::vector<std::shared_ptr<Hero>>          hero_;
        std::vector<std::shared_ptr<Unit>>          units_;

        std::vector<std::shared_ptr<Building>>      buildings_;
        std::vector<std::shared_ptr<Core>>          core_;
        std::vector<std::shared_ptr<Dungeon>>       dungeon_;

        std::vector<std::shared_ptr<Player_Wallet>> player_wallets_;
        std::vector<std::shared_ptr<Player_map>>    player_maps_;
        const std::vector<Effect>                         effect_;
        std::shared_ptr<Master_map>                 map_;

        friend class Entity;
        friend class Dead;

        void Commander_add (std::shared_ptr<Commander>);
        void General_add (std::shared_ptr<General>);
        void Hero_add (std::shared_ptr<Hero>);
        void Unit_add (std::shared_ptr<Unit>);

        void Building_add (std::shared_ptr<Building>);
        void Core_add (std::shared_ptr<Core>);
        void Dungeon_add (std::shared_ptr<Dungeon>);

        void Player_Wallet_add (std::shared_ptr<Player_Wallet>);
        void Player_map_add (std::shared_ptr<Player_map>);

        bool Commander_delete (Commander &);
        bool General_delete (General &);
        bool Hero_delete (Hero &);
        bool Unit_delete (Unit &);

        bool Building_delete (Building &);
        bool Core_delete (Core &);
        bool Dungeon_delete (Dungeon &);

        bool Player_Wallet_delete (Player_Wallet &);
        bool Player_map_delete (Player_map &);

    public:
        Game_master( std::vector<Effect> , std::shared_ptr<Master_map> );

        std::shared_ptr<Master_map> get_master_map() const;
        const Effect& id_effect(uint32_t) const;
        void game_delete(std::shared_ptr<Master_map>);
};

template<typename T>
bool erase_from(std::vector<std::shared_ptr<T>>& vec, const T& nit)
{
    auto it = std::find_if(vec.begin(), vec.end(),
        [&nit](const std::shared_ptr<T>& sp) { return sp.get() == &nit; });
    if (it == vec.end())
        return false;
    vec.erase(it);
    return true;
}

template<typename T>
bool erase_from_fast(std::vector<std::shared_ptr<T>>& vec, const T& nit)
{
    auto it = std::find_if(vec.begin(), vec.end(),
        [&nit](const std::shared_ptr<T>& sp) { return sp.get() == &nit; });
    if (it == vec.end())
        return false;
    *it = std::move(vec.back());
    vec.pop_back();
    return true;
}

inline Game_master :: Game_master( std::vector<Effect> a , std::shared_ptr<Master_map> b):
effect_ (a) , map_(std::move(b)) {}

#endif
