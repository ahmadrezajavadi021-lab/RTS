#ifndef DEAD_ENTITY_HPP
#define DEAD_ENTITY_HPP

#include <cstdint>
#include <memory>

class Commander;
class General;
class Hero;
class Unit;
class Building;
class Dungeon;
class Core;

class Dead
{
    public:
        static void dead_commander (Commander &);
        static void dead_general (General &);
        static void dead_hero (Hero &);
        static void dead_unit (Unit &);
        static void dead_building (Building &);
        static void dead_core (Core &);
        static uint32_t dead_dungeon (Dungeon &);
};

#endif
