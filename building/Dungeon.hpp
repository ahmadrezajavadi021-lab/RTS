#ifndef DUNGEON_HPP
#define DUNGEON_HPP

#include <memory>
#include <optional>
#include <array>
#include <cstdint>

#include "../core_building/Summoning.hpp"
#include "../core/Specifications.hpp"
#include "../core/Position.hpp"

class Game_master;
class Player_Wallet;

class Dungeon
{
    private:
        Summoning summ;
        Specifications spec;
        Building_Position pos;

        std::weak_ptr<Game_master> master;
        std::weak_ptr<Player_Wallet> wallet;

        double percentage;
        std::array<uint8_t , 9> pattern;

        friend class Player_Wallet;
        friend class Dead;
    public:
        Dungeon (Summoning & , Specifications & , Building_Position & , std::shared_ptr<Game_master> , std::shared_ptr<Player_Wallet> , double , std::array<uint8_t , 9> );

        void ready ();

        std::optional<float> summoning_add (const size_t &);
        bool summoning_cancel();
        std::optional<float> summoning_try_start_next();
        void summoning_on_training_complete();
        void summoning_spawn_ready_unit();
        bool summoning_is_training() const;
        bool summoning_is_ready() const;

        DOMAIN get_domain () const;
        GENUS get_genus () const;
        OWNER get_owner() const;
        const Building_Position & get_Position() const;

        uint32_t calculate_death_xp() const;
};

inline Dungeon :: Dungeon (Summoning & a , Specifications & b , Building_Position & c , std::shared_ptr<Game_master> d, std::shared_ptr<Player_Wallet> e , double f , std::array<uint8_t , 9> g) :
summ(std::move(a)) , spec(std::move(b)) , pos(std::move(c)) , master(d) , wallet(e) , percentage(f) , pattern(g){}

#endif
