#ifndef POSITION_HPP
#define POSITION_HPP

#include <utility>

#include "../core/Types.hpp"
#include "../core/Vector2.hpp"

struct Unit_Position
{
    public:
        Vector2 place{};
        size_t index = 0;
        uint8_t width;
        DOMAIN domain;

        Unit_Position ();
};

inline Unit_Position :: Unit_Position () {}

struct Building_Position
{
    public:
        Vector2 place{};
        uint8_t width;
        uint8_t height;
        DOMAIN domain;

        Building_Position();
        Building_Position(uint8_t , uint8_t , DOMAIN );
};

inline Building_Position :: Building_Position () {}
inline Building_Position :: Building_Position (uint8_t a , uint8_t b , DOMAIN c ) :
width (a) , height (b) , domain (c) {}

#endif
