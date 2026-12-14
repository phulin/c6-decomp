#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class YieldChangeFromFeatures {
public:
    // XP2 declaration 0x2863440
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::FeatureTypes m_eFeature;  // 0x0
    GameCore::YieldTypes m_eYield;  // 0x4
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameCore::City
