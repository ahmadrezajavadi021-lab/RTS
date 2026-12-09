#ifndef GENERAL_H
#define GENERAL_H

#include <cstdint>

#include "Unit.hpp"
#include "../core/General_Stats.hpp"

class General : virtual public Unit
{
    private:
        SOLDIER soldier;
        uint8_t number;
        float time;

    public :
        General (Unit_Complete & , Unit_Position & , std::vector<std::reference_wrapper<Effect>> & , std::shared_ptr<Game_master> , std::shared_ptr<Player_Wallet> , SOLDIER , uint8_t);
        General (Unit_Complete & , Unit_Position & , std::shared_ptr<Game_master> , std::shared_ptr<Player_Wallet> , uint8_t);
};

inline General :: General (Unit_Complete & u1 , Unit_Position & u2 , std::vector<std::reference_wrapper<Effect>> & u3 ,std::shared_ptr<Game_master> u4 , std::shared_ptr<Player_Wallet> u5 , SOLDIER a , uint8_t b) :
Unit(u1 , u2 , u3 , u4 , u5) , soldier(std::move(a)) , number(b){}
inline General :: General (Unit_Complete & u1 , Unit_Position & u2 , std::shared_ptr<Game_master> u3 , std::shared_ptr<Player_Wallet> u4 , uint8_t a) :
Unit(u1 , u2 , u3 , u4) , number(a){}

#endif
