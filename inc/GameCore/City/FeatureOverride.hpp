#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/DistrictTypes.hpp"
#include "GameCore/FeatureTypes.hpp"

namespace GameCore::City {

struct FeatureOverride {
    GameCore::DistrictTypes eDistrict;
    GameCore::FeatureTypes eFeature;
    // XP2 declaration 0x2860840
    AutoVariableString toString() const;
};

} // namespace GameCore::City
