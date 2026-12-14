#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class FeatureAppealModifier {
public:
    // XP2 declaration 0x288a120
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::FeatureTypes m_eFeature;  // 0x0
    int m_iModifier;  // 0x4
};

} // namespace xp2::GameCore::City
