#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
namespace GameCore::Cache::City {
inline bool Power::IsFullyPowered() const {
    return m_kValues.m_kVariants.m_bFullyPowered;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint Power::GetFreePower() const {
    return m_kValues.m_kVariants.m_xFreePower;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint Power::GetTemporaryPower() const {
    return m_kValues.m_kVariants.m_xTemporaryPower;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint Power::GetRequiredPower() const {
    return m_kValues.m_kVariants.m_xRequiredPower;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint Power::GetMissingPower() const {
    return GetRequiredPower() - GetFreePower() - GetTemporaryPower();
}
}
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
namespace GameCore::Cache::City {
inline bool Power::IsFullyPoweredByActiveProject() const {
    return m_kValues.m_kVariants.m_bFullyPoweredByActiveProject;
}
}
namespace GameCore::Cache::City {
inline GameCore::Cache::City::Instance * Power::GetCity() const {
    return m_pkParent;
}
}
namespace GameCore::Cache::City {
inline const GameCore::Cache::City::Power::TemporaryPowerSourceList & Power::GetTemporaryPowerSources() const {
    return m_kValues.m_vTemporaryPowerSources;
}
}
namespace GameCore::Cache::City {
inline const GameCore::Cache::City::Power::RequiredPowerSourceList & Power::GetRequiredPowerSources() const {
    return m_kValues.m_vRequiredPowerSources;
}
}
namespace GameCore::Cache::City {
inline const GameCore::Cache::City::Power::GeneratedPowerSourceList & Power::GetGeneratedPowerSources() const {
    return m_kValues.m_vGeneratedPowerSources;
}
}
namespace GameCore::Cache::City {
inline void Power::Check(const GameCore::City::Power * pkPower, const GameCore::Cache::City::Power::Values & kValues) {
    Values scratch;
    Fill(pkPower, scratch);
}
}
