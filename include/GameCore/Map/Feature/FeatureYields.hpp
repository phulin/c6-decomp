#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Map::Feature {

class FeatureYields {
public:
    // XP2 declaration 0x2dd9890
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2de1480
    ~FeatureYields();
    // XP2 declaration 0x2de18c0
    FeatureYields(GameCore::Map::Feature::FeatureYields &&);
    // XP2 declaration 0x2de1b30
    FeatureYields();
    // XP2 declaration 0x2de1c80
    GameCore::Map::Feature::FeatureYields & operator=(GameCore::Map::Feature::FeatureYields &&);
private:
    int m_iPlotIndex;  // 0x0
    GameCore::Map::Feature::ExtraYieldList m_aExtraYields;  // 0x8
};

} // namespace GameCore::Map::Feature
