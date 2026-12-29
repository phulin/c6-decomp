#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
namespace GameCore::Unit::Sight {
inline PlotEntry::PlotEntry(uint uiIndex, int iRing) : m_uiIndex(uiIndex), m_iRing(iRing) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

namespace GameCore::Unit::Sight {
inline PlotEntry::PlotEntry() = default;
}
