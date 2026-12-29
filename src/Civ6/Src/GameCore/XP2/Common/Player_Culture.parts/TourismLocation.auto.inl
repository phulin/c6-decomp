#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString TourismLocation::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("Plot Index: %d, Lifetime Tourism: %d", m_iPlotIndex, m_iLifetimeTourism);
    return text;
}
}
