#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/FeatureTypes.hpp"
#include "GameCore/YieldTypes.hpp"

namespace GameCore::Player {

struct ChopFeatureBehavior {
    GameCore::FeatureTypes m_eFeatureType;
    bool m_bBan;
    GameCore::YieldTypes m_eYield;
    int m_iAmount;
    // XP2 declaration 0x2b35a90
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
