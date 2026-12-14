#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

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
