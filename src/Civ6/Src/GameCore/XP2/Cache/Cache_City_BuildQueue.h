#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { struct BuildQueueNode; }

namespace GameCore::Cache::City {

using BuildQueueNode = GameCore::City::BuildQueueNode;

} // namespace GameCore::Cache::City

namespace GameCore::City { class BuildQueueType; }

namespace GameCore::Cache::City {

using BuildQueueType = GameCore::City::BuildQueueType;

} // namespace GameCore::Cache::City

namespace Data { class TypedVariantMap; }
namespace GameCore::Cache::City { class Instance; }
namespace GameCore::Cache::CityBuildQueue::EventStream { class Entry; }
namespace GameCore::Cache::CityBuildQueue::EventStream { class Manager; }
namespace GameCore::City { class BuildQueue; }
namespace GameCore::City::Operations { struct Request; }
namespace GameCore { class HashID; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityBuildQueue_Reflection.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Cache::City {

class BuildQueue {
    friend class GameCore::Cache::CityBuildQueue::EventStream::Manager;
public:
    struct Values;
private:
    using BuildingTypeArray = ::Types::Vector<GameCore::BuildingTypes, ::Types::LinearAlloc::Default<1, 0> >;
    using ConstructionLocationArray = ::Types::Vector<short, ::Types::LinearAlloc::Default<1, 0> >;
    using ProductionProgressArray = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >;
    using ProductionCostArray = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >;
protected:
    GameCore::Cache::City::Instance * m_pkParent;
public:
    struct Values {
        int m_iProductionYield;
        uint32 m_uiCurrentProductionTypeHash;
        uint32 m_uiPreviousProductionTypeHash;
        uint m_uiCurrentProductionTypeModifier;
        GameCore::BuildingTypes m_eCurrentProductionBuilding;
        GameCore::DistrictTypes m_eCurrentProductionDistrict;
        GameCore::UnitTypes m_eCurrentProductionUnit;
        GameCore::ProjectTypes m_eCurrentProductionProject;
        int m_iCurrentProductionTurnsLeft;
        int m_iCurrentProductionPercentComplete;
        GameCore::CityBuildQueue::Reflection::Variants1 m_kVariants;
        GameCore::Cache::City::BuildQueue::ConstructionLocationArray m_aiConstructionLoc;
        GameCore::Cache::City::BuildQueue::ProductionProgressArray m_aiUnitProgress;
        GameCore::Cache::City::BuildQueue::ProductionProgressArray m_aiBuildingProgress;
        GameCore::Cache::City::BuildQueue::ProductionProgressArray m_aiDistrictProgress;
        GameCore::Cache::City::BuildQueue::ProductionProgressArray m_aiProjectProgress;
        GameCore::Cache::City::BuildQueue::ProductionCostArray m_aiUnitCost;
        GameCore::Cache::City::BuildQueue::ProductionCostArray m_aiUnitCorpsCost;
        GameCore::Cache::City::BuildQueue::ProductionCostArray m_aiUnitArmyCost;
        GameCore::Cache::City::BuildQueue::ProductionCostArray m_aiUnitResourceCost;
        GameCore::Cache::City::BuildQueue::ProductionCostArray m_aiUnitCorpsResourceCost;
        GameCore::Cache::City::BuildQueue::ProductionCostArray m_aiUnitArmyResourceCost;
        GameCore::Cache::City::BuildQueue::ProductionCostArray m_aiBuildingCost;
        GameCore::Cache::City::BuildQueue::ProductionCostArray m_aiDistrictCost;
        GameCore::Cache::City::BuildQueue::ProductionCostArray m_aiProjectCost;
        GameCore::Cache::City::BuildQueueType m_kQueue;
    };
protected:
    GameCore::Cache::City::BuildQueue::Values m_kValues;
public:
    // XP2 declaration 0x27096e0
    BuildQueue(GameCore::Cache::City::Instance * pkParent);
    // XP2 declaration 0x27096f0
    void Initialize(const GameCore::City::BuildQueue * pkCityBuildQueue, bool bInitailizeChildObjects);
    // XP2 declaration 0x2709700
    void Update(const GameCore::City::BuildQueue * pkCityBuildQueue, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2709de0
    void Update(const GameCore::Cache::CityBuildQueue::EventStream::Entry & kEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x2709e40
    GameCore::Cache::City::Instance * GetCity() const;
    // XP2 declaration 0x2709df0
    const GameCore::Cache::City::BuildQueueNode * GetAt(uint uiIndex) const;
    // XP2 declaration 0x2709e30
    uint GetSize() const;
    // XP2 declaration 0x2709e50
    int GetProductionYield() const;
    // XP2 declaration 0x270a110
    uint32 GetPreviousProductionTypeHash() const;
    // XP2 declaration 0x270a120
    uint32 GetCurrentProductionTypeHash() const;
    // XP2 declaration 0x270a190
    GameCore::BuildingTypes GetCurrentProductionBuilding() const;
    // XP2 declaration 0x270a200
    GameCore::DistrictTypes GetCurrentProductionDistrict() const;
    // XP2 declaration 0x270a270
    GameCore::UnitTypes GetCurrentProductionUnit() const;
    // XP2 declaration 0x270a2e0
    GameCore::ProjectTypes GetCurrentProductionProject() const;
    // XP2 declaration 0x270a350
    uint32 GetCurrentProductionTypeModifier() const;
    // XP2 declaration 0x270a360
    bool CanProduce(uint eProductionHash, bool bIsExclusionTest, const GameCore::PlotCoord & kLocation, ::Data::TypedVariantMap * pkResults) const;
    // XP2 declaration 0x270a400
    bool CanProduce(const GameCore::City::Operations::Request & kRequest, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x270a480
    bool CanProduce(uint eProductionHash, const ::Data::TypedVariantMap & kParameters, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x270a530
    bool CanProduce(uint eProductionHash, const ::Data::TypedVariantMap & kParameters, GameCore::City::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x270a600
    bool CanProduce(const ::Data::TypedVariantMap & kParameters, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x270a650
    bool CanProduce(const ::Data::TypedVariantMap & kParameters, GameCore::City::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x270a6c0
    int GetTurnsLeft() const;
    // XP2 declaration 0x270a730
    int GetTurnsLeft(GameCore::HashID eProductionHash) const;
    // XP2 declaration 0x270a810
    int GetTurnsLeft(GameCore::HashID eProductionHash, uint eTypeModifier) const;
    // XP2 declaration 0x270a900
    bool HasProductionProgress(GameCore::HashID eProductionHash) const;
    // XP2 declaration 0x270a9e0
    bool HasProductionProgress(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x270aa20
    bool HasProductionProgress(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x270aa00
    bool HasProductionProgress(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x270aa40
    bool HasProductionProgress(GameCore::ProjectTypes eProject) const;
    // XP2 declaration 0x270ab80
    bool HasBeenPlaced(GameCore::HashID eProductionHash) const;
    // XP2 declaration 0x270aa60
    bool HasBeenPlaced(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x270aaa0
    bool HasBeenPlaced(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x270af70
    int GetPercentComplete(GameCore::HashID eProductionHash) const;
    // XP2 declaration 0x270afe0
    int GetPercentComplete(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x270b050
    int GetPercentComplete(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x270b0c0
    int GetPercentComplete(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x270b130
    int GetPercentComplete(GameCore::ProjectTypes eProject) const;
    // XP2 declaration 0x270aae0
    int GetConstructionPlot(GameCore::HashID eProductionHash) const;
    // XP2 declaration 0x270b1a0
    int GetConstructionPlot(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x270b1e0
    int GetConstructionPlot(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x270aea0
    int GetNumConstructionsAtLocation(int iPlotIndex) const;
    // XP2 declaration 0x270aef0
    void GetConstructionsAtLocation(int iPlotIndex, GameCore::Cache::City::BuildQueue::BuildingTypeArray & kBuildings) const;
    // XP2 declaration 0x2709e60
    int GetProductionProgress(GameCore::HashID eProductionHash) const;
    // XP2 declaration 0x2709f40
    int GetUnitProgress(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2709f80
    int GetBuildingProgress(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2709f60
    int GetDistrictProgress(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2709fa0
    int GetProjectProgress(GameCore::ProjectTypes eProject) const;
    // XP2 declaration 0x2709fc0
    int GetUnitCost(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2709fe0
    int GetUnitCorpsCost(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x270a000
    int GetUnitArmyCost(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x270a020
    int GetUnitResourceCost(GameCore::UnitTypes eUnit, GameCore::MilitaryFormationTypes eMilitaryFormation) const;
    // XP2 declaration 0x270a070
    int GetUnitCorpsResourceCost(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x270a090
    int GetUnitArmyResourceCost(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x270a0b0
    int GetBuildingCost(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x270a0d0
    int GetDistrictCost(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x270a0f0
    int GetProjectCost(GameCore::ProjectTypes eProject) const;
    // XP2 declaration 0x270b210
    uint GetConstructionLocationListSize() const;
    // XP2 declaration 0x270b220
    uint GetConstructionLocationList(short * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x270b280
    uint GetUnitListSize() const;
    // XP2 declaration 0x270b290
    void GetUnitsProgress(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x270b2f0
    void GetUnitsCost(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x270b350
    void GetUnitsCorpsCost(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x270b3b0
    void GetUnitsArmyCost(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x270b410
    void GetUnitsResourceCost(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x270b470
    void GetUnitsCorpsResourceCost(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x270b4d0
    void GetUnitsArmyResourceCost(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x270b530
    uint GetBuildingListSize() const;
    // XP2 declaration 0x270b540
    void GetBuildingsProgress(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x270b5a0
    void GetBuildingsCost(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x270b600
    uint GetDistrictListSize() const;
    // XP2 declaration 0x270b610
    void GetDistrictsProgress(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x270b670
    void GetDistrictsCost(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x270b6d0
    uint GetProjectListSize() const;
    // XP2 declaration 0x270b6e0
    void GetProjectsProgress(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x270b740
    void GetProjectsCost(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x270ab90
    int NumEntries(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x270ac10
    int NumEntries(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x270ac90
    int NumEntries(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x270ad10
    int NumEntries(GameCore::ProjectTypes eProject) const;
    // XP2 declaration 0x270ad90
    int NumEntries(GameCore::HashID eProductionHash) const;
protected:
    // XP2 declaration 0x2709730
    static void Check(const GameCore::City::BuildQueue * pkCityBuildQueue, const GameCore::Cache::City::BuildQueue::Values & kValues);
    // XP2 declaration 0x2709a90
    static void Fill(const GameCore::City::BuildQueue * pkCityBuildQueue, GameCore::Cache::City::BuildQueue::Values & kValues);
};

} // namespace GameCore::Cache::City
