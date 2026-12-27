#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "uint.hpp"

namespace GameCore::Unit::Sight {

class PlotEntry {
public:
    uint m_uiIndex;
    int m_iRing;
    // XP2 declaration 0x2c38670
    PlotEntry() = default;
    // XP2 declaration 0x2c482c0
    PlotEntry(uint uiIndex, int iRing);
    // XP2 declaration 0x2c45990
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit::Sight
