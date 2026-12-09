#ifndef ADDRESS_HPP
#define ADDRESS_HPP

#include <filesystem>
#include <string>
#include <variant>

#include "Types.hpp"

namespace Address
{
    static inline std::filesystem::path genus = "../data/genus";
    static inline std::filesystem::path dungeon = "../data/dungeon";
    static inline std::filesystem::path map = "../data/map";
    inline std::filesystem::path name (GENUS_DEMON);
    inline std::filesystem::path name (GENUS_DWARF);
    inline std::filesystem::path name (GENUS_ELF);
    inline std::filesystem::path name (GENUS_GOBLIN);
    inline std::filesystem::path name (GENUS_HUMAN);
    inline std::filesystem::path name (GENUS_ORC);
};

inline std::filesystem::path Address::name (GENUS_DEMON demon)
{
    std::filesystem::path address = "GENUS_DEMON";
    switch (demon)
    {
        case GENUS_DEMON :: DEMON_LORD :
            return address / "DEMON_LORD";
        case GENUS_DEMON :: DEMON_ASH_BRINGER :
            return address / "DEMON_ASH_BRINGER";
        case GENUS_DEMON :: DEMON_IRON_HEART :
            return address / "DEMON_IRON_HEART";
        case GENUS_DEMON :: DEMON_WINTER_FIEND :
            return address / "DEMON_WINTER_FIEND";
        default :
            return address;
    }
    return address;
}

inline std::filesystem::path Address::name (GENUS_DWARF dwarf)
{
    std::filesystem::path address = "GENUS_DWARF";
    switch(dwarf)
    {
        case GENUS_DWARF :: DWARF_KING :
            return address / "DWARF_KING";
        case GENUS_DWARF :: DWARF_IRON_BULWARK :
            return address / "DWARF_IRON_BULWARK";
        case GENUS_DWARF :: DWARF_STONE_WARDEN :
            return address / "DWARF_STONE_WARDEN";
        case GENUS_DWARF :: DWARF_IRON_PILOT :
            return address / "DWARF_IRON_PILOT";
        default:
            return address;
    }
    return address;
}

inline std::filesystem::path Address::name (GENUS_ELF elf)
{
    std::filesystem::path address = "GENUS_ELF";
    switch(elf)
    {
        case GENUS_ELF :: ELF_QUEEN:
            return address / "ELF_QUEEN";
        case GENUS_ELF :: ELF_WANDERER :
            return address / "ELF_WANDERER";
        case GENUS_ELF :: ELF_MIST_WALKER :
            return address / "ELF_MIST_WALKER";
        case GENUS_ELF :: ELF_SPIRIT_WARDEN :
            return address / "ELF_SPIRIT_WARDEN";

        default:
            return address;
    }

}

inline std::filesystem::path Address::name (GENUS_GOBLIN goblin)
{
    std::filesystem::path address = "GENUS_GOBLIN";
    switch(goblin)
    {
        case GENUS_GOBLIN :: GOBLIN_MASTER :
            return address / "GOBLIN_MASTER";
        case GENUS_GOBLIN :: GOBLIN_SCHEMER :
            return address / "GOBLIN_SCHEMER";
        case GENUS_GOBLIN :: GOBLIN_SHADOW_SCHEME :
            return address / "GOBLIN_SHADOW_SCHEME";
        case GENUS_GOBLIN :: GOBLIN_TRICKSTER :
            return address / "GOBLIN_TRICKSTER";
        default:
            return address;
    }
    return address;
}

inline std::filesystem::path Address::name (GENUS_HUMAN human)
{
    std::filesystem::path address = "GENUS_HUMAN";
    switch(human)
    {
        case GENUS_HUMAN :: HUMAN_WARLORD :
            return address / "HUMAN_WARLORD";
        case GENUS_HUMAN :: HUMAN_DUKE :
            return address / "HUMAN_DUKE";
        case GENUS_HUMAN :: HUMAN_MARSHAL :
            return address / "HUMAN_MARSHAL";
        case GENUS_HUMAN :: HUMAN_ARCH_MAGE :
            return address / "HUMAN_ARCH_MAGE";
        default:
            return address;
    }
    return address;
}

inline std::filesystem::path Address::name (GENUS_ORC orc)
{
    std::filesystem::path address = "GENUS_ORC";
    switch(orc)
    {
        case GENUS_ORC :: ORC_DISASTER :
            return address / "ORC_DISASTER";
        case GENUS_ORC :: ORC_BLOOD_FANG :
            return address / "ORC_BLOOD_FANG";
        case GENUS_ORC :: ORC_WAR_BRINGER :
            return address / "ORC_WAR_BRINGER";
        case GENUS_ORC ::ORC_WAR_CHIEF :
            return address / "ORC_WAR_CHIEF";
        default:
            return address;
    }
    return address;
}

#endif
