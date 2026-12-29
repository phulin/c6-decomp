#pragma once

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
namespace GameCore::City {
inline FreePowerSource::FreePowerSource(GameCore::FixedPoint xAmount, GameCore::FreePowerSourceTypes eSource, int iNumUniqueSources, GameCore::PlotCoord kLocation)
    : m_xAmount(xAmount), m_eSource(eSource), m_iNumUniqueSources(iNumUniqueSources), m_kLocation(kLocation) {}
}
namespace GameCore::City {
inline FreePowerSource::FreePowerSource()
    : FreePowerSource(FixedPoint(0), FreePowerSourceTypes::NO_FREE_POWER_SOURCE_TYPE, 0, PlotCoord()) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::City {
inline AutoVariableString FreePowerSource::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("m_xAmount=%d, m_eSource=%d, m_iNumUniqueSources=%d, m_kLocation=%d,%d",
        m_xAmount.AsFloat(), m_eSource, m_iNumUniqueSources, m_kLocation.x, m_kLocation.y);
    return text;
}
}

namespace GameCore::City {
inline TemporaryPowerSource::TemporaryPowerSource(GameCore::FixedPoint xAmount, GameCore::ResourceTypes eSource, GameCore::Player::CityID kFromCity)
    : m_xAmount(xAmount), m_eSource(eSource), m_kFromCity(kFromCity) {}
}
namespace GameCore::City {
inline TemporaryPowerSource::TemporaryPowerSource()
    : TemporaryPowerSource(FixedPoint(0), ResourceTypes::NO_RESOURCE, Player::CityID()) {}
}
namespace GameCore::City {
inline AutoVariableString TemporaryPowerSource::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("m_xAmount=%d, m_eSource=%d, m_kFromCity.GetPlayer()=%d, m_kFromCity.GetID()=%d",
        m_xAmount.AsFloat(), m_eSource, m_kFromCity.GetPlayer(), m_kFromCity.GetID());
    return text;
}
}

namespace GameCore::City {
inline RequiredPowerSource::RequiredPowerSource(GameCore::FixedPoint xAmount, GameCore::BuildingTypes eBuildingSource, GameCore::ProjectTypes eProjectSource)
    : m_xAmount(xAmount), m_eBuildingSource(eBuildingSource), m_eProjectSource(eProjectSource) {}
}
namespace GameCore::City {
inline RequiredPowerSource::RequiredPowerSource()
    : RequiredPowerSource(FixedPoint(0), BuildingTypes::NO_BUILDING, ProjectTypes::NO_PROJECT) {}
}
namespace GameCore::City {
inline AutoVariableString RequiredPowerSource::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("m_xAmount=%d, m_eBuildingSource=%d, m_eProjectSource=%d",
        m_xAmount.AsFloat(), m_eBuildingSource, m_eProjectSource);
    return text;
}
}

namespace GameCore::City {
inline GeneratedPowerSource::GeneratedPowerSource(GameCore::FixedPoint xAmount, GameCore::ResourceTypes eSource, GameCore::FixedPoint xSourceConsumed, GameCore::Player::CityID kToCity, GameCore::PlotCoord kLocation)
    : m_xAmount(xAmount), m_eSource(eSource), m_xSourceConsumed(xSourceConsumed), m_kToCity(kToCity), m_kLocation(kLocation) {}
}
namespace GameCore::City {
inline GeneratedPowerSource::GeneratedPowerSource()
    : GeneratedPowerSource(FixedPoint(0), ResourceTypes::NO_RESOURCE, FixedPoint(0), Player::CityID(), PlotCoord()) {}
}
namespace GameCore::City {
inline AutoVariableString GeneratedPowerSource::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_xAmount=%d, m_eSource=%d, m_xSourceConsumed=%d, m_kToCity.GetPlayer()=%d, m_kToCity.GetID()=%d, m_kLocation=%d,%d",
        m_xAmount.AsFloat(), m_eSource, m_xSourceConsumed.AsFloat(), m_kToCity.GetPlayer(),
        m_kToCity.GetID(), m_kLocation.x, m_kLocation.y);
    return text;
}
}

namespace GameCore::City {

// Linux XP2 RVA 0x28c0140
inline int Power::GetModifiedFreePower() const {
    return m_iModifiedFreePower;
}

} // namespace GameCore::City

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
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
#ifdef _MSC_VER
__declspec(noinline)
#endif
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
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
namespace GameCore::City {
inline const GameCore::City::Instance & Power::GetCity() const {
    return *m_pCity;
}
}
namespace GameCore::City {
inline GameCore::City::Instance & Power::EditCity() {
    return *m_pCity.edit();
}
}
namespace GameCore::City {
inline void Power::ResetRequiredPower() {
    m_xRequiredPowerTotal = 0;
    m_vRequiredPowerSources.clear();
}
}
