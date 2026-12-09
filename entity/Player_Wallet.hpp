#ifndef PLAYER_WALLET_HPP
#define PLAYER_WALLET_HPP

#include <memory>
#include <vector>
#include <optional>

#include "../core/Wallet.hpp"

class Unit;
class Building;
class Dungeon;
class Core;
class Dead;

class Player_Wallet
{
    private:
        Wallet wallet;
        friend class Dungeon;
        friend class Core;
        friend class Dead;
    public:
        void add_Commander(std::shared_ptr<Commander>);
        bool add_General(std::shared_ptr<General>);
        bool add_Hero(std::shared_ptr<Hero>);
        void add_Unit(std::shared_ptr<Unit>);

        void add_Building(std::shared_ptr<Building>);

        void upgrade_dead();

        void add_ether(const uint32_t &);
        bool spend_ok(const uint32_t &) const;
        void spend(const uint32_t &);

        bool add_supply_reserved_ok(const uint32_t &) const;
        void add_supply_reserved(const uint32_t &);
        void release_supply_reserved(const uint32_t &);

        bool add_supply_used_ok(const uint32_t& ) const;
        void add_supply_used(const uint32_t& );
        void release_supply_used(const uint32_t &);

        void consume_reserved_supply(const uint32_t&);

        void add_supply_cap(const uint32_t &);
        void release_supply_cap(const uint32_t &);
        std::optional<double> supply_ping() const;

        uint8_t get_research_level (TYPE_RESEARCHS) const;
        TRAINING_STATE get_research_state (TYPE_RESEARCHS) const;

        bool is_research_waiting (TYPE_RESEARCHS) const;
        bool is_research_active (TYPE_RESEARCHS) const;
        bool is_research_unlocked (TYPE_RESEARCHS) const;

        void start_research (TYPE_RESEARCHS);
        void complete_research (TYPE_RESEARCHS);
        void cancel_research (TYPE_RESEARCHS);

        void set_research_level (TYPE_RESEARCHS , uint8_t);
        void advance_research (TYPE_RESEARCHS);

        void visible_upgrade (std::vector<bool> &);
        void upgrade();

        OWNER get_owner() const;
        std::weak_ptr<Player_map> get_map();
        std::optional<EFFECT_HERO> hero_effect() const;


};


#endif
