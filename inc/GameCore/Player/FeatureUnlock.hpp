#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/CivicTypes.hpp"
#include "GameCore/FeatureTypes.hpp"

namespace GameCore::Player {

struct FeatureUnlock {
    GameCore::FeatureTypes m_eFeature;
    GameCore::CivicTypes m_eCivic;
    // XP2 declaration 0x2a81be0
    AutoVariableString toString() const;
    // XP2 declaration 0x2a812a0
    FeatureUnlock();
};

} // namespace GameCore::Player
