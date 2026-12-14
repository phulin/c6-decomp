#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Unit::Sight {

class PlotEntry {
public:
    // XP2 declaration 0x2c38670
    PlotEntry();
    // XP2 declaration 0x2c45990
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    unsigned int m_uiIndex;  // 0x0
    int m_iRing;  // 0x4
};

} // namespace xp2::GameCore::Unit::Sight
