#ifndef HERO_H
#define HERO_H

#include "Commander.hpp"
#include "General.hpp"
#include "Unit.hpp"

class Hero : public Commander , public General
{

};

#endif
