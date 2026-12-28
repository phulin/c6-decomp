#pragma once
#include "GameCore/Unit/Sight/PlotEntry.hpp"
namespace GameCore::Unit::Sight {
inline PlotEntry::PlotEntry(uint uiIndex, int iRing) : m_uiIndex(uiIndex), m_iRing(iRing) {}
}
#include "AutoVariableString.hpp"
namespace GameCore::Unit::Sight {
inline AutoVariableString PlotEntry::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("Plot %d, ring %d", m_uiIndex, m_iRing);
    return text;
}
}
namespace GameCore::Unit::Sight {
inline PlotEntry::PlotEntry() = default;
}
