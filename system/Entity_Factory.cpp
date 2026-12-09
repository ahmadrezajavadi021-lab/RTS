#include "Entity_Factory.hpp"

#include "../core/Address.hpp"
#include "../building/Building.hpp"
#include "../building/Core.hpp"
#include "../building/Dungeon.hpp"

#include "../unit/Commander.hpp"
#include "../unit/General.hpp"
#include "../unit/Hero.hpp"
#include "../unit/Unit.hpp"

#include "../entity/Player_Wallet.hpp"
#include "../entity/Game_master.hpp"
#include "../map/Master_map.hpp"

#include <filesystem>
#include <bit>
#include <fstream>
#include <array>
#include <cstddef>
#include <stdexcept>
#include <type_traits>

bool Entity::entity_unit(std::shared_ptr<Game_master> master , std::shared_ptr<Player_Wallet> wallet , GENUS node , Vector2& vec , OWNER owner)
{
    try
    {
        std::filesystem::path add;
        std::visit([&](auto & code)
        {
              add = Address::genus / Address::name(code) / ".bin";
        } , node);
        std::fstream file(add , std::ios::binary | std::ios::in);
        if(!file.is_open())
            {return false;}
        char magic;
        Unit_Complete com;
        Unit_Position pos;
        file.read(reinterpret_cast<char*>(&magic), sizeof(magic));
        file.read(reinterpret_cast<char*>(&com), sizeof(com));
        file.read(reinterpret_cast<char*>(&pos), sizeof(pos));
        com.name = node;
        pos.place = master->get_master_map()->get_tile_empty(vec , pos.domain);
        com.owner = owner;
        switch (magic)
        {
            case 'C' :
            {
                std::array<uint8_t , 3> ability;
                file.read(reinterpret_cast<char*>(&ability), sizeof(ability));
                std::shared_ptr <Commander> new_commander = std::make_shared<Commander> (com , pos , master , wallet , ability);
                unit_ref ref = std::ref<Commander>(*new_commander);
                if(master->get_master_map()->place_unit(ref))
                    {return false;}
                master->Commander_add(new_commander);
                wallet->add_Commander(new_commander);
                return true;
            }
            case 'g' :
            {
                uint8_t number;
                file.read(reinterpret_cast<char*>(&number), sizeof(number));
                std::shared_ptr <General> new_general = std::make_shared<General> (com , pos , master , wallet , number);
                unit_ref ref = std::ref<General>(*new_general);
                if(master->get_master_map()->place_unit(ref))
                    {return false;}
                master->General_add(new_general);
                wallet->add_General(new_general);
                return true;
            }
            case 'h' :
            {
                std::shared_ptr <Unit> new_unit = std::make_shared<Unit> (com , pos , master , wallet);
                if(master->get_master_map()->place_unit(*new_unit))
                    {return false;}
                master->Unit_add(new_unit);
                wallet->add_Unit(new_unit);
                return true;
            }
            case 'u' :
            {
                std::shared_ptr <Unit> new_unit = std::make_shared<Unit> (com , pos , master , wallet);
                if(master->get_master_map()->place_unit(*new_unit))
                    {return false;}
                master->Unit_add(new_unit);
                wallet->add_Unit(new_unit);
                return true;
            }
            default :
                return false;
        }
    }
    catch(...)
    {}
    return false;
}

bool Entity::entity_building(std::shared_ptr<Game_master> master , std::shared_ptr<Player_Wallet> wallet , GENUS node , Vector2& vec , OWNER b)
{
    try
    {
        std::filesystem::path add;
        std::visit([&](auto & code)
        {
              add = Address::genus / Address::name(code) / ".bin";
        } , node);
        std::fstream file(add , std::ios::binary | std::ios::in);
        if(!file.is_open())
            {return false;}
        char magic;
        Specifications spec;
        Building_Position pos;

        file.read(reinterpret_cast<char*>(&magic), sizeof(magic));
        file.read(reinterpret_cast<char*>(&spec), sizeof(spec));
        file.read(reinterpret_cast<char*>(&pos), sizeof(pos));
        switch(magic)
        {
            case 'b' :
            {
                BUILDING ding;
                float time;
                uint16_t resources;
                file.read(reinterpret_cast<char*>(&ding), sizeof(ding));
                file.read(reinterpret_cast<char*>(&time), sizeof(time));
                file.read(reinterpret_cast<char*>(&resources), sizeof(resources));
                switch (ding)
                {
                    case BUILDING :: DEFEND :
                    {
                        Defend def;
                        file.read(reinterpret_cast<char*>(&def), sizeof(def));
                        std::shared_ptr <Building> new_building = std::make_shared<Building> (def , spec , pos , master , wallet , time , resources);
                        if(!master->get_master_map()->place_building(*new_building))
                            {return false;}
                        master->Building_add(new_building);
                        wallet->add_Building(new_building);
                        return true;
                    }
                    case BUILDING :: RESEARCH :
                    {
                        Research res;
                        file.read(reinterpret_cast<char*>(&res), sizeof(res));
                        std::shared_ptr <Building> new_building = std::make_shared<Building> (res , spec , pos , master , wallet , time , resources);
                        if(!master->get_master_map()->place_building(*new_building))
                            {return false;}
                        master->Building_add(new_building);
                        wallet->add_Building(new_building);
                        return true;
                    }
                    case BUILDING :: RESOURCES :
                    {
                        Resources res;
                        file.read(reinterpret_cast<char*>(&res), sizeof(res));
                        std::shared_ptr <Building> new_building = std::make_shared<Building> (res , spec , pos , master , wallet , time , resources);
                        if(!master->get_master_map()->place_building(*new_building))
                            {return false;}
                        master->Building_add(new_building);
                        wallet->add_Building(new_building);
                        return true;
                    }
                    case BUILDING :: SUMMONING :
                    {
                        Summoning sum;
                        file.read(reinterpret_cast<char*>(&sum), sizeof(sum));
                        std::shared_ptr <Building> new_building = std::make_shared<Building> (sum , spec , pos , master , wallet , time , resources);
                        if(!master->get_master_map()->place_building(*new_building))
                            {return false;}
                        master->Building_add(new_building);
                        wallet->add_Building(new_building);
                        return true;
                    }
                    case BUILDING :: SUPPLY :
                    {
                        Supply sup;
                        file.read(reinterpret_cast<char*>(&sup), sizeof(sup));
                        std::shared_ptr <Building> new_building = std::make_shared<Building> (sup , spec , pos , master , wallet , time , resources);
                        if(!master->get_master_map()->place_building(*new_building))
                            {return false;}
                        master->Building_add(new_building);
                        wallet->add_Building(new_building);
                        return true;
                    }
                    default :
                        return false;
                }
            }
            case 'c' :
            {
                Research rese;
                Resources reso;
                Supply supp;
                file.read(reinterpret_cast<char*>(&rese), sizeof(rese));
                file.read(reinterpret_cast<char*>(&reso), sizeof(reso));
                file.read(reinterpret_cast<char*>(&supp), sizeof(supp));
                std::shared_ptr <Core> new_core = std::make_shared<Core> (rese , reso , supp , spec , pos , master , wallet);
                if(!master->get_master_map()->place_building(*new_core))
                    {return false;}
                master->Core_add(new_core);
            }
            case 'd' :
            {
                Summoning summ;
                double percentage;
                std::array<uint8_t , 9> pattern;
                file.read(reinterpret_cast<char*>(&summ), sizeof(summ));
                file.read(reinterpret_cast<char*>(&percentage), sizeof(percentage));
                file.read(reinterpret_cast<char*>(&pattern), sizeof(pattern));
                std::shared_ptr <Dungeon> new_dungeon = std::make_shared<Dungeon> (summ , spec , pos , master , wallet , percentage , pattern);
                if(!master->get_master_map()->place_building(*new_dungeon))
                    {return false;}
                master->Dungeon_add(new_dungeon);
            }
        }
    }
    catch(...)
    {}

    return false;
}

bool Entity::entity_evolution(std::shared_ptr<Game_master> , Unit&)
{
    return false;
}




