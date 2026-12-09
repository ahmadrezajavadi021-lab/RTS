#include "Evolution.hpp"
#include "json.hpp"
#include "../core/Types.hpp"
#include "../core/Address.hpp"
#include "../unit/Unit.hpp"

#include <array>
#include <optional>
#include <fstream>
#include <filesystem>

std::array<std::optional<GENUS>, 3> evolution::evolution(Unit& U)
{
    std::array<std::optional<GENUS>, 3> result{};
    result.fill(std::nullopt);
    GENUS genus = U.get_display_name();
    std::filesystem::path add = Address::genus;
    std::visit([&](auto& code)
    {
        add /= Address::name(code) / ".json";
    }, genus);
    std::ifstream file(add);
    if (!file.is_open())
        {}
    nlohmann::json j;
    file >> j;
    std::visit([&](auto& code)
    {
        using T = std::decay_t<decltype(code)>;
        if (!j.is_array()) return;
        const size_t n = std::min<size_t>(j.size(), 3);
        for (size_t i = 0; i < n; ++i) {
            const auto& e = j[i];
            if (e.is_null() ||
                (e.is_string() && e.get<std::string>() == "nullopt"))
            {
                result[i] = std::nullopt;
                continue;
            }
            T val = e.get<T>();
            result[i] = GENUS{ val };
        }
    }, genus);
    return result;
}
