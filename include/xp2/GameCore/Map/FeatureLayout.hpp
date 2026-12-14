#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map {

class FeatureLayout {
public:
    // XP2 declaration 0x2a44120
    ~FeatureLayout();
    // XP2 declaration 0x2a44220
    FeatureLayout();
private:
    uint16_t m_uiLowestPlot;  // 0x0
    GameCore::Map::FeaturePlotArray m_kPlots;  // 0x8
};

} // namespace xp2::GameCore::Map
