#ifndef PLAYER_MAP_HPP
#define PLAYER_MAP_HPP

#include <memory>
#include <vector>
#include <variant>

#include "../core/Time_Reservation.hpp"
#include "../core/Types.hpp"
#include "../core/Vector2.hpp"

#include "Master_map.hpp"
#include "../entity/Player_Wallet.hpp"

class Master_map;
class Player_Wallet;

class Building;
class Core;
class Dungeon;

class Commander;
class General;
class Hero;
class Unit;


struct Remembered
{
    public:
        OWNER owner;
        GENUS node;
};

class Player_map
{
    private:
        std::vector<Slot_time> ground;
        std::vector<Slot_time> air;
        std::weak_ptr<Master_map> map;
        std::weak_ptr<Player_Wallet> wallet;
        std::vector<Building*> plan;
        std::vector<Remembered> build;
        std::vector<bool> visible;
        std::vector<OWNER> mini_map_data;
        OWNER player;
    public:
        Player_map(std::shared_ptr<Master_map>, std::shared_ptr<Player_Wallet>);

        void update();
        bool update_path (size_t , Time_scale & , const DOMAIN &);

        bool planning_build_add(Building &);
        bool planning_build_release(Building &);

        const std::vector <Remembered> & get_build () const;
        const std::vector <bool> & get_visible () const;
        const std::vector <OWNER> & get_mini_map() const;

        ACTOR pick_at(const Vector2&) const;
        ACTOR pick_at_reverse( const Vector2&) const;
        ACTOR_UNIT pick_in_rect(const Vector2&, const Vector2&) const;
};

inline Player_map::Player_map(std::shared_ptr<Master_map> a , std::shared_ptr<Player_Wallet> b): map(a) , wallet(b)
{
    player = b->get_owner();
    plan.resize(a->original.size());
    visible.resize(a->original.size());
    mini_map_data.resize(a->original.size());
    build.resize(a->original.size());
    ground.resize(a->original.size());
    air.resize(a->original.size());
}

#endif
