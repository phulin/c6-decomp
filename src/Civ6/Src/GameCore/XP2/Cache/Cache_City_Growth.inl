#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.h"
#ifndef _MSC_VER
namespace GameCore::Cache::City {
inline int Growth::GetHousingFromGreatWorks() const {
    return m_kValues.m_kVariants.m_iHousingFromGreatWorks;
}
}
namespace GameCore::Cache::City {
inline int Growth::GetTurnsUntilGrowth() const {
    return m_kValues.m_kVariants.m_iTurnsUntilGrowth;
}
}
namespace GameCore::Cache::City {
inline int Growth::GetTurnsUntilStarvation() const {
    return m_kValues.m_kVariants.m_iTurnsUntilStarvation;
}
}
#endif
namespace GameCore::Cache::City {
inline void Growth::Check(const GameCore::City::Growth * pkCityGrowth, const GameCore::Cache::City::Growth::Values & kValues) {
    Values scratch;
    Fill(pkCityGrowth, scratch);
}
}
