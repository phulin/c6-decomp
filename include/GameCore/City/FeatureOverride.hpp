#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::City {

class FeatureOverride {
public:
    // XP2 declaration 0x2860840
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::DistrictTypes eDistrict;  // 0x0
    GameCore::FeatureTypes eFeature;  // 0x4
};

} // namespace GameCore::City
