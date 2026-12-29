#pragma once

#include <memory>
#include <string>
#include <EASTL/vector.h>

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::City {

using ProductionKind = GameCore::DefinitionTypes::TypeHash;

} // namespace GameCore::City

class AutoVariableString;
namespace Data { class TypedVariantMap; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

namespace GameCore::City {

struct BuildQueueNode : public GameCore::City::Operations::Build::ClassParameters {
    GameCore::OrderTypes eDirective;
    int iFlags;
    // XP2 declaration 0x285ed00
    BuildQueueNode();
    // XP2 declaration 0x28606e0
    GameCore::OrderTypes GetOrderType() const;
    void SetOrderType(GameCore::OrderTypes);
    // XP2 declaration 0x284d180
    virtual bool Read(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x284d190
    virtual bool Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x284d1a0
    virtual bool Read(const ::Data::TypedVariantMap & kParameters);
    // XP2 declaration 0x284d200
    virtual bool Write(::Data::TypedVariantMap & kParameters) const;
    // XP2 declaration 0x284d210
    virtual AutoVariableString toString() const;
};

} // namespace GameCore::City

class AutoVariableString;

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

namespace GameCore::City {

class BuildQueueType : public GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8> {
public:
    // XP2 declaration 0x28607e0
    AutoVariableString toString() const;
};

} // namespace GameCore::City

class AutoVariableString;

namespace GameCore::City {

class DistrictBuildingProductionModifier {
public:
    GameCore::DistrictTypes m_eDistrict;
    int m_iModifier;
    AutoVariableString toString() const;
};

} // namespace GameCore::City

namespace GameCore::City { class DistrictBuildingProductionModifier; }

namespace GameCore::City {

using DistrictBuildingProductionModifierList = eastl::vector<GameCore::City::DistrictBuildingProductionModifier, eastl::allocator>;

} // namespace GameCore::City

class AutoVariableString;

namespace GameCore::City {

struct FeatureOverride {
    GameCore::DistrictTypes eDistrict;
    GameCore::FeatureTypes eFeature;
    // XP2 declaration 0x2860840
    AutoVariableString toString() const;
};

} // namespace GameCore::City

namespace GameCore::City { struct FeatureOverride; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::City {

using FeatureOverrideList = ::Types::Vector<GameCore::City::FeatureOverride, ::Types::LinearAlloc::Default<1, 0> >;

using BuildingTypeArray = ::Types::Vector<GameCore::BuildingTypes, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::City

namespace GameCore::Interfaces { class ICityBuildQueue1; }

namespace GameCore::City {

using IBuildQueuePtr = std::unique_ptr<const GameCore::Interfaces::ICityBuildQueue1, std::default_delete<const GameCore::Interfaces::ICityBuildQueue1> >;

} // namespace GameCore::City

class AutoVariableString;
namespace GameCore::Cache::City { class BuildQueue; }
namespace GameCore::City { struct BuildQueueNode; }
namespace GameCore::City { class Instance; }
namespace GameCore::City::Operations { struct Operation; }
namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class Project; }
namespace GameCore::District { class Instance; }
namespace GameCore::Exports { class CityBuildQueue; }
namespace GameCore { class HashID; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Requirements { struct Results; }
namespace GameCore::Rules::Cities { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::City { class BuildQueue; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::City::BuildQueue &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::City::BuildQueue &);
}

namespace GameCore::City {

class BuildQueue : private GameCore::City::BuildQueueType {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::City::BuildQueue &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::City::BuildQueue &);
    friend class GameCore::Exports::CityBuildQueue;
    friend class GameCore::Rules::Cities::Instance;
    friend class GameCore::Cache::City::BuildQueue;
    struct ProgressUpdateParameters;
    struct BuildProgressStatus;
    using PlotIndexVector = ::Types::Vector<short, ::Types::LinearAlloc::Default<1, 0> >;
public:
    static const uint CITY_BUILD_QUEUE_LOG = 0;
private:
    struct ProgressUpdateParameters {
        GameCore::FixedPoint xProgress;
        GameCore::FixedPoint xCurrentProgress;
        GameCore::FixedPoint xTotalBonuses;
        ::String::Basic itemBeingBuilt;
        // XP2 declaration 0x285f560
        ProgressUpdateParameters();
    };
    struct BuildProgressStatus {
        int iRequiredProgress;
        GameCore::FixedPoint xCurrentProgress;
        bool bIsComplete;
        // XP2 declaration 0x285f5a0
        BuildProgressStatus();
    };
protected:
    GameCore::ParentPtr<GameCore::City::Instance> m_pCity;
    GameCore::YieldTypes m_eYield;
    GameCore::FixedPoint m_xProductionOverflow;
    GameCore::FixedPoint m_xProductionSalvage;
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > m_abFeaturesValidWonders;
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > m_axBuildingProgress;
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > m_axUnitProgress;
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > m_axDistrictProgress;
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > m_axProjectProgress;
    GameCore::City::BuildQueue::PlotIndexVector m_aiZoningPlot;
    GameCore::City::BuildQueue::PlotIndexVector m_aiConstructionPlot;
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > m_axBuildingProductionMultiplier;
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > m_axUnitProductionMultiplier;
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > m_axDistrictProductionMultiplier;
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > m_axProjectProductionMultiplier;
    GameCore::FixedPoint m_xWonderProductionMultiplier;
    GameCore::FixedPoint m_xRiverWonderProductionMultiplier;
    GameCore::FixedPoint m_xRiverDistrictProductionMultiplier;
    GameCore::FixedPoint m_xBuildingProductionModifier;
    GameCore::FixedPoint m_xBuildingNonWonderProductionModifier;
    GameCore::FixedPoint m_xCityUnitProductionModifier;
    GameCore::FixedPoint m_xDistrictProductionModifier;
    GameCore::FixedPoint m_xAdjacentCityRiverBuildingProductionMultiplier;
    GameCore::FixedPoint m_xAdjacentCityRiverDistrictProductionMultiplier;
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > m_axDistrictAdjacentNaturalWonderProductionModifier;
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > m_axWonderAdjacentNaturalWonderProductionModifier;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_aiExtraUnitCopy;
    GameCore::City::FeatureOverrideList m_aFeatureOverrides;
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > m_axCorpsArmyDiscount;
    uint m_uiPreviousProductionTypeHash;
    bool m_bRequiresFrontCheck;
    bool m_bIgnoreStrategicResourceRequirements;
    GameCore::FixedPoint m_xStrategicResourceRequirementModifier;
    GameCore::City::DistrictBuildingProductionModifierList m_aDistrictBuildingProductionModifiers;
public:
    // XP2 declaration 0x284d2a0
    BuildQueue();
    // XP2 declaration 0x284d620
    ~BuildQueue();
    // XP2 declaration 0x284d8a0
    void Initialize(GameCore::City::Instance * pCity, GameCore::YieldTypes eYield);
    // XP2 declaration 0x284cc90
    void Reset();
    // XP2 declaration 0x284d8f0
    GameCore::City::BuildQueue & operator=(GameCore::City::BuildQueue && rhs);
    // XP2 declaration 0x285f510
    GameCore::City::Instance & EditCity();
    // XP2 declaration 0x285f450
    const GameCore::City::Instance & GetCity() const;
    // XP2 declaration 0x285fe90
    bool IsEmpty();
    // XP2 declaration 0x1fe2420
    const bool IsEmpty() const;
    // XP2 declaration 0x284db60
    void PopFront();
    // XP2 declaration 0x284dd50
    void PushFront(const GameCore::City::Operations::Operation & kNode);
    // XP2 declaration 0x284de20
    void Clear();
    // XP2 declaration 0x1fe5090
    const GameCore::City::BuildQueueNode * Front() const;
    // XP2 declaration 0x1fe48a0
    const GameCore::City::BuildQueueNode * Front();
    // XP2 declaration 0x285e980
    const GameCore::City::BuildQueueNode * GetAt(uint uiIndex) const;
    // XP2 declaration 0x285e970
    uint GetSize() const;
    // XP2 declaration 0x284de90
    void DoFoundCity();
    // XP2 declaration 0x284dea0
    void DoBuilds();
    // XP2 declaration 0x285e1b0
    void DoTurnActivate();
    // XP2 declaration 0x285e1f0
    void DoTurnDeactivate();
    // XP2 declaration 0x284e030
    void AddProgress(GameCore::FixedPoint xProgress, GameCore::FixedPoint xMaxOverflowProgress, bool bKeepOverflow);
    // XP2 declaration 0x284e390
    void AddProgress(GameCore::FixedPoint xProgress);
    // XP2 declaration 0x2850f40
    void AddSalvageProgress(GameCore::FixedPoint xSalvageProgress);
    // XP2 declaration 0x2850fc0
    void ClearOverflow();
    // XP2 declaration 0x2850fd0
    void FinishProgress();
    // XP2 declaration 0x2854780
    GameCore::FixedPoint GetProductionYield() const;
    // XP2 declaration 0x28547b0
    GameCore::FixedPoint GetProductionYield(GameCore::City::ProductionKind eProductionKind) const;
    // XP2 declaration 0x28547f0
    void SetBuildingPercentComplete(GameCore::BuildingTypes eBuilding, int iPercent);
    // XP2 declaration 0x2854a60
    void SetDistrictPercentComplete(GameCore::DistrictTypes eDistrict, int iPercent);
    // XP2 declaration 0x2854b20
    uint GetPreviousProductionTypeHash() const;
    // XP2 declaration 0x2854b30
    uint GetCurrentProductionTypeHash() const;
    // XP2 declaration 0x284e3e0
    GameCore::BuildingTypes GetCurrentProductionBuilding() const;
    // XP2 declaration 0x2854ca0
    GameCore::DistrictTypes GetCurrentProductionDistrict() const;
    // XP2 declaration 0x2854cd0
    GameCore::UnitTypes GetCurrentProductionUnit() const;
    // XP2 declaration 0x2854d00
    GameCore::ProjectTypes GetCurrentProductionProject() const;
    // XP2 declaration 0x2854d30
    uint GetCurrentProductionTypeModifier() const;
    // XP2 declaration 0x284dff0
    GameCore::City::ProductionKind GetCurrentProductionKind() const;
    // XP2 declaration 0x2854d60
    int GetTurnsLeft() const;
    // XP2 declaration 0x2854e80
    int GetTurnsLeft(GameCore::UnitTypes eUnit, GameCore::MilitaryFormationTypes eMilitaryFormation, GameCore::FixedPoint extraProductionModifier) const;
    // XP2 declaration 0x2854f50
    int GetTurnsLeft(GameCore::BuildingTypes eBuilding, GameCore::FixedPoint extraProductionModifier, GameCore::FeatureTypes eFeatureToRemove, GameCore::ResourceTypes eResourceToHarvest) const;
    // XP2 declaration 0x2855160
    int GetTurnsLeft(GameCore::DistrictTypes eDistrict, GameCore::FeatureTypes eFeatureToRemove, GameCore::ResourceTypes eResourceToHarvest, GameCore::FixedPoint extraProductionModifier, const GameCore::Map::Plot::Instance * forcePlot) const;
    // XP2 declaration 0x28552f0
    int GetTurnsLeft(GameCore::ProjectTypes eProject, GameCore::FixedPoint extraProductionModifier) const;
    // XP2 declaration 0x285dc00
    int GetTurnsLeft(GameCore::HashID eProductionHash, uint eTypeModifier) const;
    // XP2 declaration 0x28553d0
    int GetUnitProductionCost(GameCore::UnitTypes eUnit, GameCore::MilitaryFormationTypes eMilitaryFormation) const;
    // XP2 declaration 0x28557c0
    int GetUnitCorpsProductionCost(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2855860
    int GetUnitArmyProductionCost(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x28524c0
    int GetUnitResourceCost(GameCore::UnitTypes eUnit, GameCore::MilitaryFormationTypes eMilitaryFormation) const;
    // XP2 declaration 0x2854870
    int GetBuildingProductionCost(GameCore::BuildingTypes eBuilding, GameCore::FeatureTypes eFeatureToRemove, GameCore::ResourceTypes eResourceToHarvest) const;
    // XP2 declaration 0x2855510
    int GetDistrictProductionCost(GameCore::DistrictTypes eDistrict, GameCore::FeatureTypes eFeatureToRemove, GameCore::ResourceTypes eResourceToHarvest) const;
    // XP2 declaration 0x2855620
    int GetProjectProductionCost(GameCore::ProjectTypes eProject) const;
    // XP2 declaration 0x285c210
    bool IsBuildingQueued(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2852450
    GameCore::FixedPoint GetUnitProductionMultiplier(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x285f600
    GameCore::FixedPoint GetBuildingProductionMultiplier(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x289c2d0
    GameCore::FixedPoint GetBuildingProductionModifier() const;
    // XP2 declaration 0x285f5e0
    GameCore::FixedPoint GetBuildingNonWonderProductionModifier() const;
    // XP2 declaration 0x285f640
    GameCore::FixedPoint GetDistrictProductionMultiplier(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x289c2a0
    GameCore::FixedPoint GetDistrictProductionModifier() const;
    GameCore::FixedPoint GetDistrictAdjacentNaturalWonderProductionModifier(GameCore::FeatureTypes) const;
    // XP2 declaration 0x2854680
    GameCore::FixedPoint GetProjectProductionMultiplier(GameCore::ProjectTypes eProject) const;
    GameCore::FixedPoint GetCityUnitProductionMultiplier(GameCore::UnitTypes) const;
    // XP2 declaration 0x289c270
    GameCore::FixedPoint GetCityUnitProductionModifier() const;
    GameCore::FixedPoint GetRiverDistrictProductionMultiplier() const;
    GameCore::FixedPoint GetWonderProductionMultiplier() const;
    GameCore::FixedPoint GetRiverWonderProductionMultiplier() const;
    GameCore::FixedPoint GetWonderAdjacentNaturalWonderProductionModifier(GameCore::FeatureTypes) const;
    // XP2 declaration 0x285f880
    GameCore::FixedPoint GetAdjacentCityRiverBuildingProductionMultiplier() const;
    // XP2 declaration 0x285f940
    GameCore::FixedPoint GetAdjacentCityRiverDistrictProductionMultiplier() const;
    // XP2 declaration 0x28527b0
    GameCore::FixedPoint GetAdjacentCityRiverBuildingProductionMultiplierCalclulated(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2853480
    GameCore::FixedPoint GetAdjacentCityRiverDistrictProductionMultiplierCalculated(GameCore::DistrictTypes eDistrict, const GameCore::Map::Plot::Instance * forcePlot) const;
    // XP2 declaration 0x28528c0
    GameCore::FixedPoint GetTotalDistrictBuildingModifier(GameCore::DistrictTypes eDistrictType) const;
    // XP2 declaration 0x2855980
    void AddDistrictBuildingModifier(GameCore::DistrictTypes eDistrictType, int iModifier);
    // XP2 declaration 0x28559a0
    void RemoveDistrictBuildingModifier(GameCore::DistrictTypes eDistrictType, int iModifier);
    // XP2 declaration 0x2855a10
    int GetPercentComplete(GameCore::HashID eProductionHash) const;
    // XP2 declaration 0x2855b20
    int GetPercentComplete(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2853260
    int GetPercentComplete(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x28535a0
    int GetPercentComplete(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2854730
    int GetPercentComplete(GameCore::ProjectTypes eProject) const;
    // XP2 declaration 0x2855b80
    int GetProgress(GameCore::HashID eProductionHash) const;
    // XP2 declaration 0x2855c90
    int GetProgress(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2855c70
    int GetProgress(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2855cb0
    int GetProgress(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2855cd0
    int GetProgress(GameCore::ProjectTypes eProject) const;
    // XP2 declaration 0x284f760
    GameCore::FixedPoint GetCurrentBuildProgress() const;
    // XP2 declaration 0x284f800
    int GetCurrentBuildProgressRequired() const;
    // XP2 declaration 0x2855cf0
    bool IsValidDomainForUnit(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2851040
    bool CanTrain(GameCore::UnitTypes eUnit, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults, GameCore::MilitaryFormationTypes eMilitaryFormation, bool ignorePrereqs, bool ignoreResourceRequirements) const;
    // XP2 declaration 0x2855d50
    GameCore::MilitaryFormationTypes GetBestFormationFor(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x284e410
    bool CanConstruct(GameCore::BuildingTypes eBuilding, GameCore::Requirements::Results & kResults, bool bIgnoreTechPrereq, bool bIgnoreCivicPrereq, bool bIgnoreBuildingPrereq, bool bAllowUniqueOverride, bool bIgnoreResourceRequirements) const;
    // XP2 declaration 0x2855e60
    bool CanConstruct(GameCore::BuildingTypes eBuilding, bool bIsExclusionTest, const GameCore::PlotCoord & kLocation, GameCore::City::Operations::ResultsType * pkResults, bool bIgnoreTechPrereq, bool bIgnoreCivicPrereq, bool bIgnoreBuildingPrereq, bool bAllowUniqueOverride, bool bIgnoreResourceRequirements) const;
    // XP2 declaration 0x2857170
    bool CanZone(GameCore::DistrictTypes eDistrict, const GameCore::PlotCoord & kLocation, GameCore::Requirements::Results & kResults, bool bIgnoreTechPrereq, bool bIgnoreCivicPrereq, bool bIgnoreLocValidation) const;
    // XP2 declaration 0x28577e0
    bool CanZone(GameCore::DistrictTypes eDistrict, bool bIsExclusionTest, const GameCore::PlotCoord & kLocation, GameCore::City::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2853600
    bool CanAdvance(GameCore::ProjectTypes eProject, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults, bool ignoreResourceRequirements) const;
    // XP2 declaration 0x285d8a0
    bool CanProduce(GameCore::HashID eProductionHash, bool bIsExclusionTest, const GameCore::PlotCoord & kLocation, GameCore::City::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x285dae0
    bool CanProduce(const GameCore::City::Operations::Request & kRequest, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2858620
    bool HasProductionProgress(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2855db0
    bool HasProductionProgress(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2858670
    bool HasProductionProgress(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x28586c0
    bool HasProductionProgress(GameCore::ProjectTypes eProject) const;
    // XP2 declaration 0x285dd60
    bool HasProductionProgress(GameCore::HashID eProductionHash) const;
    // XP2 declaration 0x28570f0
    bool HasBeenPlaced(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2857740
    bool HasBeenPlaced(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x285df80
    bool HasBeenPlaced(GameCore::HashID eProductionHash) const;
    // XP2 declaration 0x285a4b0
    int NumEntries(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x285a530
    int NumEntries(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x285a5b0
    int NumEntries(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x285a630
    int NumEntries(GameCore::ProjectTypes eProject) const;
    // XP2 declaration 0x285a6b0
    int NumEntries(GameCore::HashID eProductionHash) const;
    // XP2 declaration 0x28525e0
    bool Add(const GameCore::City::Operations::Request & kRequest);
    // XP2 declaration 0x285a7c0
    bool Add(const GameCore::City::Operations::Operation & kNode, GameCore::City::Operations::Request::InsertMode eMode, int iDestinationLocation, int iSourceLocation);
    // XP2 declaration 0x285aad0
    void Remove(GameCore::City::Operations::Request::InsertMode eMode, int iRemoveLocation);
    // XP2 declaration 0x284d880
    void RemoveAll();
    // XP2 declaration 0x284f6e0
    void CheckProduction();
    // XP2 declaration 0x285a170
    void CheckActiveProduction();
    // XP2 declaration 0x2855900
    int GetConstructionPlot(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2858710
    void SetConstructionPlot(GameCore::BuildingTypes eBuilding, int plotID);
    // XP2 declaration 0x28525f0
    bool IsConstructionPlotRiver(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2852660
    GameCore::FixedPoint IsConstructionPlotValidAdjacentNaturalWonder(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x285e000
    int GetConstructionPlot(GameCore::HashID eProductionHash) const;
    // XP2 declaration 0x285b610
    int GetConstructionPlot(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x285e0a0
    void GetConstructionsAtLocation(int iPlotIndex, GameCore::City::BuildingTypeArray & kConstructions) const;
    // XP2 declaration 0x285e120
    GameCore::DistrictTypes GetDistrictZonedAtLocation(int iPlotIndex) const;
    // XP2 declaration 0x2855940
    int GetZoningPlot(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x28587e0
    void SetZoningPlot(GameCore::DistrictTypes eDistrict, int plotID);
    // XP2 declaration 0x28532c0
    bool IsZoningPlotRiver(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2853330
    GameCore::FixedPoint IsZoningPlotValidAdjacentNaturalWonder(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x285cd30
    GameCore::DistrictTypes GetRequiredDistrict(GameCore::BuildingTypes eBuildingType);
    // XP2 declaration 0x241f940
    void ChangeProductionModifier(GameCore::BuildingTypes eBuilding, int iDelta);
    // XP2 declaration 0x241ff60
    void ChangeProductionModifier(GameCore::UnitTypes eUnit, int iDelta);
    // XP2 declaration 0x241fa20
    void ChangeProductionModifier(GameCore::DistrictTypes eDistrict, int iDelta);
    // XP2 declaration 0x241fa80
    void ChangeProductionModifier(GameCore::ProjectTypes eProject, int iDelta);
    // XP2 declaration 0x24232e0
    void ChangeWonderProductionModifier(int iDelta);
    // XP2 declaration 0x242d020
    void ChangeWonderAdjacentNaturalWonderProductionModifier(int iDelta, GameCore::FeatureTypes eFeature);
    // XP2 declaration 0x2422360
    void ChangeRiverWonderProductionModifier(int iDelta);
    // XP2 declaration 0x2422310
    void ChangeRiverDistrictProductionModifier(int iDelta);
    // XP2 declaration 0x2428300
    void ChangeBuildingProductionModifier(int iDelta);
    // XP2 declaration 0x2428340
    void ChangeBuildingNonWonderProductionModifier(int iDelta);
    // XP2 declaration 0x24283a0
    void ChangeCityUnitProductionModifier(int iDelta);
    // XP2 declaration 0x241f9d0
    void ChangeDistrictProductionModifier(int iDelta);
    // XP2 declaration 0x242b630
    void ChangeDistrictAdjacentNaturalWonderProductionModifier(int iDelta, GameCore::FeatureTypes eFeature);
    // XP2 declaration 0x242ad80
    void ChangeAdjacentCityRiverBuildingProductionModifier(int iDelta);
    // XP2 declaration 0x242add0
    void ChangeAdjacentCityRiverDistrictProductionModifier(int iDelta);
    // XP2 declaration 0x285fb30
    GameCore::FixedPoint GetCorpsArmiesProductionDiscount(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2420040
    void ChangeCorpsArmiesProductionDiscount(GameCore::UnitTypes eUnit, int iDelta);
    // XP2 declaration 0x285c160
    void SetModifierValidFeatureDistricts(GameCore::DistrictTypes eNewDistrict, GameCore::FeatureTypes eNewFeature);
    // XP2 declaration 0x285c180
    GameCore::City::FeatureOverrideList GetModifierValidFeatureDistricts() const;
    // XP2 declaration 0x2857780
    bool GetValidFeatureForDistrict(GameCore::DistrictTypes eValidDistrict, GameCore::FeatureTypes eValidFeature) const;
    // XP2 declaration 0x285c1a0
    void RemoveModifierValidFeatureDistricts(GameCore::DistrictTypes eNewDistrict, GameCore::FeatureTypes eNewFeature);
    // XP2 declaration 0x2423210
    void SetModifierValidFeatureWonders(GameCore::FeatureTypes eFeature, bool valid);
    // XP2 declaration 0x2857130
    bool GetValidFeatureForWonder(GameCore::FeatureTypes eFeature) const;
    // XP2 declaration 0x2428600
    void SetIgnoreStrategicResourceRequirements(bool bIgnore);
    // XP2 declaration 0x2705c70
    const bool CanIgnoreStrategicResourceRequirements() const;
    // XP2 declaration 0x242b4a0
    void ChangeStrategicResourceRequirementModifier(int iDelta);
    const GameCore::FixedPoint GetStrategicResourceRequirementModifier();
    // XP2 declaration 0x285bea0
    bool CreateBuilding(GameCore::BuildingTypes eBuildingType, const GameCore::PlotCoord & kLocation, int iProgressPercentage, bool bAllowUniqueOverride, bool bRefundExistingProduction);
    // XP2 declaration 0x285c800
    bool CreateDistrict(GameCore::DistrictTypes eDistrictType, const GameCore::PlotCoord & kLocation, int iProgressPercentage);
    // XP2 declaration 0x285cc30
    bool RemoveDistrict(GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x285c270
    bool RemoveBuilding(GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x285c460
    bool RemoveProject(GameCore::ProjectTypes eProject);
    // XP2 declaration 0x285ce10
    void RestoreVisualState();
    // XP2 declaration 0x285ce20
    void RestoreVisibility();
    // XP2 declaration 0x285cd70
    int OnDistrictPillagedStateChanged(GameCore::District::Instance * pkDistrict);
    // XP2 declaration 0x285ccc0
    void OnDistrictRemoved(GameCore::District::Instance * pkDistrict);
    // XP2 declaration 0x28588b0
    void ChangeExtraUnitCopy(GameCore::UnitTypes eUnit, int iChange);
    // XP2 declaration 0x28588f0
    void ChangeExtraUnitCopyTag(std::string sTag, int iChange);
    // XP2 declaration 0x2858990
    int GetExtraUnitCopy(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x285ce30
    AutoVariableString toString() const;
    // XP2 declaration 0x285de50
    static bool ProductionHashToOrderType(GameCore::HashID eProductionHash, GameCore::OrderTypes * peOrderType, int * piProductionTypeIndex);
protected:
    BuildQueue(const GameCore::City::BuildQueue &);
    GameCore::City::BuildQueue & operator=(const GameCore::City::BuildQueue &);
    // XP2 declaration 0x1fe6ee0
    GameCore::City::BuildQueueType & GetQueue();
    // XP2 declaration 0x1fe6b80
    const GameCore::City::BuildQueueType & GetQueue() const;
    // XP2 declaration 0x284ddd0
    void CopyFromOperationNode(GameCore::City::BuildQueueNode & kDestNode, const GameCore::City::Operations::Operation & kSourceNode);
    // XP2 declaration 0x284d070
    bool Read(::Serialization::IStream & loadFrom, GameCore::City::BuildQueueNode & kNode);
    // XP2 declaration 0x284c5d0
    bool Write(::Serialization::OStream & saveTo, const GameCore::City::BuildQueueNode & kNode) const;
    // XP2 declaration 0x284dcd0
    bool OnNewFrontEntry();
    // XP2 declaration 0x285abd0
    bool OnNewFrontUnit();
    // XP2 declaration 0x285ada0
    bool OnNewFrontBuilding();
    // XP2 declaration 0x285b190
    bool OnNewFrontDistrict();
    // XP2 declaration 0x285b3a0
    bool OnNewFrontProject();
    // XP2 declaration 0x284dc50
    void OnRemoveFrontEntry();
    // XP2 declaration 0x285a1a0
    void RemoveReservedResources(GameCore::City::BuildQueueNode * pFront);
    // XP2 declaration 0x284db80
    void JustPopFront();
    // XP2 declaration 0x284dbc0
    bool DoNewFrontCheck();
    // XP2 declaration 0x284d820
    void RemoveAllIncompleteBuildings();
    // XP2 declaration 0x284f8c0
    void UpdateUnitProgress(const GameCore::City::BuildQueueNode * pFront, GameCore::City::BuildQueue::ProgressUpdateParameters & kParams);
    // XP2 declaration 0x284ff30
    void UpdateBuildingProgress(const GameCore::City::BuildQueueNode * pFront, GameCore::City::BuildQueue::ProgressUpdateParameters & kParams);
    // XP2 declaration 0x28504d0
    void UpdateDistrictProgress(const GameCore::City::BuildQueueNode * pFront, GameCore::City::BuildQueue::ProgressUpdateParameters & kParams);
    // XP2 declaration 0x28507e0
    void UpdateProjectProgress(const GameCore::City::BuildQueueNode * pFront, GameCore::City::BuildQueue::ProgressUpdateParameters & kParams);
    // XP2 declaration 0x2850eb0
    bool CheckIfBuildFinished(GameCore::City::BuildQueue::BuildProgressStatus & kCompletetionStatus);
    // XP2 declaration 0x2858a00
    bool CheckIfUnitFinished(const GameCore::City::BuildQueueNode * pFront, GameCore::City::BuildQueue::BuildProgressStatus & kCompletetionStatus);
    // XP2 declaration 0x2858e80
    bool CheckIfBuildingFinished(const GameCore::City::BuildQueueNode * pFront, GameCore::City::BuildQueue::BuildProgressStatus & kCompletetionStatus);
    // XP2 declaration 0x2859020
    bool CheckIfDistrictFinished(const GameCore::City::BuildQueueNode * pFront, GameCore::City::BuildQueue::BuildProgressStatus & kCompletetionStatus);
    // XP2 declaration 0x2859360
    bool CheckIfProjectFinished(const GameCore::City::BuildQueueNode * pFront, GameCore::City::BuildQueue::BuildProgressStatus & kCompletetionStatus);
    // XP2 declaration 0x2852980
    bool PreCreateBuilding(const GameCore::Definition::Building & buildingDefinition, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2859570
    bool PostCreateBuilding(const GameCore::Definition::Building & buildingDefinition, const GameCore::PlotCoord & kInputLocation);
    // XP2 declaration 0x285b640
    bool PreCreateDistrict(const GameCore::Definition::District & districtDefinition, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2859b00
    bool PostCreateDistrict(const GameCore::Definition::District & districtDefinition, const GameCore::PlotCoord & kLocation, bool bIsProduction);
    // XP2 declaration 0x285c730
    bool PreCreateCanalConnection(const GameCore::Definition::District & districtDefinition, const GameCore::PlotCoord & kLocation, const GameCore::PlotCoord & kCanalLocation);
    // XP2 declaration 0x2859e60
    bool PostCreateProject(const GameCore::Definition::Project & projectDefinition, bool bIsProduction);
    // XP2 declaration 0x285cc60
    void RemoveDistrict(GameCore::District::Instance * pkDistrict);
    // XP2 declaration 0x285c490
    void RemoveDistrictDependentBuildings(GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x285c510
    void RemoveDistrictBuildings(const GameCore::District::Instance * pkDistrict);
    // XP2 declaration 0x285c5b0
    void RemoveDistrictProgress(GameCore::District::Instance * pkDistrict);
    // XP2 declaration 0x285ca20
    bool JustRemoveDistrict(GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x285bbe0
    bool JustRemoveBuilding(GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x285c2a0
    bool JustRemoveProject(GameCore::ProjectTypes eProject);
    // XP2 declaration 0x285d290
    uint GetConstructionLocationListSize() const;
    // XP2 declaration 0x285d2a0
    uint GetConstructionLocationList(short * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x285d300
    uint GetUnitListSize() const;
    // XP2 declaration 0x285d310
    void GetUnitsProgress(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x285d370
    void GetUnitsCost(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x285d3d0
    void GetUnitsCorpsCost(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x285d430
    void GetUnitsArmyCost(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x285d490
    void GetUnitsResourceCost(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x285d510
    void GetUnitsCorpsResourceCost(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x285d5a0
    void GetUnitsArmyResourceCost(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x285d630
    uint GetBuildingListSize() const;
    // XP2 declaration 0x285d640
    void GetBuildingsProgress(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x285d6a0
    void GetBuildingsCost(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x285d700
    uint GetDistrictListSize() const;
    // XP2 declaration 0x285d710
    void GetDistrictsProgress(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x285d770
    void GetDistrictsCost(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x285d7d0
    uint GetProjectListSize() const;
    // XP2 declaration 0x285d7e0
    void GetProjectsProgress(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x285d840
    void GetProjectsCost(int * pkBuffer, uint uiBufferSize) const;
};

inline GameCore::OrderTypes BuildQueueNode::GetOrderType() const {
    return eDirective;
}
}
namespace GameCore::City {
inline BuildQueueNode::BuildQueueNode()
    : eDirective(OrderTypes::NO_ORDER), iFlags(0) {}
}

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::City {
inline AutoVariableString BuildQueueType::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("size=%i", GetSize());
    return text;
}
}

namespace GameCore::City {
inline AutoVariableString FeatureOverride::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("eDistrict=%i, eFeature=%i", eDistrict, eFeature);
    return text;
}
}

namespace GameCore::City {

// Linux XP2 RVA 0x285f510
inline GameCore::City::Instance & BuildQueue::EditCity() {
    return *m_pCity;
}

// Linux XP2 RVA 0x285f450
inline const GameCore::City::Instance & BuildQueue::GetCity() const {
    return *m_pCity;
}

// Linux XP2 RVA 0x1fe6ee0
inline GameCore::City::BuildQueueType & BuildQueue::GetQueue() {
    return *this;
}

// Linux XP2 RVA 0x1fe6b80
inline const GameCore::City::BuildQueueType & BuildQueue::GetQueue() const {
    return *this;
}

inline const bool BuildQueue::IsEmpty() const {
    return GetQueue().IsEmpty();
}

inline const GameCore::City::BuildQueueNode * BuildQueue::Front() const {
    return GetQueue().Front();
}

inline const GameCore::City::BuildQueueNode * BuildQueue::Front() {
    return GetQueue().Front();
}

inline const GameCore::City::BuildQueueNode * BuildQueue::GetAt(uint uiIndex) const {
    return uiIndex < GetSize() ? GetQueue().GetAt(uiIndex) : nullptr;
}

inline uint BuildQueue::GetSize() const {
    return GetQueue().GetSize();
}

inline GameCore::FixedPoint BuildQueue::GetBuildingProductionModifier() const {
    return m_xBuildingProductionModifier;
}

inline GameCore::FixedPoint BuildQueue::GetDistrictProductionModifier() const {
    return m_xDistrictProductionModifier;
}

inline GameCore::FixedPoint BuildQueue::GetCityUnitProductionModifier() const {
    return m_xCityUnitProductionModifier;
}

inline void BuildQueue::ChangeWonderProductionModifier(int iDelta) {
    m_xWonderProductionMultiplier += FixedPoint(iDelta * 0.01f);
}

inline void BuildQueue::ChangeRiverWonderProductionModifier(int iDelta) {
    m_xRiverWonderProductionMultiplier += FixedPoint(iDelta * 0.01f);
}

inline void BuildQueue::ChangeRiverDistrictProductionModifier(int iDelta) {
    m_xRiverDistrictProductionMultiplier += FixedPoint(iDelta * 0.01f);
}

inline void BuildQueue::ChangeBuildingProductionModifier(int iDelta) {
    m_xBuildingProductionModifier += FixedPoint(iDelta * 0.01f);
}

inline void BuildQueue::ChangeBuildingNonWonderProductionModifier(int iDelta) {
    m_xBuildingNonWonderProductionModifier += FixedPoint(iDelta * 0.01f);
}

inline void BuildQueue::ChangeCityUnitProductionModifier(int iDelta) {
    m_xCityUnitProductionModifier += FixedPoint(iDelta * 0.01f);
}

inline void BuildQueue::ChangeDistrictProductionModifier(int iDelta) {
    m_xDistrictProductionModifier += FixedPoint(iDelta * 0.01f);
}

inline void BuildQueue::ChangeAdjacentCityRiverBuildingProductionModifier(int iDelta) {
    m_xAdjacentCityRiverBuildingProductionMultiplier += FixedPoint(iDelta * 0.01f);
}

inline void BuildQueue::ChangeAdjacentCityRiverDistrictProductionModifier(int iDelta) {
    m_xAdjacentCityRiverDistrictProductionMultiplier += FixedPoint(iDelta * 0.01f);
}

inline void BuildQueue::SetIgnoreStrategicResourceRequirements(bool bIgnore) {
    m_bIgnoreStrategicResourceRequirements = bIgnore;
}

inline const bool BuildQueue::CanIgnoreStrategicResourceRequirements() const {
    return m_bIgnoreStrategicResourceRequirements;
}

inline void BuildQueue::ChangeStrategicResourceRequirementModifier(int iDelta) {
    m_xStrategicResourceRequirementModifier += FixedPoint(iDelta * 0.01f);
}

inline void BuildQueue::ChangeWonderAdjacentNaturalWonderProductionModifier(int iDelta, GameCore::FeatureTypes eFeature) {
    m_axWonderAdjacentNaturalWonderProductionModifier[int(eFeature)] += FixedPoint(iDelta * 0.01f);
}

inline void BuildQueue::ChangeDistrictAdjacentNaturalWonderProductionModifier(int iDelta, GameCore::FeatureTypes eFeature) {
    m_axDistrictAdjacentNaturalWonderProductionModifier[int(eFeature)] += FixedPoint(iDelta * 0.01f);
}

inline void BuildQueue::ChangeCorpsArmiesProductionDiscount(GameCore::UnitTypes eUnit, int iDelta) {
    m_axCorpsArmyDiscount[int(eUnit)] += FixedPoint(iDelta * 0.01f);
}

inline void BuildQueue::SetModifierValidFeatureWonders(GameCore::FeatureTypes eFeature, bool valid) {
    m_abFeaturesValidWonders[int(eFeature)] = valid;
}

inline bool BuildQueue::IsEmpty() {
    return GetQueue().IsEmpty();
}

inline GameCore::FixedPoint BuildQueue::GetBuildingNonWonderProductionModifier() const {
    return m_xBuildingNonWonderProductionModifier;
}

inline GameCore::FixedPoint BuildQueue::GetAdjacentCityRiverBuildingProductionMultiplier() const {
    return m_xAdjacentCityRiverBuildingProductionMultiplier;
}

inline GameCore::FixedPoint BuildQueue::GetAdjacentCityRiverDistrictProductionMultiplier() const {
    return m_xAdjacentCityRiverDistrictProductionMultiplier;
}

inline void BuildQueue::ChangeProductionModifier(GameCore::BuildingTypes eBuilding, int iDelta) {
    m_axBuildingProductionMultiplier[int(eBuilding)] += FixedPoint(iDelta * 0.01f);
}

inline void BuildQueue::ChangeProductionModifier(GameCore::UnitTypes eUnit, int iDelta) {
    m_axUnitProductionMultiplier[int(eUnit)] += FixedPoint(iDelta * 0.01f);
}

inline void BuildQueue::ChangeProductionModifier(GameCore::DistrictTypes eDistrict, int iDelta) {
    m_axDistrictProductionMultiplier[int(eDistrict)] += FixedPoint(iDelta * 0.01f);
}

inline void BuildQueue::ChangeProductionModifier(GameCore::ProjectTypes eProject, int iDelta) {
    if (eProject == ProjectTypes::NO_PROJECT) return;
    m_axProjectProductionMultiplier[int(eProject)] += FixedPoint(iDelta * 0.01f);
}

inline GameCore::FixedPoint BuildQueue::GetBuildingProductionMultiplier(GameCore::BuildingTypes eBuilding) const {
    return m_axBuildingProductionMultiplier[int(eBuilding)];
}

inline GameCore::FixedPoint BuildQueue::GetDistrictProductionMultiplier(GameCore::DistrictTypes eDistrict) const {
    return m_axDistrictProductionMultiplier[int(eDistrict)];
}

inline GameCore::FixedPoint BuildQueue::GetCorpsArmiesProductionDiscount(GameCore::UnitTypes eUnit) const {
    return m_axCorpsArmyDiscount[int(eUnit)];
}

} // namespace GameCore::City

namespace GameCore::City {

// Linux XP2 RVA 0x285f560
inline BuildQueue::ProgressUpdateParameters::ProgressUpdateParameters()
    : xProgress(0), xCurrentProgress(0), xTotalBonuses(1) {}

// Linux XP2 RVA 0x285f5a0
inline BuildQueue::BuildProgressStatus::BuildProgressStatus()
    : iRequiredProgress(0), xCurrentProgress(0), bIsComplete(false) {}

} // namespace GameCore::City
