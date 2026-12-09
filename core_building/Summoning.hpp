#ifndef SUMMONING_HPP
#define SUMMONING_HPP

#include <cstdint>
#include <array>
#include <deque>
#include <utility>

#include "../core/Types.hpp"
#include "../core/Type_Definitions.hpp"

struct Unit_Definition
{
    public:
        GENUS name;
        uint16_t resources;
        float time;
        uint8_t supply_cost;

        Unit_Definition();
        Unit_Definition(GENUS  , uint16_t , float , uint8_t);
};

inline Unit_Definition :: Unit_Definition(){}

inline Unit_Definition :: Unit_Definition(GENUS a , uint16_t b , float c , uint8_t d):
name(a) , resources(b) , time(c) , supply_cost(d) {}

struct Summoning
{
    public:
        std::array<Unit_Definition , 9> unit;
        std::deque<std::size_t> members;
        uint8_t maximum_members;
        TRAINING_STATE state = TRAINING_STATE::WAITING;

        Summoning();
        Summoning(std::array<Unit_Definition , 9> & , uint8_t);
};

inline Summoning :: Summoning () {}
inline Summoning :: Summoning (std::array<Unit_Definition , 9> & a , uint8_t b):
unit(a) , maximum_members(b){}

#endif
