#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class FeatureUnlock {
public:
    // XP2 declaration 0x2a812a0
    FeatureUnlock();
    // XP2 declaration 0x2a81be0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::FeatureTypes m_eFeature;  // 0x0
    GameCore::CivicTypes m_eCivic;  // 0x4
};

} // namespace xp2::GameCore::Player
