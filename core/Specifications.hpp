#ifndef SPECIFICATIONS_HPP
#define SPECIFICATIONS_HPP

#include <variant>
#include <cstdint>
#include <utility>

#include "Types.hpp"
#include "Type_Definitions.hpp"
#include "Stat_Growth.hpp"

struct Specifications
{
    public:
        Stat_HPMP HP;
        Stat_HPMP MP;
        Stat_Growth defense;
        Stat_Growth physical_resistance;
        Stat_Growth magical_resistance;
        float   block_light;
        GENUS name;
        OWNER owner;
        uint8_t rank;

        Specifications();
        Specifications(Stat_HPMP & , Stat_HPMP & , Stat_Growth & , Stat_Growth & , Stat_Growth & , float , GENUS , OWNER , uint8_t);
};

inline Specifications::Specifications(){}
inline Specifications :: Specifications (Stat_HPMP & a , Stat_HPMP & b , Stat_Growth & c , Stat_Growth & d , Stat_Growth & e , float f ,
                                         GENUS g , OWNER h ,uint8_t i):
    HP(a) , MP(b) , defense(c) , physical_resistance(d) , magical_resistance(e) ,
    block_light(f) , name(g) , owner(h) , rank(i){};

#endif
