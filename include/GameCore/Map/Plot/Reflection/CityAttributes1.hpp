#pragma once

#include <cstdint>

namespace GameCore::Map::Plot::Reflection {

class CityAttributes1 {
public:
    bool IsValid() const;

    std::uint32_t working = UINT32_MAX, owning = UINT32_MAX, district = UINT32_MAX;
    std::int16_t valid_domains = 0;
    std::uint32_t yield_effect = 0;
    std::int8_t player = -1;
    std::int16_t wonder = -1;
};
static_assert(sizeof(CityAttributes1) == 24);

} // namespace GameCore::Map::Plot::Reflection
