#ifndef SUPPLY_HPP
#define SUPPLY_HPP

#include <cstdint>

struct Supply
{
    public:
        bool supply_applied = false;
        uint8_t supply;

        Supply();
        Supply(uint8_t);
};

inline Supply :: Supply () {}

inline Supply :: Supply (uint8_t sup) : supply(sup){}

#endif
