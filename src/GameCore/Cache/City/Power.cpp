#include "GameCore/Player/ComponentID.inl"
#include "FixedPointT.inl"
#include "GameCore/Cache/City/Power.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/City/Power.hpp"

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x271c9f0
void Power::Fill(const GameCore::City::Power * pkPower, Values & kValues) {
    kValues.m_kVariants.m_xFreePower = pkPower->GetFreePower();
    kValues.m_kVariants.m_xTemporaryPower = pkPower->GetTemporaryPower();
    kValues.m_kVariants.m_xRequiredPower = pkPower->GetRequiredPower();
    kValues.m_kVariants.m_bFullyPowered = pkPower->IsFullyPowered();
    kValues.m_kVariants.m_bFullyPoweredByActiveProject = pkPower->IsFullyPoweredByActiveProject();

    kValues.m_vFreePowerSources.clear();
    for (const auto & kSource : pkPower->GetFreePowerSources()) {
        if (!(kSource.m_xAmount > FixedPoint(0))) continue;
        GameCore::CityPower::Reflection::FreePowerSource1 kValue;
        kValue.m_xAmount = kSource.m_xAmount;
        kValue.m_eSource = kSource.m_eSource;
        kValue.m_iNumUniqueSources = kSource.m_iNumUniqueSources;
        kValue.m_kLocation = kSource.m_kLocation;
        kValues.m_vFreePowerSources.push_back(kValue);
    }

    kValues.m_vTemporaryPowerSources.clear();
    for (const auto & kSource : pkPower->GetTemporaryPowerSources()) {
        if (!(kSource.m_xAmount > FixedPoint(0))) continue;
        GameCore::CityPower::Reflection::TemporaryPowerSource1 kValue;
        kValue.m_xAmount = kSource.m_xAmount;
        kValue.m_eSource = kSource.m_eSource;
        kValue.m_kFromCity = kSource.m_kFromCity;
        kValues.m_vTemporaryPowerSources.push_back(kValue);
    }

    kValues.m_vRequiredPowerSources.clear();
    for (const auto & kSource : pkPower->GetRequiredPowerSources()) {
        if (!(kSource.m_xAmount > FixedPoint(0))) continue;
        GameCore::CityPower::Reflection::RequiredPowerSource1 kValue;
        kValue.m_xAmount = kSource.m_xAmount;
        kValue.m_eBuildingSource = kSource.m_eBuildingSource;
        kValue.m_eProjectSource = kSource.m_eProjectSource;
        kValues.m_vRequiredPowerSources.push_back(kValue);
    }

    kValues.m_vGeneratedPowerSources.clear();
    for (const auto & kSource : pkPower->GetGeneratedPowerSources()) {
        if (!(kSource.m_xAmount > FixedPoint(0))) continue;
        GameCore::CityPower::Reflection::GeneratedPowerSource1 kValue;
        kValue.m_xAmount = kSource.m_xAmount;
        kValue.m_eSource = kSource.m_eSource;
        kValue.m_xSourceConsumed = kSource.m_xSourceConsumed;
        kValue.m_kToCity = kSource.m_kToCity;
        kValue.m_kLocation = kSource.m_kLocation;
        kValues.m_vGeneratedPowerSources.push_back(kValue);
    }
}

// Linux XP2 RVA 0x271c9d0
Power::Power(GameCore::Cache::City::Instance * parent)
    : m_pkParent(parent) {}

// Linux XP2 RVA 0x271d0d0
void Power::Update(const GameCore::Cache::City::EventStream::Entry & kEventData) {
    if (kEventData.m_kPower.m_eCommand == EventStream::Command::UPDATE)
        m_kValues = kEventData.m_kPower.m_kValues;
}

// Linux XP2 RVA 0x277e970
bool Power::IsFullyPoweredByActiveProject() const {
    return m_kValues.m_kVariants.m_bFullyPoweredByActiveProject;
}

// Linux XP2 RVA 0x277e9d0
GameCore::Cache::City::Instance * Power::GetCity() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x277ed50
bool Power::IsFullyPowered() const {
    return m_kValues.m_kVariants.m_bFullyPowered;
}

} // namespace GameCore::Cache::City

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x271c9e0
void Power::Initialize(const GameCore::City::Power * pkPower, bool bInitializeChildObjects) {
    Fill(pkPower, m_kValues);
}

// Linux XP2 RVA 0x271cce0
void Power::Update(const GameCore::City::Power * pkPower, bool bUpdateChildObjects, bool bSyncCheck) {
    if (bSyncCheck) Check(pkPower, m_kValues);
    Fill(pkPower, m_kValues);
}

// Linux XP2 RVA 0x277ec50
GameCore::FixedPoint Power::GetFreePower() const {
    return m_kValues.m_kVariants.m_xFreePower;
}

// Linux XP2 RVA 0x277ec70
GameCore::FixedPoint Power::GetTemporaryPower() const {
    return m_kValues.m_kVariants.m_xTemporaryPower;
}

// Linux XP2 RVA 0x277e9a0
const GameCore::Cache::City::Power::TemporaryPowerSourceList & Power::GetTemporaryPowerSources() const {
    return m_kValues.m_vTemporaryPowerSources;
}

// Linux XP2 RVA 0x277e980
GameCore::FixedPoint Power::GetRequiredPower() const {
    return m_kValues.m_kVariants.m_xRequiredPower;
}

// Linux XP2 RVA 0x277e9f0
const GameCore::Cache::City::Power::RequiredPowerSourceList & Power::GetRequiredPowerSources() const {
    return m_kValues.m_vRequiredPowerSources;
}

// Linux XP2 RVA 0x277ec90
GameCore::FixedPoint Power::GetMissingPower() const {
    return GetRequiredPower() - GetFreePower() - GetTemporaryPower();
}

// Linux XP2 RVA 0x277ea30
const GameCore::Cache::City::Power::GeneratedPowerSourceList & Power::GetGeneratedPowerSources() const {
    return m_kValues.m_vGeneratedPowerSources;
}

// Linux XP2 RVA 0x271cd10
void Power::Check(const GameCore::City::Power * pkPower, const GameCore::Cache::City::Power::Values & kValues) {
    Values scratch;
    Fill(pkPower, scratch);
}

// Linux XP2 RVA 0x271cd60
GameCore::FixedPoint Power::CountFreePowerBySource(GameCore::FreePowerSourceTypes eSource) const {
    if (static_cast<int>(eSource) == -1) return FixedPoint(0);
    FixedPoint total(0);
    for (const auto& row : m_kValues.m_vFreePowerSources)
        if (row.m_eSource == eSource) total += row.m_xAmount;
    return total;
}

// Linux XP2 RVA 0x271ce00
uint Power::CountFreePowerByPlots(GameCore::Cache::City::Power::FreePowerSourceFixedList & vFreePowerPlots) const {
    vFreePowerPlots.clear();
    for (const auto& row : m_kValues.m_vFreePowerSources) {
        if (!row.m_kLocation.IsValid() || !(row.m_xAmount > FixedPoint(0))) continue;
        const auto found = eastl::find_if(vFreePowerPlots.begin(), vFreePowerPlots.end(), [row](const GameCore::CityPower::Reflection::FreePowerSource1& item) {
            return item.m_kLocation == row.m_kLocation;
        });
        if (found == nullptr || found == vFreePowerPlots.end()) {
            static_cast<FreePowerSourceFixedList::base_type&>(vFreePowerPlots).push_back(row);
        } else {
            found->m_xAmount += row.m_xAmount;
            found->m_iNumUniqueSources = static_cast<int>(static_cast<uint>(found->m_iNumUniqueSources) + row.m_iNumUniqueSources);
        }
    }
    return static_cast<unsigned int>(vFreePowerPlots.size());
}

// Linux XP2 RVA 0x271cf60
uint Power::CountGeneratedPowerByPlots(GameCore::Cache::City::Power::GeneratedPowerSourceFixedList & vGeneratedPowerPlots) const {
    vGeneratedPowerPlots.clear();
    for (const auto& row : m_kValues.m_vGeneratedPowerSources) {
        if (!row.m_kLocation.IsValid() || !(row.m_xAmount > FixedPoint(0))) continue;
        const auto found = eastl::find_if(vGeneratedPowerPlots.begin(), vGeneratedPowerPlots.end(), [row](const GameCore::CityPower::Reflection::GeneratedPowerSource1& item) {
            return item.m_kLocation == row.m_kLocation && item.m_eSource == row.m_eSource;
        });
        if (found == nullptr || found == vGeneratedPowerPlots.end()) {
            static_cast<GeneratedPowerSourceFixedList::base_type&>(vGeneratedPowerPlots).push_back(row);
        } else {
            found->m_xAmount += row.m_xAmount;
            found->m_xSourceConsumed += row.m_xSourceConsumed;
        }
    }
    return static_cast<unsigned int>(vGeneratedPowerPlots.size());
}

} // namespace GameCore::Cache::City
