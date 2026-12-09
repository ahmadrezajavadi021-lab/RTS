#ifndef EFFECT_HPP
#define EFFECT_HPP

#include <cstdint>
#include <vector>
#include <utility>

#include "Types.hpp"

struct Modifier
{
    public:
        EFFECT_TYPE type;
        EFFECT_MODE mode;
        EFFECT effect;
        float number;

        Modifier(EFFECT_TYPE , EFFECT_MODE , EFFECT , float);
};

inline Modifier :: Modifier ( EFFECT_TYPE a , EFFECT_MODE b , EFFECT c , float d):
type(a) , mode(b) , effect(c) , number(d)
{
    if(number < 0)
    {
        if(type == EFFECT_TYPE::BUFF)
        {
            type = EFFECT_TYPE::DEBUFF;
            number = number * (-1);
        }
        else
        {
            type = EFFECT_TYPE::BUFF;
            number = number * (-1);
        }
    }
}

struct Effect
{
    public:
        uint32_t id;
        float time;
        std::vector<Modifier> fect;

        Effect(uint32_t  , float , std::vector<Modifier> &);
};

inline Effect :: Effect(uint32_t a, float b , std::vector<Modifier> & c):
    id(a) , time(b) , fect(std::move(c)) {};

#endif
