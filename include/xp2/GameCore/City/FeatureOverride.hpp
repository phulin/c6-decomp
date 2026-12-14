#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class FeatureOverride {
public:
    // XP2 declaration 0x2860840
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::DistrictTypes eDistrict;  // 0x0
    GameCore::FeatureTypes eFeature;  // 0x4
};

} // namespace xp2::GameCore::City
