#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#ifndef _MSC_VER
namespace GameCore::Cache::City {
inline int Culture::GetTurnsUntilExpansion() const {
    return m_kValues.m_kVariants.m_iTurnsUntilExpansion;
}
}
namespace GameCore::Cache::City {
inline int Culture::GetNextPlot() const {
    return m_kValues.m_kVariants.m_iNextPlotToAcquire;
}
}
#endif
namespace GameCore::Cache::City {
inline void Culture::Check(const GameCore::City::Culture * pkCityCulture, const GameCore::Cache::City::Culture::Values & kValues) {
    Values scratch;
    Fill(pkCityCulture, scratch);
}
}
