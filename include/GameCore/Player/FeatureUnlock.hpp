#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Player {

class FeatureUnlock {
public:
    // XP2 declaration 0x2a812a0
    FeatureUnlock();
    // XP2 declaration 0x2a81be0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::FeatureTypes m_eFeature;  // 0x0
    GameCore::CivicTypes m_eCivic;  // 0x4
};

} // namespace GameCore::Player
