#pragma once

#include "GameCore/City/GrowthSources.hpp"
#include "GameCore/Player/Resources.hpp"

#include <cstddef>
#include <cstdint>

namespace Simulation {

struct LuxuryCity {
    std::uint32_t id;
    std::int32_t population;
    GrowthSources sources{};
};

namespace Luxury {

struct CityScore {
    std::uint32_t id;
    std::int32_t surplus;
};

struct Supply {
    std::int32_t type;
    std::int32_t points;
    bool repeat;
};

[[nodiscard]] bool LowerSurplus(CityScore a, CityScore b) noexcept;
[[nodiscard]] bool MorePoints(Supply a, Supply b) noexcept;

void SortCities(std::span<CityScore> rows, std::size_t budget);
void SortSupply(std::span<Supply> rows, std::size_t budget);

}  // namespace Luxury
}  // namespace Simulation
