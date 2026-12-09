#include "master_map.hpp"
#include "../core/Types.hpp"
#include "../core/Position.hpp"

#include "../Unit/Commander.hpp"
#include "../Unit/General.hpp"
#include "../Unit/Hero.hpp"
#include "../Unit/Unit.hpp"

#include "../Building/Building.hpp"
#include "../Building/Core.hpp"
#include "../Building/Dungeon.hpp"

#include <cmath>
#include <optional>
#include <queue>
#include <cstddef>
#include <cmath>

static const Tile_slot EMPTY_TILE_SLOT{};

void Master_map::add_owner(std::vector<uint32_t>& a , OWNER b)
{
    for(size_t index : a)
        {owner[index] = b;}
}

TILE_TYPE Master_map :: get_tile(const Vector2 & vec_m) const
{
    if(vec_m.x < 0.0f || vec_m.y < 0.0f || vec_m.x >= width  / 2.0f || vec_m.y >= height / 2.0f)
        {return TILE_TYPE::BLOCKED;}
    size_t index_m = static_cast<size_t>((vec_m.x * 2) + (width * vec_m.y * 2));
    return dynamic[index_m];
}

const Tile_slot& Master_map :: get_tile_slot(const Vector2 & vec_m) const
{
    if(vec_m.x < 0.0f || vec_m.y < 0.0f || vec_m.x >= width  / 2.0f || vec_m.y >= height / 2.0f)
        {return EMPTY_TILE_SLOT;}
    size_t index_m = static_cast<size_t>((vec_m.x * 2) + (width * vec_m.y * 2));
    return slot[index_m];
}

const Tile_slot& Master_map::get_tile_slot(const size_t index) const
{
    if(index >= slot.size())
        {return EMPTY_TILE_SLOT;}
    return slot[index];
}

const Vector2 Master_map :: get_tile_empty (const Vector2 & vec_m , DOMAIN domain) const
{
    const int W = static_cast<int>(width);
    const int H = static_cast<int>(height);
    int cx = static_cast<int>(vec_m.x * 2.0f);
    int cy = static_cast<int>(vec_m.y * 2.0f);
    auto tryCell = [&](int x, int y) -> bool
    {
        if (x < 0 || x >= W || y < 0 || y >= H) return false;

        size_t idx = static_cast<size_t>(x) + static_cast<size_t>(W) * y;

        switch (domain)
        {
            case DOMAIN::AIR:
                if (is_occupied(slot[idx].air))
                    {return false;}
                if (!is_occupied(slot[idx].build))
                    {return true;}
                {
                    bool ok = false;
                    std::visit([&](auto& code)
                    {
                        using T = std::decay_t<decltype(code)>;
                        if constexpr (std::is_same_v<T, Building*> ||
                                      std::is_same_v<T, Core*>     ||
                                      std::is_same_v<T, Dungeon*>)
                        {
                            if (code != nullptr && domain == code->get_domain())
                                ok = true;
                        }
                    }, slot[idx].build);
                    return ok;
                }

            case DOMAIN::GROUND:
                if (is_occupied(slot[idx].ground))
                    return false;
                if (!is_occupied(slot[idx].build))
                    return true;
                {
                    bool ok = false;
                    std::visit([&](auto& code)
                    {
                        using T = std::decay_t<decltype(code)>;
                        if constexpr (std::is_same_v<T, Building*> ||
                                      std::is_same_v<T, Core*>     ||
                                      std::is_same_v<T, Dungeon*>)
                        {
                            if (code != nullptr && domain == code->get_domain())
                                ok = true;
                        }
                    }, slot[idx].build);
                    {return ok;}
                }

            default:
                {return false;}
        }
    };

    // تابع کمکی: تبدیل سلول به مرکز
    auto centerOf = [](int x, int y) -> Vector2 {
        return Vector2{ x * 0.5f + 0.25f, y * 0.5f + 0.25f };
    };
    if (tryCell(cx, cy))
        return centerOf(cx, cy);
    int maxR = std::max(std::max(cx, W - 1 - cx), std::max(cy, H - 1 - cy));
    for (int r = 1; r <= maxR; ++r)
    {
        int y = cy - r;
        if (y >= 0) {
            int xStart = std::max(0, cx - r);
            int xEnd   = std::min(W - 1, cx + r);
            for (int x = xStart; x <= xEnd; ++x)
                if (tryCell(x, y))
                    return centerOf(x, y);
        }
        int x = cx + r;
        if (x < W) {
            int yStart = std::max(0, cy - r + 1);
            int yEnd   = std::min(H - 1, cy + r);
            for (int yy = yStart; yy <= yEnd; ++yy)
                if (tryCell(x, yy))
                    return centerOf(x, yy);
        }
        y = cy + r;
        if (y < H) {
            int xStart = std::min(W - 1, cx + r - 1);
            int xEnd   = std::max(0, cx - r);
            for (int xx = xStart; xx >= xEnd; --xx)
                if (tryCell(xx, y))
                    return centerOf(xx, y);
        }
        x = cx - r;
        if (x >= 0) {
            int yStart = std::min(H - 1, cy + r - 1);
            int yEnd   = std::max(0, cy - r + 1);
            for (int yy = yStart; yy >= yEnd; --yy)
                if (tryCell(x, yy))
                    return centerOf(x, yy);
        }
    }
    return vec_m;
}

bool Master_map :: place_unit (unit_ref nit)
{
    Vector2 vec_m;
    DOMAIN domain;
    std::visit([&](auto& code)
    {
        if constexpr (std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Commander>> ||
                      std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<General>>   ||
                      std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Hero>>      ||
                      std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Unit>>)
        {
            const Unit_Position& c = code.get().get_Position();
            vec_m = c.place;
            domain = c.domain;
        }
    }, nit);
    if(vec_m.x < 0.0f || vec_m.y < 0.0f || vec_m.x >= width  / 2.0f || vec_m.y >= height / 2.0f)
        {return false;}
    size_t index_m = static_cast<size_t>((vec_m.x * 2) + (width * vec_m.y * 2));
    switch (domain)
    {
        case(DOMAIN::AIR):
        {
            if(is_occupied(slot[index_m].air))
                {return false;}
             switch(dynamic[index_m])
             {
                case(TILE_TYPE::FREE):
                case(TILE_TYPE::AIR_ONLY):
                    std::visit([&](auto&& code)
                    {
                        if constexpr (std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Commander>> ||
                                      std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<General>>   ||
                                      std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Hero>>      ||
                                      std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Unit>>)
                        {
                            slot[index_m].air = &code.get();
                            code.get().index(index_m);
                        }
                    }, nit);
                    return true;
                case(TILE_TYPE::GROUND_ONLY):
                case(TILE_TYPE::BLOCKED):
                default:
                    return false;
             }
             break;
        }
        case(DOMAIN::GROUND):
        {
             if(is_occupied(slot[index_m].ground))
                {return false;}
             switch(dynamic[index_m])
             {
                case(TILE_TYPE::FREE):
                case(TILE_TYPE::GROUND_ONLY):
                    std::visit([&](auto&& code)
                    {
                        if constexpr (std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Commander>> ||
                                      std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<General>>   ||
                                      std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Hero>>      ||
                                      std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Unit>>)
                        {
                            slot[index_m].ground = &code.get();
                            code.get().index(index_m);
                        }
                    }, nit);
                    return true;
                case(TILE_TYPE::AIR_ONLY):
                case(TILE_TYPE::BLOCKED):
                default:
                    return false;
             }
             break;
        }
    }
    return false;
}

bool Master_map::move_unit (unit_ref nit)
{
    Vector2 vec_m;
    size_t index_old;
    DOMAIN domain_m;
    std::visit([&](auto& code)
    {
        if constexpr (std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Commander>> ||
                      std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<General>>   ||
                      std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Hero>>      ||
                      std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Unit>>)
        {
            const Unit_Position& c = code.get().get_Position();
            vec_m = c.place;
            index_old = c.index;
            domain_m = c.domain;
        }
    } , nit);
    if(vec_m.x < 0.0f || vec_m.y < 0.0f || vec_m.x >= width  / 2.0f || vec_m.y >= height / 2.0f)
        {return false;}
    size_t index_new = static_cast<size_t>((vec_m.x * 2) + (width * vec_m.y * 2));
    if(index_new == index_old)
        {return true;}
    switch (domain_m)
    {
        case(DOMAIN::AIR):
        {
            if(is_occupied(slot[index_new].air))
                {return false;}
            switch(dynamic[index_new])
            {
                case(TILE_TYPE::FREE):
                case(TILE_TYPE::AIR_ONLY):
                    if(is_same(slot[index_old].air , nit))
                    {
                        set_null(slot[index_old].air);
                        std::visit([&](auto& code)
                        {
                            if constexpr (std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Commander>> ||
                                          std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<General>>   ||
                                          std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Hero>>      ||
                                          std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Unit>>)
                            {
                                slot[index_new].air = &code.get();
                                code.get().index(index_new);
                            }
                        } , nit);
                        return true;
                    }
                    return false;
                case(TILE_TYPE::GROUND_ONLY):
                case(TILE_TYPE::BLOCKED):
                default:
                    return false;
             }
        }

        case(DOMAIN::GROUND):
        {
             if(is_occupied(slot[index_new].ground))
                {return false;}
             switch(dynamic[index_new])
             {
                case(TILE_TYPE::FREE):
                case(TILE_TYPE::GROUND_ONLY):
                    if(is_same(slot[index_old].ground , nit))
                    {
                        set_null(slot[index_old].ground);
                        std::visit([&](auto& code)
                        {
                            if constexpr (std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Commander>> ||
                                          std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<General>>   ||
                                          std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Hero>>      ||
                                          std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Unit>>)
                            {
                                slot[index_new].ground = &code.get();
                                code.get().index(index_new);
                            }
                        }, nit);
                        return true;
                    }
                    return false;
                case(TILE_TYPE::AIR_ONLY):
                case(TILE_TYPE::BLOCKED):
                default:
                    return false;
             }
        }

    }
    return false;
}

void Master_map :: remove_unit (unit_ref nit)
{
    Vector2 vec_m;
    DOMAIN domain;
    size_t index;
    std::visit([&](auto& code)
    {
        if constexpr (std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Commander>> ||
                      std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<General>>   ||
                      std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Hero>>      ||
                      std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Unit>>)
        {
            const Unit_Position& c = code.get().get_Position();
            vec_m = c.place;
            domain = c.domain;
            index = c.index;
        }
    }, nit);
    if(vec_m.x < 0.0f || vec_m.y < 0.0f || vec_m.x >= width  / 2.0f || vec_m.y >= height / 2.0f)
        {return ;}
    if(index != static_cast<size_t>((vec_m.x * 2) + (width * vec_m.y * 2)))
        {return;}
    if(domain == DOMAIN::GROUND)
    {
        if(is_occupied(slot[index].ground))
        {
            if(is_same(slot[index].ground , nit))
            {
                set_null(slot[index].ground);
            }
        }
    }
    if(domain == DOMAIN::AIR)
    {
        if(is_occupied(slot[index].air))
        {
            if(is_same(slot[index].air, nit))
            {
                set_null(slot[index].air);
            }
        }
    }
}

bool Master_map::place_building (build_ref ding)
{
    Vector2 vec_m;
    uint8_t width_m;
    uint8_t height_m;
    DOMAIN domain_m;
    std::visit([&](auto& code)
    {
        if constexpr (std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Building>> ||
                      std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Core>>     ||
                      std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Dungeon>>)
        {
            const Building_Position & c = code.get().get_Position();
            vec_m = c.place;
            width_m = c.width;
            height_m = c.height;
            domain_m = c.domain;
        }
    } , ding);
    if(vec_m.x < 0.0f || vec_m.y < 0.0f ||
       (vec_m.x + (width_m * 0.5f)) > width  / 2.0f || (vec_m.y + (height_m * 0.5f )) > height / 2.0f)
        {return false;}
    if(std::floor(vec_m.x * 2.0f) != vec_m.x * 2.0f || std::floor(vec_m.y * 2.0f) != vec_m.y * 2.0f)
        {return false;}
    for(uint8_t i = 0 ; i < width_m ; i = i + 1)
    {
        for(uint8_t j = 0 ; j < height_m ; j = j + 1)
        {
            size_t index_m = static_cast<size_t>((vec_m.x * 2 + i) + width * (vec_m.y * 2 + j));
            switch (domain_m)
            {
                case(DOMAIN::GROUND):
                    if(is_occupied(slot[index_m].ground))
                        {return false;}
                    break;
                case(DOMAIN::AIR):
                    if(is_occupied(slot[index_m].air))
                        {return false;}
                    break;
                default:
                    return false;
            }
            switch(domain_m)
            {
                case(DOMAIN::GROUND):
                    switch(dynamic[index_m])
                    {
                        case(TILE_TYPE::FREE):
                            break;
                        case(TILE_TYPE::GROUND_ONLY):
                            if(!is_occupied(slot[index_m].build))
                                {break;}
                        case(TILE_TYPE::AIR_ONLY):
                        case(TILE_TYPE::BLOCKED):
                        default:
                            return false;
                    }
                    break;
                case(DOMAIN::AIR):
                    switch(dynamic[index_m])
                    {
                        case(TILE_TYPE::FREE):
                            break;
                        case(TILE_TYPE::AIR_ONLY):
                            if(!is_occupied(slot[index_m].build))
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
            size_t index_m = static_cast<size_t>((vec_m.x * 2 + i) + width * (vec_m.y * 2 + j));
            switch(domain_m)
            {
                case(DOMAIN::GROUND):
                    switch(dynamic[index_m])
                    {
                        case(TILE_TYPE::FREE):
                            dynamic[index_m] = TILE_TYPE::AIR_ONLY;
                            std::visit([&](auto& code)
                            {
                                if constexpr (std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Building>> ||
                                              std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Core>>     ||
                                              std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Dungeon>>)
                                    {slot[index_m].build = &code.get();}
                            } , ding);
                            break;
                        case(TILE_TYPE::GROUND_ONLY):
                            dynamic[index_m] = TILE_TYPE::BLOCKED;
                            std::visit([&](auto& code)
                            {
                                if constexpr (std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Building>> ||
                                              std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Core>>     ||
                                              std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Dungeon>>)
                                    {slot[index_m].build = &code.get();}
                            } , ding);
                            break;
                        default:
                            break;
                    }
                    break;
                case(DOMAIN::AIR):
                    switch(dynamic[index_m])
                    {
                        case(TILE_TYPE::FREE):
                            dynamic[index_m] = TILE_TYPE::GROUND_ONLY;
                            std::visit([&](auto& code)
                            {
                                if constexpr (std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Building>> ||
                                              std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Core>>     ||
                                              std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Dungeon>>)
                                    {slot[index_m].build = &code.get();}
                            } , ding);
                            break;
                        case(TILE_TYPE::AIR_ONLY):
                            dynamic[index_m] = TILE_TYPE::BLOCKED;
                            std::visit([&](auto& code)
                            {
                                if constexpr (std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Building>> ||
                                              std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Core>>     ||
                                              std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Dungeon>>)
                                    {slot[index_m].build = &code.get();}
                            } , ding);;
                           break;
                        default:
                            break;
                    }
                    break;
            }
        }
    }
    return true;
}

void Master_map::remove_building (build_ref ding)
{
    Vector2 vec_m;
    uint8_t width_m;
    uint8_t height_m;
    std::visit([&](auto& code)
    {
        if constexpr (std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Building>> ||
                      std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Core>>     ||
                      std::is_same_v<std::decay_t<decltype(code)>, std::reference_wrapper<Dungeon>>)
        {
            const Building_Position & c = code.get().get_Position();
            vec_m = c.place;
            width_m = c.width;
            height_m = c.height;
        }
    } , ding);
    if(vec_m.x < 0.0f || vec_m.y < 0.0f ||
       (vec_m.x + (width_m * 0.5f)) > width  / 2.0f || (vec_m.y + (height_m * 0.5f )) > height / 2.0f)
        {return;}
    if(std::floor(vec_m.x * 2.0f) != vec_m.x * 2.0f || std::floor(vec_m.y * 2.0f) != vec_m.y * 2.0f)
        {return;}
    for(uint8_t i = 0 ; i < width_m ; i = i + 1)
    {
        for(uint8_t j = 0 ; j < height_m ; j = j + 1)
        {
            size_t index_m = static_cast<size_t>((vec_m.x * 2 + i) + width * (vec_m.y * 2 + j));
            if(slot[index_m].ability == TILE_TYPE::FREE)
                {dynamic[index_m] = original[index_m];}
            else
            {
                switch(original[index_m])
                {
                    case(TILE_TYPE::FREE):
                        dynamic[index_m] = slot[index_m].ability.value_or(TILE_TYPE::FREE);
                        break;
                    case(TILE_TYPE::GROUND_ONLY):
                        switch(slot[index_m].ability.value_or(TILE_TYPE::FREE))
                        {
                            case(TILE_TYPE::FREE):
                            case(TILE_TYPE::GROUND_ONLY):
                                dynamic[index_m] = original[index_m];
                                break;
                            case(TILE_TYPE::AIR_ONLY):
                            case(TILE_TYPE::BLOCKED):
                                dynamic[index_m] = TILE_TYPE::BLOCKED;
                                break;
                        }
                        break;
                    case(TILE_TYPE::AIR_ONLY):
                        switch(slot[index_m].ability.value_or(TILE_TYPE::FREE))
                        {
                            case(TILE_TYPE::FREE):
                            case(TILE_TYPE::AIR_ONLY):
                                dynamic[index_m] = original[index_m];
                                break;
                            case(TILE_TYPE::GROUND_ONLY):
                            case(TILE_TYPE::BLOCKED):
                                dynamic[index_m] = TILE_TYPE::BLOCKED;
                                break;
                        }
                        break;
                    case(TILE_TYPE::BLOCKED):
                        dynamic[index_m] = TILE_TYPE::BLOCKED;
                        break;
                }
            }
                if(is_same(slot[index_m].build , ding))
                    {set_null(slot[index_m].build);}
        }
    }
}

bool Master_map::place_ability(TILE_TYPE tile_m , const Vector2& vec_m)
{
    if(vec_m.x < 0.0f || vec_m.y < 0.0f || vec_m.x >= width  / 2.0f || vec_m.y >= height / 2.0f)
        {return false;}
    size_t index_m = static_cast<size_t>((vec_m.x * 2.0f) + (width * vec_m.y * 2.0f));
    if(slot[index_m].ability.has_value())
        {return false;}
    bool your_build = false;
    std::visit([&](auto& code)
    {
        if constexpr (std::is_same_v<std::decay_t<decltype(code)> , Building*> ||
                      std::is_same_v<std::decay_t<decltype(code)> , Core*>     ||
                      std::is_same_v<std::decay_t<decltype(code)> , Dungeon*>)
        {
            if(code != nullptr)
            {
                your_build = true;
            }
        }
    } , slot[index_m].build);
    if(your_build == true)
        {return false;}
    switch(dynamic[index_m])
    {
        case(TILE_TYPE::FREE):
        {
            if(is_occupied(slot[index_m].air) && is_occupied(slot[index_m].ground))
                {return false;}
            if(is_occupied(slot[index_m].air))
            {
                switch(tile_m)
                {
                    case(TILE_TYPE::FREE):
                        return true;
                    case(TILE_TYPE::GROUND_ONLY):
                        return false;
                    case(TILE_TYPE::AIR_ONLY):
                        dynamic[index_m] = TILE_TYPE::AIR_ONLY;
                        slot[index_m].ability = tile_m;
                        return true;
                    case(TILE_TYPE::BLOCKED):
                        dynamic[index_m] = TILE_TYPE::AIR_ONLY;
                        slot[index_m].ability = tile_m;
                        return false;
                    default:
                        return false;
                }
            }
            if(is_occupied(slot[index_m].ground))
            {
                switch(tile_m)
                {
                    case(TILE_TYPE::FREE):
                        return true;
                    case(TILE_TYPE::AIR_ONLY):
                        return false;
                    case(TILE_TYPE::GROUND_ONLY):
                        dynamic[index_m] = TILE_TYPE::GROUND_ONLY;
                        slot[index_m].ability = tile_m;
                        return true;
                    case(TILE_TYPE::BLOCKED):
                        dynamic[index_m] = TILE_TYPE::GROUND_ONLY;
                        slot[index_m].ability = tile_m;
                        return false;
                    default:
                        return false;
                }
            }
            if(!is_occupied(slot[index_m].air) && !is_occupied(slot[index_m].ground))
            {
                switch(tile_m)
                {
                    case(TILE_TYPE::FREE):
                    case(TILE_TYPE::AIR_ONLY):
                    case(TILE_TYPE::GROUND_ONLY):
                    case(TILE_TYPE::BLOCKED):
                        dynamic[index_m] = tile_m;
                        slot[index_m].ability = tile_m;
                        return true;
                    default:
                        return false;
                }
            }
            break;
        }
        case(TILE_TYPE::AIR_ONLY):
        {
            if(is_occupied(slot[index_m].air))
                {return false;}
            switch(tile_m)
            {
                case(TILE_TYPE::FREE):
                    dynamic[index_m] = TILE_TYPE::FREE;
                    slot[index_m].ability = tile_m;
                    return true;
                case(TILE_TYPE::AIR_ONLY):
                    return true;
                case(TILE_TYPE::GROUND_ONLY):
                    dynamic[index_m] = TILE_TYPE::BLOCKED;
                    slot[index_m].ability = tile_m;
                    return true;
                case(TILE_TYPE::BLOCKED):
                    dynamic[index_m] = TILE_TYPE::BLOCKED;
                    slot[index_m].ability = tile_m;
                    return true;
                default:
                    break;
            }
            break;
        }
        case(TILE_TYPE::GROUND_ONLY):
        {
            if(is_occupied(slot[index_m].ground))
                {return  false;}
            switch(tile_m)
            {
                case(TILE_TYPE::FREE):
                    dynamic[index_m] = TILE_TYPE::FREE;
                    slot[index_m].ability = tile_m;
                    return true;
                case(TILE_TYPE::GROUND_ONLY):
                    return true;
                case(TILE_TYPE::AIR_ONLY):
                    dynamic[index_m] = TILE_TYPE::BLOCKED;
                    slot[index_m].ability = tile_m;
                    return true;
                case(TILE_TYPE::BLOCKED):
                    dynamic[index_m] = TILE_TYPE::BLOCKED;
                    slot[index_m].ability = tile_m;
                    return true;
                default:
                    return false;
            }
            break;
        }
        case(TILE_TYPE::BLOCKED):
        {
            switch(tile_m)
            {
                case(TILE_TYPE::FREE):
                    dynamic[index_m] = TILE_TYPE::FREE;
                    slot[index_m].ability = tile_m;
                    return true;
                case(TILE_TYPE::GROUND_ONLY):
                case(TILE_TYPE::AIR_ONLY):
                case(TILE_TYPE::BLOCKED):
                    return true;
                default:
                    return false;
            }
        }
        default:
            return false;
    }
    return false;
}

void Master_map::remove_ability(const Vector2& vec_m)
{
    if(vec_m.x < 0.0f || vec_m.y < 0.0f || vec_m.x >= width / 2.0f || vec_m.y >= height / 2.0f)
        {return;}
    const size_t index_m = static_cast<size_t>(
        (vec_m.x * 2.0f) + (width * vec_m.y * 2.0f));
    if(!slot[index_m].ability.has_value())
        {return;}
    const TILE_TYPE original_ability = *slot[index_m].ability;
    slot[index_m].ability = std::nullopt;
    if(!is_occupied(slot[index_m].build))
    {
        dynamic[index_m] = original[index_m];
        return;
    }

    std::optional<DOMAIN> domain_m;
    std::visit([&](auto* code)
    {
        if constexpr (std::is_same_v<std::decay_t<decltype(code)>, Building*> ||
                      std::is_same_v<std::decay_t<decltype(code)>, Core*>     ||
                      std::is_same_v<std::decay_t<decltype(code)>, Dungeon*>)
        {
            if(code != nullptr)
                {domain_m = code->get_domain();}
        }
    }, slot[index_m].build);

    switch(original_ability)
    {
        case(TILE_TYPE::FREE):
        case(TILE_TYPE::AIR_ONLY):
        case(TILE_TYPE::GROUND_ONLY):
            dynamic[index_m] = original[index_m];
            break;
        case(TILE_TYPE::BLOCKED):
            switch(domain_m.value_or(DOMAIN::GROUND))
            {
                case(DOMAIN::AIR):
                    dynamic[index_m] = (original[index_m] == TILE_TYPE::FREE)
                                        ? TILE_TYPE::GROUND_ONLY
                                        : original[index_m];
                    break;
                case(DOMAIN::GROUND):
                    dynamic[index_m] = (original[index_m] == TILE_TYPE::FREE)
                                        ? TILE_TYPE::AIR_ONLY
                                        : original[index_m];
                    break;
            }
            break;
    }
}

const std::vector<OWNER> & Master_map :: get_owner() const
{return owner;}

