#include "Map_Loader.hpp"
#include "Master_map.hpp"
#include "../core/Address.hpp"
#include <fstream>
#include <cstdint>

std::vector<TILE_TYPE> Map_Loader::scale_tiles(const std::vector<TILE_TYPE>& originalTiles , uint16_t originalX ,uint16_t originalY , uint8_t scale)
{
    const uint16_t newX = originalX * static_cast<uint16_t>(scale);
    const uint16_t newY = originalY * static_cast<uint16_t>(scale);

    std::vector<TILE_TYPE> newTiles (static_cast<std::size_t>(newX) * static_cast<std::size_t>(newY));

    for (uint16_t y = 0 ; y < originalY ; y = y + 1)
    {
        for (uint16_t x = 0 ; x < originalX ; x = x + 1)
        {
            const TILE_TYPE tileValue =originalTiles[static_cast<std::size_t>(y) * originalX + x];
            const uint16_t baseY = y * scale;
            const uint16_t baseX = x * scale;
            for (uint16_t dy = 0; dy < scale; dy = dy + 1)
            {
                for (uint16_t dx = 0; dx < scale; dx = dx + 1)
                {
                    newTiles[static_cast<std::size_t>(baseY + dy) * newX + (baseX + dx)] = tileValue;
                }
            }
        }
    }
    return newTiles;
}

void Map_Loader::owner_load(Master_map& new_map , std::ifstream& file)
{
    uint8_t player;
    file.read(reinterpret_cast<char*>(&player), sizeof(player));
    if (player > static_cast<uint8_t>(OWNER::UNOWNED))
        {return;}
    for (uint8_t p = 0; p < player; ++p)
    {
        uint8_t  owner;
        uint32_t number;

        file.read(reinterpret_cast<char*>(&owner) , sizeof(owner));
        file.read(reinterpret_cast<char*>(&number), sizeof(number));
        if (file.gcount() != static_cast<std::streamsize>(number * sizeof(uint32_t)))
            {}
        bool valid = true;
        std::vector<uint32_t> block(number);
        file.read(reinterpret_cast<char*>(block.data()), static_cast<std::streamsize>(number) * sizeof(uint32_t));
        for (uint32_t idx : block)
        {
            if (idx >= new_map.original.size())
            {
                valid = false;
                break;
            }
        }
        if (valid && block.size() <= new_map.original.size())
            {new_map.add_owner(block, static_cast<OWNER>(owner));}
    }
}

std::optional<Master_map> Map_Loader::map_make(std::filesystem::path add_m)
{
    if(add_m.extension() != ".bin")
        {return std::nullopt;}

    std::ifstream file (add_m , std::ios::in | std::ios::binary);
    if(!file.is_open())
        {return std::nullopt;}

    uint16_t x;
    uint16_t y;
    uint8_t  size_tile;

    file.read(reinterpret_cast<char*>(&x), sizeof(x));
    if(file.fail())
        {return std::nullopt;}

    file.read(reinterpret_cast<char*>(&y), sizeof(y));
    if(file.fail())
        {return std::nullopt;}

    file.read(reinterpret_cast<char*>(&size_tile), sizeof(size_tile));
    if(file.fail())
        {return std::nullopt;}

    if( x == 0 || y == 0)
        {return std::nullopt;}

    if (size_tile > static_cast<uint8_t>(TILE_SIZE::LARGE))
        {return std::nullopt;}

    const TILE_SIZE size = static_cast<TILE_SIZE>(size_tile);
    const std::size_t totalTiles = static_cast<std::size_t>(x) * static_cast<std::size_t>(y);

    std::vector<TILE_TYPE> tiles;
    file.read(reinterpret_cast<char*>(tiles.data()) , static_cast<std::streamsize>(totalTiles));
    if (file.gcount() != static_cast<std::streamsize>(totalTiles))
        {return std::nullopt;}


    tiles.reserve(totalTiles);
    for (TILE_TYPE b : tiles)
    {
        if (static_cast<uint8_t>(b) > static_cast<uint8_t>(TILE_TYPE::BLOCKED))
            {return std::nullopt;}
    }
    switch(size)
    {
        case (TILE_SIZE::SMALL):
        {
            Master_map new_map  (x , y , tiles);
            owner_load(new_map , file);
            return new_map;
        }
        case (TILE_SIZE::MEDIUM):
        {
            auto tile = scale_tiles(tiles , x , y , 2);
            Master_map new_map (x * 2 , y * 2 , tile);
            owner_load(new_map , file);
            return new_map;
        }
        case TILE_SIZE::LARGE:
        {
            auto tile = scale_tiles(tiles , x , y , 4);
            Master_map new_map (x * 4 , y * 4 , tile);
            owner_load(new_map , file);
            return new_map;
        }
        default:
            return std::nullopt;
    }
}

void Map_Loader :: map_save(uint16_t x , uint16_t y , TILE_SIZE size , const std::vector<uint8_t> & tiles , const std::string & new_name_map)
{
    if (!std::filesystem::exists(Address::map) || !std::filesystem::is_directory(Address::map))
        {return;}
    if (x == 0 || y == 0)
        {return;}
    if (tiles.size() != static_cast<std::size_t>(x) * static_cast<std::size_t>(y))
        {return;}
    const std::string target_file_name = new_name_map + ".bin";
    const std::filesystem::path full_path = Address::map / target_file_name;
    std::ofstream file(full_path, std::ios::binary);
    if (!file.is_open())
        {return;}
    const uint8_t size_byte = static_cast<uint8_t>(size);
    file.write(reinterpret_cast<const char*>(&x), sizeof(x));
    file.write(reinterpret_cast<const char*>(&y), sizeof(y));
    file.write(reinterpret_cast<const char*>(&size_byte), sizeof(size_byte));
    file.write(reinterpret_cast<const char*>(tiles.data()), static_cast<std::streamsize>(tiles.size()));
    file.flush();
    if (!file)
    {
        file.close();
        std::filesystem::remove(full_path);
        return;
    }
}

