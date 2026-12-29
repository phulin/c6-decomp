#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityBuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityBuildQueue_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityBuildQueue.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityBuildQueue.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7a570
CityBuildQueue::CityBuildQueue(GameCore::City::BuildQueue * pkBuildQueue)
    : m_pkBuildQueue(pkBuildQueue), m_pkCacheBuildQueue(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7a5b0
CityBuildQueue::CityBuildQueue(const GameCore::Cache::City::BuildQueue * pkBuildQueue)
    : m_pkBuildQueue(nullptr), m_pkCacheBuildQueue(pkBuildQueue), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c7a660
void CityBuildQueue::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7a550
void CityBuildQueue::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c7a560
void * CityBuildQueue::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c7a600
void * CityBuildQueue::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICityBuildQueue1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICityBuildQueue1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7a8e0
int CityBuildQueue::GetProgress(GameCore::BuildingTypes eBuilding) const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetProgress(eBuilding) : m_pkCacheBuildQueue->GetBuildingProgress(eBuilding);
}

// Linux XP2 RVA 0x2c7aa00
bool CityBuildQueue::HasBeenPlaced(GameCore::BuildingTypes eBuilding) const {
    return m_pkBuildQueue ? m_pkBuildQueue->HasBeenPlaced(eBuilding) : m_pkCacheBuildQueue->HasBeenPlaced(eBuilding);
}

// Linux XP2 RVA 0x2c7a670
bool CityBuildQueue::CanProduce(GameCore::HashID eProductionHash, bool bIsExclusionTest, const GameCore::PlotCoord & kLocation, GameCore::City::Operations::ResultsType * pkResults) const {
    if (!m_pkBuildQueue) return m_pkCacheBuildQueue->CanProduce(eProductionHash, bIsExclusionTest, kLocation, pkResults);
    return m_pkBuildQueue->CanProduce(eProductionHash, bIsExclusionTest, kLocation, pkResults);
}

// Linux XP2 RVA 0x2c7a6e0
int CityBuildQueue::GetProductionYield() const {
    if (m_pkBuildQueue) return m_pkBuildQueue->GetProductionYield().AsInt();
    return m_pkCacheBuildQueue->GetProductionYield();
}

// Linux XP2 RVA 0x2c7a720
int CityBuildQueue::GetTurnsLeft() const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetTurnsLeft() : m_pkCacheBuildQueue->GetTurnsLeft();
}

// Linux XP2 RVA 0x2c7a740
int CityBuildQueue::GetTurnsLeft(GameCore::HashID eProductionHash) const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetTurnsLeft(eProductionHash, 0)
        : m_pkCacheBuildQueue->GetTurnsLeft(eProductionHash);
}

// Linux XP2 RVA 0x2c7a760
bool CityBuildQueue::HasProductionProgress(GameCore::HashID eProductionHash) const {
    return m_pkBuildQueue ? m_pkBuildQueue->HasProductionProgress(eProductionHash)
        : m_pkCacheBuildQueue->HasProductionProgress(eProductionHash);
}

// Linux XP2 RVA 0x2c7a9e0
bool CityBuildQueue::HasBeenPlaced(GameCore::HashID eProductionHash) const {
    return m_pkBuildQueue ? m_pkBuildQueue->HasBeenPlaced(eProductionHash)
        : m_pkCacheBuildQueue->HasBeenPlaced(eProductionHash);
}

// Linux XP2 RVA 0x2c7aa20
bool CityBuildQueue::HasBeenPlaced(GameCore::DistrictTypes eDistrict) const {
    return m_pkBuildQueue ? m_pkBuildQueue->HasBeenPlaced(eDistrict)
        : m_pkCacheBuildQueue->HasBeenPlaced(eDistrict);
}

// Linux XP2 RVA 0x2c7aa40
int CityBuildQueue::GetConstructionPlot(GameCore::HashID eProductionHash) const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetConstructionPlot(eProductionHash)
        : m_pkCacheBuildQueue->GetConstructionPlot(eProductionHash);
}

// Linux XP2 RVA 0x2c7aa60
int CityBuildQueue::GetConstructionPlot(GameCore::BuildingTypes eBuilding) const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetConstructionPlot(eBuilding)
        : m_pkCacheBuildQueue->GetConstructionPlot(eBuilding);
}

// Linux XP2 RVA 0x2c7aa80
int CityBuildQueue::GetConstructionPlot(GameCore::DistrictTypes eDistrict) const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetConstructionPlot(eDistrict)
        : m_pkCacheBuildQueue->GetConstructionPlot(eDistrict);
}

// Linux XP2 RVA 0x2c7a780
bool CityBuildQueue::HasProductionProgress(GameCore::UnitTypes eUnit) const {
    return m_pkBuildQueue ? m_pkBuildQueue->HasProductionProgress(eUnit)
        : m_pkCacheBuildQueue->HasProductionProgress(eUnit);
}

// Linux XP2 RVA 0x2c7a7a0
bool CityBuildQueue::HasProductionProgress(GameCore::BuildingTypes eBuilding) const {
    return m_pkBuildQueue ? m_pkBuildQueue->HasProductionProgress(eBuilding)
        : m_pkCacheBuildQueue->HasProductionProgress(eBuilding);
}

// Linux XP2 RVA 0x2c7a7c0
bool CityBuildQueue::HasProductionProgress(GameCore::DistrictTypes eDistrict) const {
    return m_pkBuildQueue ? m_pkBuildQueue->HasProductionProgress(eDistrict)
        : m_pkCacheBuildQueue->HasProductionProgress(eDistrict);
}

// Linux XP2 RVA 0x2c7a7e0
bool CityBuildQueue::HasProductionProgress(GameCore::ProjectTypes eProject) const {
    return m_pkBuildQueue ? m_pkBuildQueue->HasProductionProgress(eProject)
        : m_pkCacheBuildQueue->HasProductionProgress(eProject);
}

// Linux XP2 RVA 0x2c7a800
int CityBuildQueue::GetPercentComplete(GameCore::HashID eProductionHash) const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetPercentComplete(eProductionHash)
        : m_pkCacheBuildQueue->GetPercentComplete(eProductionHash);
}

// Linux XP2 RVA 0x2c7a820
int CityBuildQueue::GetPercentComplete(GameCore::UnitTypes eUnit) const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetPercentComplete(eUnit)
        : m_pkCacheBuildQueue->GetPercentComplete(eUnit);
}

// Linux XP2 RVA 0x2c7a840
int CityBuildQueue::GetPercentComplete(GameCore::BuildingTypes eBuilding) const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetPercentComplete(eBuilding)
        : m_pkCacheBuildQueue->GetPercentComplete(eBuilding);
}

// Linux XP2 RVA 0x2c7a860
int CityBuildQueue::GetPercentComplete(GameCore::DistrictTypes eDistrict) const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetPercentComplete(eDistrict)
        : m_pkCacheBuildQueue->GetPercentComplete(eDistrict);
}

// Linux XP2 RVA 0x2c7a880
int CityBuildQueue::GetPercentComplete(GameCore::ProjectTypes eProject) const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetPercentComplete(eProject)
        : m_pkCacheBuildQueue->GetPercentComplete(eProject);
}

// Linux XP2 RVA 0x2c7a8a0
int CityBuildQueue::GetProgress(GameCore::HashID eProductionHash) const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetProgress(eProductionHash)
        : m_pkCacheBuildQueue->GetProductionProgress(eProductionHash);
}

// Linux XP2 RVA 0x2c7a8c0
int CityBuildQueue::GetProgress(GameCore::UnitTypes eUnit) const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetProgress(eUnit) : m_pkCacheBuildQueue->GetUnitProgress(eUnit);
}

// Linux XP2 RVA 0x2c7a900
int CityBuildQueue::GetProgress(GameCore::DistrictTypes eDistrict) const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetProgress(eDistrict)
        : m_pkCacheBuildQueue->GetDistrictProgress(eDistrict);
}

// Linux XP2 RVA 0x2c7a920
int CityBuildQueue::GetProgress(GameCore::ProjectTypes eProject) const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetProgress(eProject)
        : m_pkCacheBuildQueue->GetProjectProgress(eProject);
}

// Linux XP2 RVA 0x2c7a940
unsigned int CityBuildQueue::GetCurrentProductionTypeHash() const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetCurrentProductionTypeHash()
        : m_pkCacheBuildQueue->GetCurrentProductionTypeHash();
}

// Linux XP2 RVA 0x2c7a960
GameCore::BuildingTypes CityBuildQueue::GetCurrentProductionBuilding() const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetCurrentProductionBuilding()
        : m_pkCacheBuildQueue->GetCurrentProductionBuilding();
}

// Linux XP2 RVA 0x2c7a980
GameCore::DistrictTypes CityBuildQueue::GetCurrentProductionDistrict() const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetCurrentProductionDistrict()
        : m_pkCacheBuildQueue->GetCurrentProductionDistrict();
}

// Linux XP2 RVA 0x2c7a9a0
GameCore::UnitTypes CityBuildQueue::GetCurrentProductionUnit() const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetCurrentProductionUnit()
        : m_pkCacheBuildQueue->GetCurrentProductionUnit();
}

// Linux XP2 RVA 0x2c7a9c0
GameCore::ProjectTypes CityBuildQueue::GetCurrentProductionProject() const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetCurrentProductionProject()
        : m_pkCacheBuildQueue->GetCurrentProductionProject();
}

// Linux XP2 RVA 0x2c7aac0
unsigned int CityBuildQueue::GetConstructionLocationListSize() const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetConstructionLocationListSize()
        : m_pkCacheBuildQueue->GetConstructionLocationListSize();
}

// Linux XP2 RVA 0x2c7aae0
unsigned int CityBuildQueue::GetConstructionLocationList(short * pkBuffer, unsigned int uiBufferSize) const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetConstructionLocationList(pkBuffer, uiBufferSize)
        : m_pkCacheBuildQueue->GetConstructionLocationList(pkBuffer, uiBufferSize);
}

// Linux XP2 RVA 0x2c7ab00
unsigned int CityBuildQueue::GetUnitListSize() const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetUnitListSize() : m_pkCacheBuildQueue->GetUnitListSize();
}

// Linux XP2 RVA 0x2c7ab20
void CityBuildQueue::GetUnitsProgress(int * pkBuffer, unsigned int uiBufferSize) const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetUnitsProgress(pkBuffer, uiBufferSize)
        : m_pkCacheBuildQueue->GetUnitsProgress(pkBuffer, uiBufferSize);
}

// Linux XP2 RVA 0x2c7ab40
void CityBuildQueue::GetUnitsCost(int * pkBuffer, unsigned int uiBufferSize) const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetUnitsCost(pkBuffer, uiBufferSize)
        : m_pkCacheBuildQueue->GetUnitsCost(pkBuffer, uiBufferSize);
}

// Linux XP2 RVA 0x2c7ab60
unsigned int CityBuildQueue::GetBuildingListSize() const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetBuildingListSize()
        : m_pkCacheBuildQueue->GetBuildingListSize();
}

// Linux XP2 RVA 0x2c7ab80
void CityBuildQueue::GetBuildingsProgress(int * pkBuffer, unsigned int uiBufferSize) const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetBuildingsProgress(pkBuffer, uiBufferSize)
        : m_pkCacheBuildQueue->GetBuildingsProgress(pkBuffer, uiBufferSize);
}

// Linux XP2 RVA 0x2c7aba0
void CityBuildQueue::GetBuildingsCost(int * pkBuffer, unsigned int uiBufferSize) const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetBuildingsCost(pkBuffer, uiBufferSize)
        : m_pkCacheBuildQueue->GetBuildingsCost(pkBuffer, uiBufferSize);
}

// Linux XP2 RVA 0x2c7abc0
unsigned int CityBuildQueue::GetDistrictListSize() const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetDistrictListSize()
        : m_pkCacheBuildQueue->GetDistrictListSize();
}

// Linux XP2 RVA 0x2c7abe0
void CityBuildQueue::GetDistrictsProgress(int * pkBuffer, unsigned int uiBufferSize) const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetDistrictsProgress(pkBuffer, uiBufferSize)
        : m_pkCacheBuildQueue->GetDistrictsProgress(pkBuffer, uiBufferSize);
}

// Linux XP2 RVA 0x2c7ac00
void CityBuildQueue::GetDistrictsCost(int * pkBuffer, unsigned int uiBufferSize) const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetDistrictsCost(pkBuffer, uiBufferSize)
        : m_pkCacheBuildQueue->GetDistrictsCost(pkBuffer, uiBufferSize);
}

// Linux XP2 RVA 0x2c7ac20
unsigned int CityBuildQueue::GetProjectListSize() const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetProjectListSize() : m_pkCacheBuildQueue->GetProjectListSize();
}

// Linux XP2 RVA 0x2c7ac40
void CityBuildQueue::GetProjectsProgress(int * pkBuffer, unsigned int uiBufferSize) const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetProjectsProgress(pkBuffer, uiBufferSize)
        : m_pkCacheBuildQueue->GetProjectsProgress(pkBuffer, uiBufferSize);
}

// Linux XP2 RVA 0x2c7ac60
void CityBuildQueue::GetProjectsCost(int * pkBuffer, unsigned int uiBufferSize) const {
    return m_pkBuildQueue ? m_pkBuildQueue->GetProjectsCost(pkBuffer, uiBufferSize)
        : m_pkCacheBuildQueue->GetProjectsCost(pkBuffer, uiBufferSize);
}

} // namespace GameCore::Exports
