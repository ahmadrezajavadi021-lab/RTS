#ifndef CORE_HPP
#define CORE_HPP

#include <memory>

#include "../core_building/Research.hpp"
#include "../core_building/Resources.hpp"
#include "../core_building/Supply.hpp"
#include "../core/Specifications.hpp"
#include "../core/Position.hpp"

class Game_master;
class Player_Wallet;
class Dead;

class Core
{
    private:
        Research rese;
        Resources reso;
        Supply supp;
        Specifications spec;
        Building_Position pos;
        std::weak_ptr<Game_master> master;
        std::weak_ptr<Player_Wallet> wallet;
        friend class Dead;
    public:
        Core (Research & , Resources & , Supply & , Specifications & , Building_Position & , std::shared_ptr<Game_master> , std::shared_ptr<Player_Wallet>);

        std::optional<float> research_start (const TYPE_RESEARCHS &);
        void research_upgrade();
        void research_cancel();

        float resources_time() const;

        void supply_add();

        DOMAIN get_domain () const;
        GENUS get_genus () const;
        OWNER get_owner() const;
        const Building_Position & get_Position() const;
};

inline Core :: Core (Research & a , Resources & b  , Supply & c , Specifications & d , Building_Position & e , std::shared_ptr<Game_master> f , std::shared_ptr<Player_Wallet> g) :
rese (std::move(a)) , reso (std::move(b)) , supp(std::move(c)) , spec(std::move(d)) , pos(std::move(e)) , master(f) , wallet(g){}


#endif
