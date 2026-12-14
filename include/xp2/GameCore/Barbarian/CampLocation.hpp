#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Barbarian {

class CampLocation {
public:
    // XP2 declaration 0x2833270
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x28337f0
    GameCore::Barbarian::CampLocation & operator=(const GameCore::Barbarian::CampLocation & rhs);
    // XP2 declaration 0x2839610
    GameCore::Barbarian::CampLocation & operator=(GameCore::Barbarian::CampLocation && rhs);
private:
    int m_iPlotIndex;  // 0x0
};

} // namespace xp2::GameCore::Barbarian
