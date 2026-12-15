#pragma once

#include <cstdint>
#include <vector>

namespace Simulation {

// Owner's diplomacy rows. The same city can appear more than once.
struct CityWarWeariness {
    struct Entry {
        std::uint32_t city;
        std::int32_t amount;
    };
    std::vector<Entry> entries{};
    [[nodiscard]] std::int32_t GetCityWarWeariness(std::uint32_t city) const noexcept;
};

} // namespace Simulation
