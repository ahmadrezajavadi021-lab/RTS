#ifndef BUILDING_HPP
#define BUILDING_HPP

#include <variant>
#include <memory>
#include <queue>
#include <optional>


#include "../core/Types.hpp"
#include "../core/Specifications.hpp"
#include "../core/Position.hpp"

#include "../core_building/Defend.hpp"
#include "../core_building/Supply.hpp"
#include "../core_building/Summoning.hpp"
#include "../core_building/Resources.hpp"
#include "../core_building/Research.hpp"

class Game_master;
class Master_map;
class Player_Wallet;

class Attack;
class Core;
class Dungeon;
class Dead;

class Building
{
    protected:
        std::variant <Defend , Research , Resources , Summoning , Supply> build;
        Specifications spec;
        Building_Position pos;

        std::weak_ptr<Game_master> master;
        std::weak_ptr<Player_Wallet> wallet;

        float remaining_build_time;
        uint16_t resources;

        BUILDING_PHASE type = BUILDING_PHASE::PLANNING;
        const BUILDING code;

        friend class Attack;
        friend class Dead;
        friend class Player_Wallet;
    public:
        Building ( Defend    & , Specifications & , Building_Position & , std::shared_ptr<Game_master> , std::shared_ptr<Player_Wallet> , float , uint16_t );
        Building ( Research  & , Specifications & , Building_Position & , std::shared_ptr<Game_master> , std::shared_ptr<Player_Wallet> , float , uint16_t );
        Building ( Resources & , Specifications & , Building_Position & , std::shared_ptr<Game_master> , std::shared_ptr<Player_Wallet> , float , uint16_t );
        Building ( Summoning & , Specifications & , Building_Position & , std::shared_ptr<Game_master> , std::shared_ptr<Player_Wallet> , float , uint16_t );
        Building ( Supply    & , Specifications & , Building_Position & , std::shared_ptr<Game_master> , std::shared_ptr<Player_Wallet> , float , uint16_t );

        void update_passive_HP();
        void update_passive_MP();

        std::optional<float> start_construction();
        std::optional<float> complete_construction();
        std::optional<float> initiate_deconstruction();
        void apply_mid_deconstruction_refund();

        void supply_add();

        std::optional<float> summoning_add (const size_t &);
        std::optional<float> summoning_cancel(const size_t &);
        std::optional<float> summoning_try_start_next();
        void summoning_on_training_complete();
        void summoning_spawn_ready_unit();
        bool summoning_is_training() const;
        bool summoning_is_ready() const;

        std::optional<float> resources_time() const;

        std::optional<float> research_start (const TYPE_RESEARCHS &);
        void research_upgrade();
        void research_cancel();

        void defend_type();
        void defend_element(DAMAGE_TYPE);

        BUILDING_PHASE get () const;
        BUILDING get_build () const;
        DOMAIN get_domain  () const;
        GENUS get_genus    () const;
        OWNER get_owner    () const;
        const Building_Position & get_Position() const;

        uint32_t calculate_death_xp() const;
};

inline Building :: Building  ( Defend & m1  , Specifications & m2 , Building_Position & m3 , std::shared_ptr<Game_master> m4 ,
                              std::shared_ptr<Player_Wallet> m5 , float a , uint16_t b) :
build(std::move(m1)) , spec(std::move(m2)) , pos(std::move(m3)) , master(m4) , wallet(m5) , remaining_build_time(a) , resources(b) , code(BUILDING::DEFEND){}

inline Building :: Building ( Research &m1  , Specifications & m2 , Building_Position & m3 , std::shared_ptr<Game_master> m4 ,
                              std::shared_ptr<Player_Wallet> m5 , float a , uint16_t b) :
build(std::move(m1)) , spec(std::move(m2)) , pos(std::move(m3)) , master(m4) , wallet(m5) , remaining_build_time(a) , resources(b) , code (BUILDING::RESEARCH){}

inline Building :: Building ( Resources &m1 , Specifications & m2 , Building_Position & m3 , std::shared_ptr<Game_master> m4 ,
                              std::shared_ptr<Player_Wallet> m5 , float a , uint16_t b) :
build(std::move(m1)) , spec(std::move(m2)) , pos(std::move(m3)) , master(m4) , wallet(m5) , remaining_build_time(a) , resources(b) , code (BUILDING::RESOURCES){}

inline Building :: Building ( Summoning &m1 , Specifications & m2 , Building_Position & m3 , std::shared_ptr<Game_master> m4 ,
                              std::shared_ptr<Player_Wallet> m5 , float a , uint16_t b) :
build(std::move(m1)) , spec(std::move(m2)) , pos(std::move(m3)) , master(m4) , wallet(m5) , remaining_build_time(a) , resources(b) , code (BUILDING::SUMMONING){}

inline Building :: Building ( Supply &m1    , Specifications & m2 , Building_Position & m3 , std::shared_ptr<Game_master> m4 ,
                              std::shared_ptr<Player_Wallet> m5 , float a , uint16_t b):
build(std::move(m1)) , spec(std::move(m2)) , pos(std::move(m3)) , master(m4) , wallet(m5) , remaining_build_time(a) , resources(b) , code (BUILDING::SUPPLY){}



#endif
