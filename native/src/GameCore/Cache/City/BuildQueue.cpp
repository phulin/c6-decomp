#include "GameCore/Definition/ProjectCollection.hpp"
#include "GameCore/Definition/DistrictCollection.hpp"
#include "GameCore/Definition/UnitCollection.hpp"
#include "GameCore/Definition/BuildingCollection.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/City/BuildQueueNode.hpp"
#include <cstring>
#include "Types/Vector.inl"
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
    if (eMilitaryFormation == MilitaryFormationTypes(1)) return GetUnitCorpsResourceCost(eUnit);
    if (eMilitaryFormation == MilitaryFormationTypes(2)) return GetUnitArmyResourceCost(eUnit);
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
    const auto& plots = m_kValues.m_aiConstructionLoc;
    int count = 0;
    auto it = plots.begin();
    const auto end = plots.end();
    if (it != end) {
        do {
            if (*it == iPlotIndex) ++count;
            ++it;
        } while (it != end);
    }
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
    uint count = uiBufferSize;
    if (plots.size() <= uiBufferSize) count = plots.size();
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
    const int index = static_cast<int>(GameCore::Types::GetIndex(eBuilding));
    const auto& plots = m_kValues.m_aiConstructionLoc;
    return index < plots.size() && plots[index] >= 0;
}

// Linux XP2 RVA 0x270b1a0
int BuildQueue::GetConstructionPlot(GameCore::BuildingTypes eBuilding) const {
    const int index = static_cast<int>(GameCore::Types::GetIndex(eBuilding));
    const auto& plots = m_kValues.m_aiConstructionLoc;
    return index < plots.size() ? plots[index] : -1;
}

} // namespace GameCore::Cache::City

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x270b290
void BuildQueue::GetUnitsProgress(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiUnitProgress;
    const uint count = values.size() > uiBufferSize ? uiBufferSize : values.size();
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}

// Linux XP2 RVA 0x270b2f0
void BuildQueue::GetUnitsCost(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiUnitCost;
    const uint count = values.size() > uiBufferSize ? uiBufferSize : values.size();
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}

// Linux XP2 RVA 0x270b350
void BuildQueue::GetUnitsCorpsCost(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiUnitCorpsCost;
    const uint count = values.size() > uiBufferSize ? uiBufferSize : values.size();
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}

// Linux XP2 RVA 0x270b3b0
void BuildQueue::GetUnitsArmyCost(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiUnitArmyCost;
    const uint count = values.size() > uiBufferSize ? uiBufferSize : values.size();
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}

// Linux XP2 RVA 0x270b410
void BuildQueue::GetUnitsResourceCost(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiUnitResourceCost;
    const uint count = values.size() > uiBufferSize ? uiBufferSize : values.size();
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}

// Linux XP2 RVA 0x270b470
void BuildQueue::GetUnitsCorpsResourceCost(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiUnitCorpsResourceCost;
    const uint count = values.size() > uiBufferSize ? uiBufferSize : values.size();
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}

// Linux XP2 RVA 0x270b4d0
void BuildQueue::GetUnitsArmyResourceCost(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiUnitArmyResourceCost;
    const uint count = values.size() > uiBufferSize ? uiBufferSize : values.size();
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}

// Linux XP2 RVA 0x270b540
void BuildQueue::GetBuildingsProgress(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiBuildingProgress;
    const uint count = values.size() > uiBufferSize ? uiBufferSize : values.size();
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}

// Linux XP2 RVA 0x270b5a0
void BuildQueue::GetBuildingsCost(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiBuildingCost;
    const uint count = values.size() > uiBufferSize ? uiBufferSize : values.size();
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}

// Linux XP2 RVA 0x270b610
void BuildQueue::GetDistrictsProgress(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiDistrictProgress;
    const uint count = values.size() > uiBufferSize ? uiBufferSize : values.size();
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}

// Linux XP2 RVA 0x270b670
void BuildQueue::GetDistrictsCost(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiDistrictCost;
    const uint count = values.size() > uiBufferSize ? uiBufferSize : values.size();
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}

// Linux XP2 RVA 0x270b6e0
void BuildQueue::GetProjectsProgress(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiProjectProgress;
    const uint count = values.size() > uiBufferSize ? uiBufferSize : values.size();
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}

// Linux XP2 RVA 0x270b740
void BuildQueue::GetProjectsCost(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiProjectCost;
    const uint count = values.size() > uiBufferSize ? uiBufferSize : values.size();
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}

// Linux XP2 RVA 0x270ab90
int BuildQueue::NumEntries(GameCore::UnitTypes eUnit) const {
    const auto index = GameCore::Types::GetIndex(eUnit);
    if (GetSize() != 0) {
        int count = 0;
        uint i = 0;
        do {
            const auto* node = GetAt(i);
            if (node->eDirective == OrderTypes::ORDER_TRAIN && node->GetUnitType() == index) ++count;
        } while (++i < GetSize());
        return count;
    }
    return 0;
}

// Linux XP2 RVA 0x270ac10
int BuildQueue::NumEntries(GameCore::BuildingTypes eBuilding) const {
    const auto index = GameCore::Types::GetIndex(eBuilding);
    if (GetSize() != 0) {
        int count = 0;
        uint i = 0;
        do {
            const auto* node = GetAt(i);
            if (node->eDirective == OrderTypes::ORDER_CONSTRUCT && node->GetBuildingType() == index) ++count;
        } while (++i < GetSize());
        return count;
    }
    return 0;
}

// Linux XP2 RVA 0x270ac90
int BuildQueue::NumEntries(GameCore::DistrictTypes eDistrict) const {
    const auto index = GameCore::Types::GetIndex(eDistrict);
    if (GetSize() != 0) {
        int count = 0;
        uint i = 0;
        do {
            const auto* node = GetAt(i);
            if (node->eDirective == OrderTypes::ORDER_ZONE && node->GetDistrictType() == index) ++count;
        } while (++i < GetSize());
        return count;
    }
    return 0;
}

// Linux XP2 RVA 0x270ad10
int BuildQueue::NumEntries(GameCore::ProjectTypes eProject) const {
    const auto index = GameCore::Types::GetIndex(eProject);
    if (GetSize() != 0) {
        int count = 0;
        uint i = 0;
        do {
            const auto* node = GetAt(i);
            if (node->eDirective == OrderTypes::ORDER_ADVANCE && node->GetProjectType() == index) ++count;
        } while (++i < GetSize());
        return count;
    }
    return 0;
}

// Linux XP2 RVA 0x270aef0
void BuildQueue::GetConstructionsAtLocation(int iPlotIndex, GameCore::Cache::City::BuildQueue::BuildingTypeArray & kBuildings) const {
    int index = 0;
    for (short location : m_kValues.m_aiConstructionLoc) {
        if (location == iPlotIndex) kBuildings.push_back(static_cast<BuildingTypes>(index));
        ++index;
    }
}

// Linux XP2 RVA 0x2709730
void BuildQueue::Check(const GameCore::City::BuildQueue * pkCityBuildQueue, const GameCore::Cache::City::BuildQueue::Values & kValues) {
    // The release sync pass re-queries the lists and discards the results.
    const auto locations = pkCityBuildQueue->GetConstructionLocationListSize();
    ConstructionLocationArray plots;
    plots.resize(locations);
    pkCityBuildQueue->GetConstructionLocationList(plots.data(), locations);

    ProductionProgressArray progress;
    ProductionCostArray cost, corps, army, resource, corpsResource, armyResource;
    const auto units = pkCityBuildQueue->GetUnitListSize();
    progress.resize(units);
    cost.resize(units);
    pkCityBuildQueue->GetUnitsProgress(progress.data(), units);
    pkCityBuildQueue->GetUnitsCost(cost.data(), units);
    // XP2 leaves these two scratch arrays empty, so both calls receive null.
    pkCityBuildQueue->GetUnitsCorpsCost(corps.data(), units);
    pkCityBuildQueue->GetUnitsArmyCost(army.data(), units);
    resource.resize(units);
    corpsResource.resize(units);
    armyResource.resize(units);
    pkCityBuildQueue->GetUnitsResourceCost(resource.data(), units);
    pkCityBuildQueue->GetUnitsCorpsResourceCost(corpsResource.data(), units);
    pkCityBuildQueue->GetUnitsArmyResourceCost(armyResource.data(), units);

    const auto buildings = pkCityBuildQueue->GetBuildingListSize();
    progress.resize(buildings);
    cost.resize(buildings);
    pkCityBuildQueue->GetBuildingsProgress(progress.data(), buildings);
    pkCityBuildQueue->GetBuildingsCost(cost.data(), buildings);

    const auto districts = pkCityBuildQueue->GetDistrictListSize();
    progress.resize(districts);
    cost.resize(districts);
    pkCityBuildQueue->GetDistrictsProgress(progress.data(), districts);
    pkCityBuildQueue->GetDistrictsCost(cost.data(), districts);

    const auto projects = pkCityBuildQueue->GetProjectListSize();
    progress.resize(projects);
    cost.resize(projects);
    pkCityBuildQueue->GetProjectsProgress(progress.data(), projects);
    pkCityBuildQueue->GetProjectsCost(cost.data(), projects);
}

// Linux XP2 RVA 0x2709a90
void BuildQueue::Fill(const GameCore::City::BuildQueue * pkCityBuildQueue, GameCore::Cache::City::BuildQueue::Values & kValues) {
    kValues.m_iProductionYield = pkCityBuildQueue->GetProductionYield().AsInt();
    kValues.m_uiCurrentProductionTypeHash = pkCityBuildQueue->GetCurrentProductionTypeHash();
    kValues.m_uiPreviousProductionTypeHash = pkCityBuildQueue->GetPreviousProductionTypeHash();
    kValues.m_uiCurrentProductionTypeModifier = pkCityBuildQueue->GetCurrentProductionTypeModifier();
    kValues.m_eCurrentProductionBuilding = pkCityBuildQueue->GetCurrentProductionBuilding();
    kValues.m_eCurrentProductionDistrict = pkCityBuildQueue->GetCurrentProductionDistrict();
    kValues.m_eCurrentProductionUnit = pkCityBuildQueue->GetCurrentProductionUnit();
    kValues.m_eCurrentProductionProject = pkCityBuildQueue->GetCurrentProductionProject();
    kValues.m_iCurrentProductionTurnsLeft = pkCityBuildQueue->GetTurnsLeft();
    kValues.m_iCurrentProductionPercentComplete = kValues.m_iCurrentProductionTurnsLeft < 0
        ? 100 : pkCityBuildQueue->GetPercentComplete(HashID(pkCityBuildQueue->GetCurrentProductionTypeHash()));

    const auto locations = pkCityBuildQueue->GetConstructionLocationListSize();
    kValues.m_aiConstructionLoc.resize(locations);
    pkCityBuildQueue->GetConstructionLocationList(kValues.m_aiConstructionLoc.data(), locations);

    const auto units = pkCityBuildQueue->GetUnitListSize();
    kValues.m_aiUnitProgress.resize(units);
    pkCityBuildQueue->GetUnitsProgress(kValues.m_aiUnitProgress.data(), units);
    kValues.m_aiUnitCost.resize(units);
    pkCityBuildQueue->GetUnitsCost(kValues.m_aiUnitCost.data(), units);
    kValues.m_aiUnitCorpsCost.resize(units);
    pkCityBuildQueue->GetUnitsCorpsCost(kValues.m_aiUnitCorpsCost.data(), units);
    kValues.m_aiUnitArmyCost.resize(units);
    pkCityBuildQueue->GetUnitsArmyCost(kValues.m_aiUnitArmyCost.data(), units);
    kValues.m_aiUnitResourceCost.resize(units);
    pkCityBuildQueue->GetUnitsResourceCost(kValues.m_aiUnitResourceCost.data(), units);
    kValues.m_aiUnitCorpsResourceCost.resize(units);
    pkCityBuildQueue->GetUnitsCorpsResourceCost(kValues.m_aiUnitCorpsResourceCost.data(), units);
    kValues.m_aiUnitArmyResourceCost.resize(units);
    pkCityBuildQueue->GetUnitsArmyResourceCost(kValues.m_aiUnitArmyResourceCost.data(), units);

    const auto buildings = pkCityBuildQueue->GetBuildingListSize();
    kValues.m_aiBuildingProgress.resize(buildings);
    pkCityBuildQueue->GetBuildingsProgress(kValues.m_aiBuildingProgress.data(), buildings);
    kValues.m_aiBuildingCost.resize(buildings);
    pkCityBuildQueue->GetBuildingsCost(kValues.m_aiBuildingCost.data(), buildings);

    const auto districts = pkCityBuildQueue->GetDistrictListSize();
    kValues.m_aiDistrictProgress.resize(districts);
    pkCityBuildQueue->GetDistrictsProgress(kValues.m_aiDistrictProgress.data(), districts);
    kValues.m_aiDistrictCost.resize(districts);
    pkCityBuildQueue->GetDistrictsCost(kValues.m_aiDistrictCost.data(), districts);

    const auto projects = pkCityBuildQueue->GetProjectListSize();
    kValues.m_aiProjectProgress.resize(projects);
    pkCityBuildQueue->GetProjectsProgress(kValues.m_aiProjectProgress.data(), projects);
    kValues.m_aiProjectCost.resize(projects);
    pkCityBuildQueue->GetProjectsCost(kValues.m_aiProjectCost.data(), projects);

    kValues.m_kQueue = pkCityBuildQueue->GetQueue();
}

// Linux XP2 RVA 0x270ad90
int BuildQueue::NumEntries(GameCore::HashID eProductionHash) const {
    if (!eProductionHash.IsHash()) return 0;
    if (const auto* item = Definitions::GetBuildingDefinitions().Find(static_cast<uint>(eProductionHash)))
        return NumEntries(static_cast<BuildingTypes>(item->GetCollectionIndex()));
    if (const auto* item = Definitions::GetUnitDefinitions().Find(static_cast<uint>(eProductionHash)))
        return NumEntries(static_cast<UnitTypes>(item->GetCollectionIndex()));
    if (const auto* item = Definitions::GetDistrictDefinitions().Find(static_cast<uint>(eProductionHash)))
        return NumEntries(static_cast<DistrictTypes>(item->GetCollectionIndex()));
    if (const auto* item = Definitions::GetProjectDefinitions().Find(static_cast<uint>(eProductionHash)))
        return NumEntries(static_cast<ProjectTypes>(item->GetCollectionIndex()));
    return 0;
}

} // namespace GameCore::Cache::City
