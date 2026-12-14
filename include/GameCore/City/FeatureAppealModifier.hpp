#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::City {

class FeatureAppealModifier {
public:
    // XP2 declaration 0x288a120
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::FeatureTypes m_eFeature;  // 0x0
    int m_iModifier;  // 0x4
};

} // namespace GameCore::City
