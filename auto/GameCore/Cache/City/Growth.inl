#pragma once
#include "GameCore/Cache/City/Growth.hpp"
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
namespace GameCore::Cache::City {
inline int Growth::GetAmenitiesFromGreatPeople() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromGreatPeople;
}
}
namespace GameCore::Cache::City {
inline int Growth::GetAmenitiesFromCityStates() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromCityStates;
}
}
namespace GameCore::Cache::City {
inline int Growth::GetAmenitiesFromReligion() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromReligion;
}
}
namespace GameCore::Cache::City {
inline void Growth::Check(const GameCore::City::Growth * pkCityGrowth, const GameCore::Cache::City::Growth::Values & kValues) {
    Values scratch;
    Fill(pkCityGrowth, scratch);
}
}
