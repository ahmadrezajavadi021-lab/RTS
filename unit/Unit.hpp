#ifndef UNIT_H
#define UNIT_H

#include <memory>
#include <array>
#include <vector>
#include <variant>
#include <cstdint>
#include <utility>

#include "../core/Unit_Stats.hpp"
#include "../core/Position.hpp"
#include "../core/Effect.hpp"
#include "../core/Stat_Growth.hpp"

class Game_master;


class Player_Wallet;
class Attack;
class Dead;
class Entity;

class Unit
{
    protected:
        Unit_Complete common;
        Unit_Position position;
        std::vector<std::reference_wrapper<Effect>> active_effects;
        std::weak_ptr<Game_master> master;
        std::weak_ptr<Player_Wallet> wallet;
        friend class Player_Wallet;
        friend class Attack;
        friend class Dead;
        friend class Entity;
    public:
        Unit (Unit_Complete & , Unit_Position & , std::vector<std::reference_wrapper<Effect>> & , std::shared_ptr<Game_master> , std::shared_ptr<Player_Wallet>);
        Unit (Unit_Complete & , Unit_Position & , std::shared_ptr<Game_master> , std::shared_ptr<Player_Wallet>);

        virtual void update_x_positive();
        virtual void update_x_negative();
        virtual void update_y_positive();
        virtual void update_y_negative();

        void update_passive_HP();
        void update_passive_MP();

        bool apply_effect(Effect &);
        void clear_effect (const uint32_t &);
        int32_t get_buff_debuff_delta(const EFFECT &);

        uint32_t calculate_death_xp() const;
        void gain_exp (const uint32_t & );
        void increase_protection (const DAMAGE_TYPE & , const uint8_t & );

        void recompute_stats();
        void evolution(uint8_t);

        const Unit_Position & get_Position() const;
        void index(size_t);

        void element(DAMAGE_TYPE);
        void attack ();

        OWNER get_owner() const;
        GENUS get_display_name() const;
};

inline Unit :: Unit (Unit_Complete & a , Unit_Position & b , std::vector<std::reference_wrapper<Effect>> & c ,std::shared_ptr<Game_master> d , std::shared_ptr<Player_Wallet> e) :
common (std::move(a)) , position (std::move(b)) , active_effects (std::move(c)) , master (d) , wallet(e) {}
inline Unit :: Unit (Unit_Complete & a , Unit_Position & b , std::shared_ptr<Game_master> c , std::shared_ptr<Player_Wallet> d) :
common (std::move(a)) , position (std::move(b)) , master (c) , wallet(d) {}

#endif
