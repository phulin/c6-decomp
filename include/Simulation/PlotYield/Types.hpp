#pragma once

#include <cstdint>

namespace Simulation::PlotYield {

using Index = std::int32_t;
using Hash = std::uint32_t;

inline constexpr Hash food = 0x24f057ec, production = 0xbb19ce0a, gold = 0xb761634a,
    science = 0x3a81f8ab, culture = 0xeb3f55e8, faith = 0x7f0f8e76;
inline constexpr Hash city_center = 0x8a32007d, artifact_class = 0x438194d8;

struct YieldTypes {
    Index food, production, gold, science, culture, faith;
    [[nodiscard]] Index NameToYieldType(Hash name) const;
};

struct Yield {
    Hash hash;
    float default_value = 1;
};

} // namespace Simulation::PlotYield
