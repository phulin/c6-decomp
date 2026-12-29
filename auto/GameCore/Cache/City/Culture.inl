#pragma once
#include "GameCore/Cache/City/Culture.hpp"
#include "GameCore/City/Culture.hpp"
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
