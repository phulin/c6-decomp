#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/FeatureTypes.hpp"

namespace GameCore::City {

struct FeatureAppealModifier {
    GameCore::FeatureTypes m_eFeature;
    int m_iModifier;
    // XP2 declaration 0x288a120
    AutoVariableString toString() const;
};

} // namespace GameCore::City
