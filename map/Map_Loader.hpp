#ifndef MAP_LOADER_HPP
#define MAP_LOADER_HPP

#include <vector>
#include <optional>
#include <filesystem>
#include <fstream>
#include <string>

#include "../core/Types.hpp"

class Master_map;

class Map_Loader
{
    private:
        static std::vector<TILE_TYPE> scale_tiles(const std::vector<TILE_TYPE> & , uint16_t , uint16_t , uint8_t );
        static void owner_load (Master_map & , std::ifstream &);
    public:
        static std::optional<Master_map> map_make(std::filesystem::path);
        static void map_save(uint16_t , uint16_t , TILE_SIZE , const std::vector<uint8_t> & , const std::string &);
};

#endif
