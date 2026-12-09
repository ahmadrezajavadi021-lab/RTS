#ifndef STAT_GROWTH_HPP
#define STAT_GROWTH_HPP

#include <cstdint>

struct Stat_uint8_t
{
    public:
        uint8_t early;
        uint8_t current;

        Stat_uint8_t();
        Stat_uint8_t(uint8_t);
};

inline Stat_uint8_t :: Stat_uint8_t(){}
inline Stat_uint8_t :: Stat_uint8_t (uint8_t a): early (a) , current (a){}

struct Stat_uint32_t
{
    public:
        uint32_t early;
        uint32_t current;

        Stat_uint32_t();
        Stat_uint32_t(uint32_t);
};

inline Stat_uint32_t :: Stat_uint32_t(){}
inline Stat_uint32_t :: Stat_uint32_t (uint32_t a): early (a) , current (a){}

struct Stat_float
{
    public:
        float early;
        float current;

        Stat_float();
        Stat_float(float);
};

inline Stat_float :: Stat_float(){}
inline Stat_float :: Stat_float (float a): early(a) , current(a){}

struct Stat_Growth
{
    public:
        uint32_t current;
        uint32_t early;
        uint32_t increase;

        Stat_Growth();
        Stat_Growth(uint32_t a, uint32_t b);
};

inline Stat_Growth::Stat_Growth(){}

inline Stat_Growth :: Stat_Growth ( uint32_t a , uint32_t b):
current(a) , early(a) , increase(b){}

struct Stat_HPMP
{
    public:
        uint32_t maximum;
        uint32_t current;
        uint32_t early;
        uint32_t increase;
        Stat_uint32_t restore;

        Stat_HPMP();
        Stat_HPMP(uint32_t a, uint32_t b, uint32_t c);
};
inline Stat_HPMP :: Stat_HPMP (){}
inline Stat_HPMP :: Stat_HPMP (uint32_t a , uint32_t b , uint32_t c):
maximum(a) , current(a) , early(a) , increase(b) , restore(c){}



#endif
