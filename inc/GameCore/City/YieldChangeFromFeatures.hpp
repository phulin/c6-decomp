#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/FeatureTypes.hpp"
#include "GameCore/YieldTypes.hpp"

namespace GameCore::City {

struct YieldChangeFromFeatures {
    GameCore::FeatureTypes m_eFeature;
    GameCore::YieldTypes m_eYield;
    int m_iAmount;
    // XP2 declaration 0x2863440
    AutoVariableString toString() const;
};

} // namespace GameCore::City
