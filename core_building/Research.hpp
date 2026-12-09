#ifndef RESEARCH_HPP
#define RESEARCH_HPP

#include <cstdint>
#include <vector>
#include <array>
#include <optional>
#include <utility>


#include"../core/Types.hpp"

struct UpgradeCost
{
    public:
        float time_research;
        uint16_t ether;

        UpgradeCost(float , uint16_t);
};

inline UpgradeCost :: UpgradeCost (float a , uint16_t b):
time_research(a) , ether(b){}

struct Researching_level
{
    public:
        std::vector <UpgradeCost> upgrade;
        TYPE_RESEARCHS id_research;
        uint8_t max_level_research;

        Researching_level();
        Researching_level(std::vector<UpgradeCost> & , TYPE_RESEARCHS);
};

inline Researching_level::Researching_level(){}

inline Researching_level :: Researching_level(std::vector<UpgradeCost> & a , TYPE_RESEARCHS b):
upgrade(std::move(a)) , id_research(b)
{   max_level_research = static_cast<uint8_t>(upgrade.size());}

struct Research
{
    public:
        std::array <Researching_level , 9> type;
        std::optional<TYPE_RESEARCHS> name = std::nullopt;

        Research();
        Research(std::array<Researching_level , 9> &);
};

inline Research :: Research () {}
inline Research :: Research (std::array<Researching_level , 9> & m): type(std::move(m)) {}

#endif
