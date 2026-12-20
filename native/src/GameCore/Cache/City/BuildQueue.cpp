#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Cache/City/BuildQueue.hpp"
#include "Data/TypedVariantMap.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Cache/CityBuildQueue/EventStream/Entry.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Operations/Request.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x27096e0
BuildQueue::BuildQueue(GameCore::Cache::City::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27096f0
void BuildQueue::Initialize(const GameCore::City::BuildQueue * pkCityBuildQueue, bool bInitailizeChildObjects) {
    Update(pkCityBuildQueue, false, false);
}

// Linux XP2 RVA 0x2709700
void BuildQueue::Update(const GameCore::City::BuildQueue * pkCityBuildQueue, bool bUpdateChildObjects, bool bSyncCheck) {
    if (bSyncCheck) Check(pkCityBuildQueue, m_kValues);
    Fill(pkCityBuildQueue, m_kValues);
}

// Linux XP2 RVA 0x2709de0
void BuildQueue::Update(const GameCore::Cache::CityBuildQueue::EventStream::Entry & kEntry, bool bUpdateChildObjects) {
    m_kValues = kEntry.m_kValues;
}

// Linux XP2 RVA 0x2709df0
const GameCore::Cache::City::BuildQueueNode * BuildQueue::GetAt(uint uiIndex) const {
    return uiIndex < m_kValues.m_kQueue.GetSize() ? m_kValues.m_kQueue.GetAt(uiIndex) : nullptr;
}

// Linux XP2 RVA 0x2709e30
uint BuildQueue::GetSize() const {
    return m_kValues.m_kQueue.GetSize();
}

// Linux XP2 RVA 0x2709e40
GameCore::Cache::City::Instance * BuildQueue::GetCity() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x2709e50
int BuildQueue::GetProductionYield() const {
    return m_kValues.m_iProductionYield;
}

// Linux XP2 RVA 0x2709f40
int BuildQueue::GetUnitProgress(GameCore::UnitTypes eUnit) const {
    return m_kValues.m_aiUnitProgress[static_cast<int>(eUnit)];
}

// Linux XP2 RVA 0x2709f60
int BuildQueue::GetDistrictProgress(GameCore::DistrictTypes eDistrict) const {
    return m_kValues.m_aiDistrictProgress[static_cast<int>(eDistrict)];
}

// Linux XP2 RVA 0x2709f80
int BuildQueue::GetBuildingProgress(GameCore::BuildingTypes eBuilding) const {
    return m_kValues.m_aiBuildingProgress[static_cast<int>(eBuilding)];
}

// Linux XP2 RVA 0x2709fa0
int BuildQueue::GetProjectProgress(GameCore::ProjectTypes eProject) const {
    return m_kValues.m_aiProjectProgress[static_cast<int>(eProject)];
}

// Linux XP2 RVA 0x2709fc0
int BuildQueue::GetUnitCost(GameCore::UnitTypes eUnit) const {
    return m_kValues.m_aiUnitCost[static_cast<int>(eUnit)];
}

// Linux XP2 RVA 0x2709fe0
int BuildQueue::GetUnitCorpsCost(GameCore::UnitTypes eUnit) const {
    return m_kValues.m_aiUnitCorpsCost[static_cast<int>(eUnit)];
}

// Linux XP2 RVA 0x270a000
int BuildQueue::GetUnitArmyCost(GameCore::UnitTypes eUnit) const {
    return m_kValues.m_aiUnitArmyCost[static_cast<int>(eUnit)];
}

// Linux XP2 RVA 0x270a020
int BuildQueue::GetUnitResourceCost(GameCore::UnitTypes eUnit, GameCore::MilitaryFormationTypes eMilitaryFormation) const {
    const auto& cost = m_kValues.m_aiUnitResourceCost[static_cast<int>(eUnit)];
    if (eMilitaryFormation == MilitaryFormationTypes(2)) return GetUnitArmyResourceCost(eUnit);
    if (eMilitaryFormation == MilitaryFormationTypes(1)) return GetUnitCorpsResourceCost(eUnit);
    return cost;
}

// Linux XP2 RVA 0x270a070
int BuildQueue::GetUnitCorpsResourceCost(GameCore::UnitTypes eUnit) const {
    return m_kValues.m_aiUnitCorpsResourceCost[static_cast<int>(eUnit)];
}

// Linux XP2 RVA 0x270a090
int BuildQueue::GetUnitArmyResourceCost(GameCore::UnitTypes eUnit) const {
    return m_kValues.m_aiUnitArmyResourceCost[static_cast<int>(eUnit)];
}

// Linux XP2 RVA 0x270a0b0
int BuildQueue::GetBuildingCost(GameCore::BuildingTypes eBuilding) const {
    return m_kValues.m_aiBuildingCost[static_cast<int>(eBuilding)];
}

// Linux XP2 RVA 0x270a0d0
int BuildQueue::GetDistrictCost(GameCore::DistrictTypes eDistrict) const {
    return m_kValues.m_aiDistrictCost[static_cast<int>(eDistrict)];
}

// Linux XP2 RVA 0x270a0f0
int BuildQueue::GetProjectCost(GameCore::ProjectTypes eProject) const {
    return m_kValues.m_aiProjectCost[static_cast<int>(eProject)];
}

// Linux XP2 RVA 0x270a110
uint32 BuildQueue::GetPreviousProductionTypeHash() const {
    return m_kValues.m_uiPreviousProductionTypeHash;
}

// Linux XP2 RVA 0x270a350
uint32 BuildQueue::GetCurrentProductionTypeModifier() const {
    return m_kValues.m_uiCurrentProductionTypeModifier;
}

// Linux XP2 RVA 0x270a9e0
bool BuildQueue::HasProductionProgress(GameCore::UnitTypes eUnit) const {
    return m_kValues.m_aiUnitProgress[static_cast<int>(eUnit)] > 0;
}

// Linux XP2 RVA 0x270aa00
bool BuildQueue::HasProductionProgress(GameCore::DistrictTypes eDistrict) const {
    return m_kValues.m_aiDistrictProgress[static_cast<int>(eDistrict)] > 0;
}

// Linux XP2 RVA 0x270aa20
bool BuildQueue::HasProductionProgress(GameCore::BuildingTypes eBuilding) const {
    return m_kValues.m_aiBuildingProgress[static_cast<int>(eBuilding)] > 0;
}

// Linux XP2 RVA 0x270aa40
bool BuildQueue::HasProductionProgress(GameCore::ProjectTypes eProject) const {
    return m_kValues.m_aiProjectProgress[static_cast<int>(eProject)] > 0;
}

// Linux XP2 RVA 0x270aea0
int BuildQueue::GetNumConstructionsAtLocation(int iPlotIndex) const {
    int count = 0;
    for (unsigned i = 0; i < m_kValues.m_aiConstructionLoc.size(); ++i)
        if (m_kValues.m_aiConstructionLoc[i] == iPlotIndex) ++count;
    return count;
}

// Linux XP2 RVA 0x270b210
uint BuildQueue::GetConstructionLocationListSize() const {
    return m_kValues.m_aiConstructionLoc.size();
}

// Linux XP2 RVA 0x270b220
uint BuildQueue::GetConstructionLocationList(short * pkBuffer, uint uiBufferSize) const {
    const auto& plots = m_kValues.m_aiConstructionLoc;
    if (!pkBuffer) return plots.size();
    const auto count = std::min(plots.size(), uiBufferSize);
    if (count) std::memcpy(pkBuffer, plots.data(), count * sizeof(short));
    return count;
}

// Linux XP2 RVA 0x270b280
uint BuildQueue::GetUnitListSize() const {
    return m_kValues.m_aiUnitProgress.size();
}

// Linux XP2 RVA 0x270b530
uint BuildQueue::GetBuildingListSize() const {
    return m_kValues.m_aiBuildingProgress.size();
}

// Linux XP2 RVA 0x270b600
uint BuildQueue::GetDistrictListSize() const {
    return m_kValues.m_aiDistrictProgress.size();
}

// Linux XP2 RVA 0x270b6d0
uint BuildQueue::GetProjectListSize() const {
    return m_kValues.m_aiProjectProgress.size();
}

} // namespace GameCore::Cache::City

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x270aa60
bool BuildQueue::HasBeenPlaced(GameCore::BuildingTypes eBuilding) const {
    const auto index = static_cast<unsigned>(GameCore::Types::GetIndex(eBuilding));
    const auto& plots = m_kValues.m_aiConstructionLoc;
    return index < plots.size() && plots[index] >= 0;
}

// Linux XP2 RVA 0x270b1a0
int BuildQueue::GetConstructionPlot(GameCore::BuildingTypes eBuilding) const {
    const auto index = static_cast<unsigned>(GameCore::Types::GetIndex(eBuilding));
    const auto& plots = m_kValues.m_aiConstructionLoc;
    return index < plots.size() ? plots[index] : -1;
}

} // namespace GameCore::Cache::City
