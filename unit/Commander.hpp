#ifndef COMMANDER_H
#define COMMANDER_H

#include <array>
#include <cstdint>

#include "Unit.hpp"

class Commander : virtual public Unit
{
    private:
        std::array<bool , 3> a;
        std::array<uint8_t , 3> ability;
    public :
        Commander (Unit_Complete & , Unit_Position & , std::vector<std::reference_wrapper<Effect>> & , std::shared_ptr<Game_master> , std::shared_ptr<Player_Wallet> , std::array<uint8_t , 3>);
        Commander (Unit_Complete & , Unit_Position & , std::shared_ptr<Game_master> , std::shared_ptr<Player_Wallet> , std::array<uint8_t , 3>);
};

inline Commander :: Commander (Unit_Complete & u1 , Unit_Position & u2 , std::vector<std::reference_wrapper<Effect>> & u3 ,std::shared_ptr<Game_master> u4 , std::shared_ptr<Player_Wallet> u5 , std::array<uint8_t , 3> a) :
Unit(u1 , u2 , u3 , u4 , u5) , ability(a){}
inline Commander :: Commander (Unit_Complete & u1 , Unit_Position & u2 , std::shared_ptr<Game_master> u3 , std::shared_ptr<Player_Wallet> u4 , std::array<uint8_t , 3> a) :
Unit(u1 , u2 , u3 , u4) , ability(a){}

#endif
