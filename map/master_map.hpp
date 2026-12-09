#ifndef MASTER_MAP_HPP
#define MASTER_MAP_HPP

#include <variant>
#include <optional>
#include <vector>
#include <array>
#include <functional>
#include <cstdint>


#include "../core/Type_Definitions.hpp"
#include "../core/Types.hpp"
#include "../core/Vector2.hpp"
#include "../core/Position.hpp"


class Building;
class Core;
class Dungeon;

class Commander;
class General;
class Hero;
class Unit;

template <class... Ts>
[[nodiscard]] bool is_occupied(const std::variant<Ts*...>& v) noexcept
{
    return std::visit([](auto* p) noexcept {
        return p != nullptr;
    }, v);
}

template <class... Ts>
[[nodiscard]] bool is_same(
    const std::variant<Ts*...>& v,
    const void* addr) noexcept
{
    return std::visit([addr](auto* p) noexcept {
        return static_cast<const void*>(p) == addr;
    }, v);
}

template <class... Ts, class... Us>
[[nodiscard]] bool is_same(
    const std::variant<Ts*...>& v,
    const std::variant<Us...>& ref) noexcept
{
    return std::visit([&v](auto r) noexcept {
        const void* addr = static_cast<const void*>(&r.get());
        return std::visit([addr](auto* p) noexcept {
            return static_cast<const void*>(p) == addr;
        }, v);
    }, ref);
}

template <class... Ts>
void set_null(std::variant<Ts*...>& v) noexcept
{
    std::visit([](auto& p) noexcept {
        p = nullptr;
    }, v);
}

template <class... Ts, class... Us>
void transfer_pointer(std::variant<Ts*...>& dest,
                      const std::variant<Us*...>& src) noexcept
{
    std::visit([&dest](auto* p) noexcept {
        if(p != nullptr)
        {
            dest = p;
        }
    }, src);
}

template <class... Ts, class... Us>
void transfer_pointer(std::variant<Ts*...>& dest,
                      const std::variant<Us...>& src) noexcept
{
    std::visit([&dest](auto& ref) noexcept {
        dest = &ref.get();
    }, src);
}

struct Tile_slot
{
    public:
        std::variant<Building* , Core* , Dungeon*> build{};
        std::variant<Commander* , General* , Hero* , Unit*> air{};
        std::variant<Commander* , General* , Hero* , Unit*> ground{};

        std::optional<TILE_TYPE> ability = std::nullopt;

        [[nodiscard]] bool has_invalid_state() const noexcept
        {return is_occupied(build) && is_occupied(ground) && is_occupied(air);}
};

class Master_map
{
    private:
        uint16_t width;
        uint16_t height;
        const std::vector<TILE_TYPE> original;
        std::vector<TILE_TYPE> dynamic;
        std::vector<Tile_slot> slot;
        std::vector<OWNER> owner;

        Master_map(uint16_t , uint16_t , std::vector<TILE_TYPE> &);
        void add_owner (std::vector<uint32_t> & , OWNER);

        friend class Map_Loader;
        friend class Player_map;
    public:
        TILE_TYPE get_tile(const Vector2 &) const;
        const Tile_slot & get_tile_slot(const Vector2 &) const;
        const Tile_slot & get_tile_slot(const size_t) const;
        const Vector2 get_tile_empty (const Vector2 & , DOMAIN) const;

        bool place_unit(unit_ref);
        bool move_unit(unit_ref);
        void remove_unit(unit_ref);

        bool place_building(build_ref);
        void remove_building(build_ref);
        bool place_ability(TILE_TYPE , const Vector2&);
        void remove_ability(const Vector2&);

        const std::vector<OWNER> & get_owner() const;
};

inline Master_map::Master_map(uint16_t a , uint16_t b , std::vector<TILE_TYPE> & c):
width (a) , height (b) , original (c) , dynamic (std::move(c))
{
    slot.resize(static_cast<std::size_t>(a * b));
    owner.resize(static_cast<std::size_t>(a * b));
}

#endif
