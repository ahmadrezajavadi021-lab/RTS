#include "Player_map.hpp"
#include "../building/Building.hpp"
#include "../building/Core.hpp"
#include "../building/Dungeon.hpp"
#include "../unit/Commander.hpp"
#include "../unit/General.hpp"
#include "../unit/Hero.hpp"
#include "../unit/Unit.hpp"

#include <functional>

void Player_map::update()
{
    if(auto master = map.lock())
    {
        for (size_t index = 0 ;  index < visible.size() ; index = index + 1)
        {
            if(true == visible[index])
            {
                const Tile_slot& sol = master->get_tile_slot(index);
                std::visit([&](auto & code)
                {
                    if(std::is_same_v<std::decay_t<decltype(code)> , Building*> ||
                       std::is_same_v<std::decay_t<decltype(code)> , Core*>     ||
                       std::is_same_v<std::decay_t<decltype(code)> , Dungeon*>)
                    {
                        if (code != nullptr)
                         {
                            build[index].owner = code->get_owner();
                            build[index].node = code->get_genus();
                         }
                    }
                } , sol.build);
            }
        }
        if(auto wall = wallet.lock())
            {wall->visible_upgrade(visible);}
        else
            {std::fill (visible.begin() , visible.end() , true);}
        for (size_t index = 0 ;  index < visible.size() ; index = index + 1)
        {
            if(true == visible[index])
                {build[index].owner = OWNER::UNOWNED;}
        }
        std::fill (mini_map_data.begin() , mini_map_data.end() , OWNER::UNOWNED);
        for (size_t index = 0 ;  index < mini_map_data.size() ; index = index + 1)
        {
            if(false == visible[index])
            {
                mini_map_data[index] = build[index].owner;
                continue;
            }
            else
            {
                const Tile_slot & sol = master->get_tile_slot(index);
                std::visit([&](auto & code)
                {
                    if(std::is_same_v<std::decay_t<decltype(code)> , Building*> ||
                       std::is_same_v<std::decay_t<decltype(code)> , Core*>     ||
                       std::is_same_v<std::decay_t<decltype(code)> , Dungeon*>)
                    {
                        if (code != nullptr)
                        {mini_map_data[index] = code->get_owner();}
                    }
                } , sol.build);
                if (mini_map_data[index] != OWNER::UNOWNED)
                    {continue;}
                std::visit([&](auto & code)
                {
                    if(std::is_same_v<std::decay_t<decltype(code)> , Commander*> ||
                       std::is_same_v<std::decay_t<decltype(code)> , General*>   ||
                       std::is_same_v<std::decay_t<decltype(code)> , Hero*>      ||
                       std::is_same_v<std::decay_t<decltype(code)> , Unit*> )
                    {
                        if (code != nullptr)
                        {
                            mini_map_data[index] = code->get_owner();
                        }
                    }
                } , sol.air);
                if (mini_map_data[index] != OWNER::UNOWNED)
                    {continue;}
                std::visit([&](auto & code)
                {
                    if(std::is_same_v<std::decay_t<decltype(code)> , Commander*> ||
                       std::is_same_v<std::decay_t<decltype(code)> , General*>   ||
                       std::is_same_v<std::decay_t<decltype(code)> , Hero*>      ||
                       std::is_same_v<std::decay_t<decltype(code)> , Unit*> )
                    {
                        if (code != nullptr)
                        {
                            mini_map_data[index] = code->get_owner();
                        }
                    }
                } , sol.ground);
            }
        }
    }
}

bool Player_map :: update_path (size_t  index , Time_scale & a, const DOMAIN & domain)
{
    if (index >= ground.size())
        {return false;}
    switch (domain)
    {
        case (DOMAIN :: GROUND):
            return ground[index].add(a);
        case (DOMAIN :: AIR) :
            return air[index].add(a);
        default :
            return false;
    }
    return false;
}

bool Player_map :: planning_build_add(Building & code)
{
    if (code.get() !=BUILDING_PHASE::PLANNING)
        {return false;}
    Vector2 vec_m;
    uint8_t width_m;
    uint8_t height_m;
    DOMAIN domain_m;

    const Building_Position & c = code.get_Position();
    vec_m = c.place;
    width_m = c.width;
    height_m = c.height;
    domain_m = c.domain;
    if (auto master = map.lock())
    {
        for(uint8_t i = 0 ; i < width_m ; i = i + 1)
        {
            for(uint8_t j = 0 ; j < height_m ; j = j + 1)
            {
                size_t index_m = static_cast<size_t>((vec_m.x * 2 + i) + master->width * (vec_m.y * 2 + j));
                switch (domain_m)
                {
                    case(DOMAIN::GROUND):
                        if(is_occupied(master->slot[index_m].ground))
                            {return false;}
                        break;
                    case(DOMAIN::AIR):
                        if(is_occupied(master->slot[index_m].air))
                            {return false;}
                        break;
                    default:
                        return false;
                }
                switch(domain_m)
                {
                    case(DOMAIN::GROUND):
                        switch(master->dynamic[index_m])
                        {
                            case(TILE_TYPE::FREE):
                                break;
                            case(TILE_TYPE::GROUND_ONLY):
                                if(!is_occupied(master->slot[index_m].build))
                                    {break;}
                            case(TILE_TYPE::AIR_ONLY):
                            case(TILE_TYPE::BLOCKED):
                            default:
                                return false;
                        }
                        break;
                    case(DOMAIN::AIR):
                        switch(master->dynamic[index_m])
                        {
                            case(TILE_TYPE::FREE):
                                break;
                            case(TILE_TYPE::AIR_ONLY):
                                if(!is_occupied(master->slot[index_m].build))
                                    {break;}
                            case(TILE_TYPE::GROUND_ONLY):
                            case(TILE_TYPE::BLOCKED):
                            default:
                                return false;
                        }
                        break;
                    default:
                        break;
                }
            }
        }
        for(uint8_t i = 0 ; i < width_m ; i = i + 1)
        {
            for(uint8_t j = 0 ; j < height_m ; j = j + 1)
            {
                size_t index_m = static_cast<size_t>((vec_m.x * 2 + i) + master->width * (vec_m.y * 2 + j));
                plan[index_m] = &code;
            }
        }
        return true;
    }

    return false;
}

bool Player_map :: planning_build_release(Building & code)
{
    Vector2 vec_m;
    uint8_t width_m;
    uint8_t height_m;

    const Building_Position & c = code.get_Position();
    vec_m = c.place;
    width_m = c.width;
    height_m = c.height;
    if (auto master = map.lock())
    {
        for(uint8_t i = 0 ; i < width_m ; i = i + 1)
        {
            for(uint8_t j = 0 ; j < height_m ; j = j + 1)
            {
                size_t index_m = static_cast<size_t>((vec_m.x * 2 + i) + master->width * (vec_m.y * 2 + j));
                if (plan[index_m] == &code)
                    {plan[index_m] = nullptr;}
            }
        }
        return true;
    }
    return false;
}

const std::vector <Remembered> & Player_map :: get_build () const
{   return build;}

const std::vector <bool> & Player_map :: get_visible () const
{   return visible;}

const std::vector <OWNER> & Player_map::get_mini_map() const
{   return mini_map_data;}

ACTOR Player_map::pick_at(const Vector2& vec_m) const
{
    ACTOR type;
    if(auto master = map.lock())
    {
        if(vec_m.x < 0.0f || vec_m.y < 0.0f || vec_m.x >= master->width  / 2.0f || vec_m.y >= master->height / 2.0f)
            {return std::monostate{};}
        size_t index = static_cast<size_t>((vec_m.x * 2) + (master->width * vec_m.y * 2));
        if(visible[index] == false)
            {return std::monostate{};}
        const Tile_slot& sol = master->get_tile_slot(index);
        std::visit([&](auto & code)
        {
            if(std::is_same_v<std::decay_t<decltype(code)> , Building*> ||
               std::is_same_v<std::decay_t<decltype(code)> , Core*>     ||
               std::is_same_v<std::decay_t<decltype(code)> , Dungeon*>)
            {
                if(code != nullptr)
                    {type = std::ref(*code);}
            }
        } , sol.build);
        if(!std::holds_alternative<std::monostate>(type))
            {return type;}
        std::visit([&](auto & code)
        {
            if(std::is_same_v<std::decay_t<decltype(code)> , Commander*> ||
               std::is_same_v<std::decay_t<decltype(code)> , General*>   ||
               std::is_same_v<std::decay_t<decltype(code)> , Hero*>      ||
               std::is_same_v<std::decay_t<decltype(code)> , Unit*> )
            {
                if(code != nullptr)
                    {type = std::ref(*code);}
            }
        } , sol.air);
        if(!std::holds_alternative<std::monostate>(type))
            {return type;}
        std::visit([&](auto & code)
        {
            if(std::is_same_v<std::decay_t<decltype(code)> , Commander*> ||
               std::is_same_v<std::decay_t<decltype(code)> , General*>   ||
               std::is_same_v<std::decay_t<decltype(code)> , Hero*>      ||
               std::is_same_v<std::decay_t<decltype(code)> , Unit*> )
            {
                if(code != nullptr)
                    {type = std::ref(*code);}
            }
        } , sol.ground);
        return type;
    }
    return std::monostate{};
}

ACTOR Player_map::pick_at_reverse(const Vector2& vec_m) const
{
    ACTOR type;
    if(auto master = map.lock())
    {
        if(vec_m.x < 0.0f || vec_m.y < 0.0f || vec_m.x >= master->width  / 2.0f || vec_m.y >= master->height / 2.0f)
            {return std::monostate{};}
        size_t index = static_cast<size_t>((vec_m.x * 2) + (master->width * vec_m.y * 2));
        if(visible[index] == false)
            {return std::monostate{};}
        const Tile_slot& sol = master->get_tile_slot(index);
        std::visit([&](auto & code)
        {
            if(std::is_same_v<std::decay_t<decltype(code)> , Commander*> ||
               std::is_same_v<std::decay_t<decltype(code)> , General*>   ||
               std::is_same_v<std::decay_t<decltype(code)> , Hero*>      ||
               std::is_same_v<std::decay_t<decltype(code)> , Unit*> )
            {
                if(code != nullptr)
                    {type = std::ref(*code);}
            }
        } , sol.ground);
        if(!std::holds_alternative<std::monostate>(type))
            {return type;}
        std::visit([&](auto & code)
        {
            if(std::is_same_v<std::decay_t<decltype(code)> , Commander*> ||
               std::is_same_v<std::decay_t<decltype(code)> , General*>   ||
               std::is_same_v<std::decay_t<decltype(code)> , Hero*>      ||
               std::is_same_v<std::decay_t<decltype(code)> , Unit*> )
            {
                if(code != nullptr)
                    {type = std::ref(*code);}
            }
        } , sol.air);
        if(!std::holds_alternative<std::monostate>(type))
            {return type;}
        std::visit([&](auto & code)
        {
            if(std::is_same_v<std::decay_t<decltype(code)> , Building*> ||
               std::is_same_v<std::decay_t<decltype(code)> , Core*>     ||
               std::is_same_v<std::decay_t<decltype(code)> , Dungeon*>)
            {
                if(code != nullptr)
                    {type = std::ref(*code);}
            }
        } , sol.build);
        return type;
    }
    return std::monostate{};
}

ACTOR_UNIT Player_map::pick_in_rect(const Vector2& vec1, const Vector2& vec2) const
{
    ACTOR_UNIT type;
    float x_1 , x_2 , y_1 , y_2;
    if(vec1.x < vec2.x)
        {x_1 = vec1.x ; x_2 = vec2.x;}
    else
        {x_1 = vec2.x ; x_2 = vec1.x;}
    if(vec1.y < vec2.y)
        {y_1 = vec1.y ; y_2 = vec2.y;}
    else
        {y_1 = vec2.y ; y_2 = vec1.y;}
    if(auto master = map.lock())
    {
        if(x_1 < 0 || x_1 > master->width  / 2.0f)
            {x_1 = 0;}
        if(x_2 < 0 || x_2 > master->width  / 2.0f)
            {x_2 = master->width  / 2.0f;}
        if(y_1 < 0 || y_1 > master->height  / 2.0f)
            {y_1 = 0;}
        if(y_2 < 0 || y_2 > master->height  / 2.0f)
            {y_2 = master->height  / 2.0f;}
        uint8_t z = 0;
        for(size_t i = 0; i < (x_2 - x_1) * 2 || z < 50; i = i + 1)
        {
            for(size_t j = 0; j < (y_2 - y_1) * 2 && z < 50; j = j + 1)
            {
                size_t index = static_cast<size_t>((x_1 * 2 + i) + master->width * (y_1 * 2 + j));
                if(visible[index] == false)
                    {continue;}
                const Tile_slot& sol = master->get_tile_slot(index);
                std::visit([&](auto & code)
                {
                    if(std::is_same_v<std::decay_t<decltype(code)> , Commander*> ||
                       std::is_same_v<std::decay_t<decltype(code)> , General*>   ||
                       std::is_same_v<std::decay_t<decltype(code)> , Hero*>      ||
                       std::is_same_v<std::decay_t<decltype(code)> , Unit*> )
                    {
                        if(code != nullptr)
                            {type.push_back(std::ref(*code));}
                    }
                } , sol.air);
                std::visit([&](auto & code)
                {
                    if(std::is_same_v<std::decay_t<decltype(code)> , Commander*> ||
                       std::is_same_v<std::decay_t<decltype(code)> , General*>   ||
                       std::is_same_v<std::decay_t<decltype(code)> , Hero*>      ||
                       std::is_same_v<std::decay_t<decltype(code)> , Unit*> )
                    {
                        if(code != nullptr)
                            {type.push_back(std::ref(*code));}
                    }
                } , sol.ground);
                z = type.size();
            }
        }
    }
    return type;
}

