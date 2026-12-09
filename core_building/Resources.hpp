#ifndef RESOURCES_HPP
#define RESOURCES_HPP

#include <cstdint>

struct Resources
{
    float    time_resources;
    uint16_t ether;

    Resources();
    Resources(float , uint16_t);
};

inline Resources :: Resources(){}

inline Resources ::Resources(float a , uint16_t b ): time_resources(a) , ether(b) {}

#endif
