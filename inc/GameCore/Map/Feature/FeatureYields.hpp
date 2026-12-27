#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/Map/Feature/ExtraYield.hpp"
#include "GameCore/Map/Feature/ExtraYieldList.hpp"

namespace GameCore::Map::Feature {

class FeatureYields {
public:
    int m_iPlotIndex;
    GameCore::Map::Feature::ExtraYieldList m_aExtraYields;
    // XP2 declaration 0x2dd9890
    AutoVariableString toString() const;
};

} // namespace GameCore::Map::Feature
