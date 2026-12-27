#pragma once
#include "GameCore/City/Power.hpp"
#include "GameCore/City/Power.inl"
#include "GameCore/PlotCoord.hpp"
namespace GameCore::City {
inline GameCore::FixedPoint Power::GetFreePower() const {
    const int iModifier = GetModifiedFreePower();
    const GameCore::FixedPoint & xFreePower = m_xFreePower;
    if (iModifier > 0) {
        GameCore::FixedPoint xPercentage(GetModifiedFreePower() + 100);
        return xFreePower.ScaleByPercentage(xPercentage, nullptr);
    }
    return xFreePower;
}
}
namespace GameCore::City {
inline GameCore::FixedPoint Power::GetMissingPower() const {
    return GetRequiredPower() - GetFreePower() - GetTemporaryPower();
}
}
namespace GameCore::City {
inline const GameCore::City::FreePowerSourceList & Power::GetFreePowerSources() const {
    return m_vFreePowerSources;
}
}
namespace GameCore::City {
inline void Power::ChangeModifiedFreePower(int iChange) {
    m_iModifiedFreePower += iChange;
    RecalculatePower();
}
}
namespace GameCore::City {
inline GameCore::FixedPoint Power::GetFreePowerAtPlot(GameCore::PlotCoord kLocation) const {
    if (GetModifiedFreePower() > 0) {
        const GameCore::City::FreePowerSource * pkFound = eastl::find_if(
            m_vFreePowerSources.begin(), m_vFreePowerSources.end(),
            [kLocation](GameCore::City::FreePowerSource kSource) {
                return kSource.m_kLocation == kLocation;
            });
        if (pkFound != nullptr && pkFound != m_vFreePowerSources.end()) {
            const GameCore::FixedPoint xFreePower = pkFound->m_xAmount;
            GameCore::FixedPoint xPercentage(GetModifiedFreePower() + 100);
            return xFreePower.ScaleByPercentage(xPercentage, nullptr);
        }
        return GameCore::FixedPoint(0);
    }
    return GameCore::FixedPoint(0);
}
}
namespace GameCore::City {
inline GameCore::FixedPoint Power::GetTemporaryPower() const {
    return m_xTemporaryPower;
}
}
namespace GameCore::City {
inline const GameCore::City::TemporaryPowerSourceList & Power::GetTemporaryPowerSources() const {
    return m_vTemporaryPowerSources;
}
}
namespace GameCore::City {
inline const GameCore::City::RequiredPowerSourceList & Power::GetRequiredPowerSources() const {
    return m_vRequiredPowerSources;
}
}
namespace GameCore::City {
inline const GameCore::City::GeneratedPowerSourceList & Power::GetGeneratedPowerSources() const {
    return m_vGeneratedPowerSources;
}
}
namespace GameCore::City {
inline void Power::InitializeLists() {
    m_vFreePowerSources.clear();
    m_vFreePowerSources.reserve(5);
    m_vTemporaryPowerSources.clear();
    m_vRequiredPowerSources.clear();
    m_vGeneratedPowerSources.clear();
}
}
