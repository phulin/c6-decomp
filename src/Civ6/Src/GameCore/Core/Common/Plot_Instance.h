#pragma once

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Map::Plot {

class IInstance {
public:
    // XP2 declaration 0x2a49e80
    // XP2 declaration 0x2a49e90
    virtual ~IInstance() = default;
    virtual bool IsKindOf(uint) const = 0;
    virtual bool IsFinalKindOf(uint) const = 0;
};

} // namespace GameCore::Map::Plot

namespace GameCore::Player { class ComponentID; }

namespace GameCore::Map::Plot {

using PlotID = GameCore::Player::ComponentID;

} // namespace GameCore::Map::Plot

class AutoVariableString;
namespace Data { class TypedVariantKeyedContainer; }
namespace Data { class TypedVariantMap; }
namespace GameCore::Cache::Map::Plot { class Instance; }
namespace GameCore::Map::Area { class Builder; }
namespace GameCore::Map::Area { class Instance; }
namespace GameCore::Map { class CityPlots; }
namespace GameCore::Map::Feature { class Instance; }
namespace GameCore::Map { class FeatureLayout; }
namespace GameCore::Map { class FeaturePlots; }
namespace GameCore::Map { class IInstance; }
namespace GameCore::Map::Improvement { class Builder; }
namespace GameCore::Map::Improvement { class Instance; }
namespace GameCore::Map::Landmass { class Builder; }
namespace GameCore::Map::Landmass { class Instance; }
namespace GameCore::Map::Plot { class CityAttributes; }
namespace GameCore::Map::Reflection { struct RiverInfo1; }
namespace GameCore::Map::Region { class Builder; }
namespace GameCore::Map::Region { class Instance; }
namespace GameCore::Map::Resource { class Builder; }
namespace GameCore::Map::Route { class Builder; }
namespace GameCore::Map::Route { class Instance; }
namespace GameCore::Map::Terrain { class Builder; }
namespace GameCore::Map { class UnitContainer; }
namespace GameCore::Unit { class Placement; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Map.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint16.hpp"

namespace GameCore::Map::Plot {

class Instance : public GameCore::Map::Plot::IInstance {
    friend class GameCore::Unit::Placement;
    friend class GameCore::Map::Area::Builder;
    friend class GameCore::Map::Improvement::Builder;
    friend class GameCore::Map::Region::Builder;
    friend class GameCore::Map::Resource::Builder;
    friend class GameCore::Map::Terrain::Builder;
    friend class GameCore::Map::Route::Builder;
    friend class GameCore::Map::Landmass::Builder;
    friend class GameCore::Map::CityPlots;
    friend class GameCore::Map::FeaturePlots;
    friend class GameCore::Map::UnitContainer;
    friend class GameCore::Cache::Map::Plot::Instance;
public:
    using PropertyMap = ::Data::TypedVariantKeyedContainer;
private:
    using PropertyMapType = ::Data::TypedVariantMap;
protected:
    GameCore::Map::Area::Instance * m_pkArea;
    GameCore::Map::Landmass::Instance * m_pkLandmass;
    GameCore::Map::Region::Instance * m_pkRegion;
    GameCore::Map::Plot::Instance::PropertyMapType * m_pkProperties;
    GameCore::Map::Plot::Reflection::Constants1 m_kConstants;
    GameCore::Map::Plot::Reflection::Variants1 m_kVariants;
    uint16 m_iCityAttributeIndex;
public:
    // XP2 declaration 0x2bc8c70
    Instance();
    // XP2 declaration 0x2bc8d20
    // XP2 declaration 0x2bc8d50
    virtual ~Instance();
    // XP2 declaration 0x2bc8d70
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2bc8d80
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x2bc8cb0
    void Initialize(int iX, int iY);
    // XP2 declaration 0x2cc9890
    GameCore::Map::Plot::PlotID GetComponentID() const;
    // XP2 declaration 0x20f31b0
    int GetX() const;
    // XP2 declaration 0x20f31c0
    int GetY() const;
    // XP2 declaration 0x1fe2230
    GameCore::PlotCoord GetLocation() const {
        return PlotCoord(m_kConstants.m_iX, m_kConstants.m_iY);
    }
    // XP2 declaration 0x2cc9d30
    bool IsAt(int x, int y) const;
    // XP2 declaration 0x2bc8d90
    int GetIndex() const;
    // XP2 declaration 0x1fe23d0
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x213d1f0
    bool IsOwned() const;
    // XP2 declaration 0x2bc8db0
    void SetOwner(GameCore::PlayerTypes owner, GameCore::Player::ComponentID::IDType city);
    // XP2 declaration 0x20e35a0
    GameCore::TerrainTypes GetTerrainType() const;
    // XP2 declaration 0x2bca9a0
    GameCore::TerrainClassTypes GetTerrainClassType() const;
    // XP2 declaration 0x1fe2410
    GameCore::FeatureTypes GetFeatureType() const;
    // XP2 declaration 0x2bca9b0
    const GameCore::Map::FeatureLayout * GetFeatureLayout() const;
    // XP2 declaration 0x20f3320
    GameCore::ContinentTypes GetContinentType() const;
    // XP2 declaration 0x1fe2430
    GameCore::ImprovementTypes GetImprovementType() const;
    // XP2 declaration 0x242e6d0
    GameCore::PlayerTypes GetImprovementOwner() const;
    // XP2 declaration 0x26b11b0
    GameCore::Player::ComponentID GetImprovementID() const;
    // XP2 declaration 0x1fcd1a0
    GameCore::ResourceTypes GetResourceType() const;
    // XP2 declaration 0x212a1c0
    int GetResourceCount() const;
    // XP2 declaration 0x2bc9510
    virtual int GetMovementCost() const;
    // XP2 declaration 0x2bc95d0
    virtual int GetDefenseModifier() const;
    // XP2 declaration 0x2bc9650
    int GetYield(GameCore::YieldTypes eYield, GameCore::PlayerTypes eObservingPlayer, bool natureOnly) const;
    // XP2 declaration 0x2bc9690
    int GetYield(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2bc96c0
    virtual int GetAppeal() const;
    // XP2 declaration 0x2bc96f0
    int GetCachedAppeal() const;
    // XP2 declaration 0x2bc9700
    void SetAppeal(int iAppeal);
    // XP2 declaration 0x2bc97d0
    bool IsWater() const;
    // XP2 declaration 0x2bc99f0
    bool IsShallowWater() const;
    // XP2 declaration 0x20e3580
    bool IsMountain() const;
    // XP2 declaration 0x2bc9c00
    bool IsCanyon() const;
    // XP2 declaration 0x2cc9e00
    bool IsFlatlands() const;
    // XP2 declaration 0x2bc9a40
    bool IsHills() const;
    // XP2 declaration 0x2cc9e30
    bool IsOpenGround() const;
    // XP2 declaration 0x2cc9e70
    bool IsRoughGround() const;
    // XP2 declaration 0x1fe24c0
    bool IsImpassable() const;
    // XP2 declaration 0x2bc9ad0
    bool IsAllowImpassableMovement() const;
    // XP2 declaration 0x2bd3d10
    bool HasFeatureBeenAdded() const;
    // XP2 declaration 0x2da6680
    void SetFeatureHasBeenAdded(bool bNewValue);
    bool IsFeatureVolatile() const;
    // XP2 declaration 0x2dd90f0
    void SetFeatureAsVolatile(bool bNewValue);
    // XP2 declaration 0x2bc9ae0
    bool IsLake() const;
    // XP2 declaration 0x2bc9b00
    bool IsFreshWater() const;
    // XP2 declaration 0x2cc9eb0
    bool IsStartingPlot() const;
    // XP2 declaration 0x2d13480
    void SetStartingPlot(bool bNewValue);
    // XP2 declaration 0x2bca640
    bool IsNaturalWonder() const;
    // XP2 declaration 0x1fe2400
    bool IsBeingWorked() const;
    // XP2 declaration 0x2bca670
    bool IsForcedWorkedState() const;
    // XP2 declaration 0x2bca6f0
    int GetWorkerCount() const;
    // XP2 declaration 0x1fe2440
    bool IsImprovementPillaged() const;
    // XP2 declaration 0x2bca500
    bool HasSpecialImprovement() const;
    // XP2 declaration 0x2bca510
    bool IsGoodyHut() const;
    // XP2 declaration 0x2bca550
    bool IsGoodyNotify() const;
    // XP2 declaration 0x2bca5a0
    int GetCountImprovementsAdjacent(GameCore::ImprovementTypes eImprovement) const;
    // XP2 declaration 0x1fe25b0
    bool IsCity() const;
    // XP2 declaration 0x28bdf20
    bool IsDistrict() const;
    // XP2 declaration 0x21d5a10
    GameCore::DistrictTypes GetDistrictType() const;
    // XP2 declaration 0x294af40
    bool IsUnit() const;
    // XP2 declaration 0x213d220
    int GetUnitCount() const;
    // XP2 declaration 0x20e3570
    bool IsRoute() const;
    // XP2 declaration 0x242d6a0
    GameCore::RouteTypes GetRouteType() const;
    // XP2 declaration 0x2d66fb0
    GameCore::EraTypes GetRouteEra() const;
    // XP2 declaration 0x2bcea10
    bool IsRoutePillaged() const;
    // XP2 declaration 0x2beef70
    bool IsRouteBridged() const;
    // XP2 declaration 0x2bc9710
    bool IsCoastalLand(int iMinWaterSize) const;
    // XP2 declaration 0x20ded90
    bool IsRiver() const;
    // XP2 declaration 0x2bcadf0
    bool IsNEOfRiver() const;
    // XP2 declaration 0x2bcae00
    bool IsWOfRiver() const;
    // XP2 declaration 0x2bcae10
    bool IsNWOfRiver() const;
    // XP2 declaration 0x2bcae20
    bool IsNEOfCliff() const;
    // XP2 declaration 0x2bcae30
    bool IsWOfCliff() const;
    // XP2 declaration 0x2bcae40
    bool IsNWOfCliff() const;
    // XP2 declaration 0x26b0f80
    bool IsRiverCrossing(GameCore::DirectionTypes eIndex) const;
    // XP2 declaration 0x2c929e0
    int GetRiverCrossingCount() const;
    // XP2 declaration 0x2bc9e80
    bool IsRiverSide() const;
    // XP2 declaration 0x2bc9f10
    bool IsRiverAdjacent() const;
    // XP2 declaration 0x2bc9f80
    bool IsRiverConnection(GameCore::DirectionTypes eDirection) const;
    // XP2 declaration 0x2bc9d70
    bool IsRiverCrossingFlowClockwise(GameCore::DirectionTypes eDirection) const;
    // XP2 declaration 0x2bc9e60
    GameCore::FlowDirectionTypes GetRiverEFlowDirection() const;
    // XP2 declaration 0x2bc9e70
    GameCore::FlowDirectionTypes GetRiverSEFlowDirection() const;
    // XP2 declaration 0x2bc9e50
    GameCore::FlowDirectionTypes GetRiverSWFlowDirection() const;
    // XP2 declaration 0x2424370
    bool IsCliffCrossing(GameCore::DirectionTypes eIndex) const;
    // XP2 declaration 0x2bca020
    void GetRiverInfo(GameCore::Map::Reflection::RiverInfo1 * pkDest) const;
    // XP2 declaration 0x2bc9930
    bool IsAdjacent(const GameCore::Map::Plot::Instance * pPlot) const;
    // XP2 declaration 0x2bc9990
    bool IsAdjacentToLand() const;
    // XP2 declaration 0x2bc9830
    bool IsAdjacentToArea(int iAreaID) const;
    // XP2 declaration 0x2bc98a0
    bool SharesAdjacentArea(const GameCore::Map::Plot::Instance * pPlot) const;
    // XP2 declaration 0x2bc9a70
    bool IsAdjacentToShallowWater() const;
    // XP2 declaration 0x2bca350
    bool IsAdjacentOwned() const;
    // XP2 declaration 0x2bca3b0
    bool IsAdjacentPlayer(GameCore::PlayerTypes ePlayer, bool bLandOnly) const;
    // XP2 declaration 0x2bca430
    bool IsAdjacentOwnedByOtherPlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2bca4a0
    bool IsAdjacentNotOwnedByPlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2bca1c0
    const GameCore::Map::Area::Instance * GetNearestLandArea() const;
    // XP2 declaration 0x2bca1e0
    const GameCore::Map::Plot::Instance * GetNearestLandPlot() const;
    // XP2 declaration 0x2bca780
    virtual const GameCore::Map::Plot::CityAttributes & GetCityAttributes() const;
    // XP2 declaration 0x2bca790
    virtual GameCore::Map::Plot::CityAttributes & EditCityAttributes();
    // XP2 declaration 0x2bca7b0
    virtual bool HasCityAttributes() const;
    // XP2 declaration 0x2bca7f0
    virtual const GameCore::Map::Plot::Instance::PropertyMap & GetDynamicProperties() const;
    // XP2 declaration 0x2bca810
    virtual const GameCore::Map::Plot::Instance::PropertyMap & GetDynamicProperties(GameCore::Map::Properties::Types eType) const;
    // XP2 declaration 0x2bca850
    virtual GameCore::Map::Plot::Instance::PropertyMap & EditDynamicProperties();
    // XP2 declaration 0x2bca8d0
    virtual GameCore::Map::Plot::Instance::PropertyMap & EditDynamicProperties(GameCore::Map::Properties::Types eType);
    // XP2 declaration 0x2003560
    const GameCore::Map::Area::Instance * GetArea() const;
    // XP2 declaration 0x2bc9820
    GameCore::IDType GetAreaID() const;
    // XP2 declaration 0x28bdf40
    const GameCore::Map::Landmass::Instance * GetLandmass() const;
    // XP2 declaration 0x2002a50
    const GameCore::Map::Region::Instance * GetRegion() const;
    // XP2 declaration 0x2bca9f0
    const GameCore::Map::Feature::Instance GetFeature() const;
    // XP2 declaration 0x2bcaa10
    GameCore::Map::Feature::Instance EditFeature();
    // XP2 declaration 0x2bcaa50
    const GameCore::Map::Route::Instance GetRoute() const;
    // XP2 declaration 0x2bcaa70
    GameCore::Map::Route::Instance EditRoute();
    // XP2 declaration 0x2bca6d0
    const GameCore::Map::Improvement::Instance GetImprovement() const;
    // XP2 declaration 0x2bcaa30
    GameCore::Map::Improvement::Instance EditImprovement();
    // XP2 declaration 0x2bc8c60
    static int GetSerializationVersion();
    // XP2 declaration 0x2bc84d0
    bool Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2bc8820
    bool Read(::Serialization::IStream & loadFrom, int iVersion);
    // XP2 declaration 0x2bcaa90
    int GetAdjacencyYield(GameCore::PlayerTypes ePlayer, GameCore::IDType cityID, GameCore::DistrictTypes eDistrict, GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2bcaad0
    virtual const GameCore::Map::IInstance & GetMap() const;
    // XP2 declaration 0x2bcaae0
    virtual GameCore::Map::IInstance & EditMap();
    // XP2 declaration 0x2bc84a0
    AutoVariableString toString() const;
protected:
    // XP2 declaration 0x2bca7e0
    virtual void InitializeCityAttributes();
    // XP2 declaration 0x2bca7c0
    virtual void ClearCityAttributes();
    // XP2 declaration 0x2a3ddd0
    GameCore::Map::Area::Instance * GetArea();
    GameCore::Map::Landmass::Instance * GetLandmass();
    // XP2 declaration 0x2d06400
    GameCore::Map::Region::Instance * GetRegion();
    // XP2 declaration 0x2bc9c10
    void UpdateRiverCrossing(GameCore::DirectionTypes eIndex);
    // XP2 declaration 0x2bc9d40
    void UpdateRiverCrossing();
    // XP2 declaration 0x2bc9d30
    void ChangeRiverCrossingCount(int iChange);
    // XP2 declaration 0x2bca080
    void UpdateCliffCrossing(GameCore::DirectionTypes eIndex);
    // XP2 declaration 0x2bca190
    void UpdateCliffCrossing();
    // XP2 declaration 0x2bca1f0
    const GameCore::Map::Plot::Instance * GetNearestLandPlot(int iDistance) const;
    // XP2 declaration 0x2bca600
    void SetResourceCount(int iAmount);
    // XP2 declaration 0x2bca610
    void ChangeResourceCount(int iChange);
    // XP2 declaration 0x2bc9260
    void SetImprovementOwner(GameCore::PlayerTypes eOwner);
    // XP2 declaration 0x2a43030
    uint16 GetFeatureLayoutIndex() const;
    // XP2 declaration 0x2a43070
    void SetFeatureLayoutIndex(int iIndex);
};

// Linux XP2 RVA 0x1fe2410
inline GameCore::FeatureTypes Instance::GetFeatureType() const {
    return static_cast<FeatureTypes>(m_kVariants.m_eFeatureType);
}

// Linux XP2 RVA 0x2cc9e30
inline bool Instance::IsOpenGround() const {
    return !IsHills() && !IsMountain() && !IsCanyon() && !m_kConstants.m_bRoughFeature;
}

// Linux XP2 RVA 0x2cc9e70
inline bool Instance::IsRoughGround() const {
    return IsHills() || IsMountain() || IsCanyon() || m_kConstants.m_bRoughFeature;
}

// Linux XP2 RVA 0x1fe2430
inline GameCore::ImprovementTypes Instance::GetImprovementType() const {
    return static_cast<GameCore::ImprovementTypes>(m_kVariants.m_eImprovementType);
}

// Linux XP2 RVA 0x1fe24c0
inline bool Instance::IsImpassable() const {
    return m_kConstants.m_bIsImpassable;
}

// Linux XP2 RVA 0x20e3580
inline bool Instance::IsMountain() const {
    return m_kConstants.m_eTerrainType == 2 || m_kConstants.m_eTerrainType == 5 ||
           m_kConstants.m_eTerrainType == 8 || m_kConstants.m_eTerrainType == 11 ||
           m_kConstants.m_eTerrainType == 14;
}

// Linux XP2 RVA 0x1fcd1a0
inline GameCore::ResourceTypes Instance::GetResourceType() const {
    return static_cast<ResourceTypes>(m_kVariants.m_eResourceType);
}

// Linux XP2 RVA 0x20f31b0
inline int Instance::GetX() const {
    return m_kConstants.m_iX;
}

// Linux XP2 RVA 0x20f31c0
inline int Instance::GetY() const {
    return m_kConstants.m_iY;
}

// Linux XP2 RVA 0x1fe2440
inline bool Instance::IsImprovementPillaged() const {
    return m_kVariants.m_bImprovementPillaged;
}

// Linux XP2 RVA 0x212a1c0
inline int Instance::GetResourceCount() const {
    return m_kVariants.m_iResourceNum;
}

// Linux XP2 RVA 0x20ded90
inline bool Instance::IsRiver() const {
    return m_kConstants.m_iRiverCrossingCount > 0;
}

} // namespace GameCore::Map::Plot

// Linux XP2 RVA 0x20e35a0
inline GameCore::TerrainTypes GameCore::Map::Plot::Instance::GetTerrainType() const {
    return static_cast<TerrainTypes>(m_kConstants.m_eTerrainType);
}

namespace GameCore::Map {

// Linux XP2 RVA 0x20f3320
inline GameCore::ContinentTypes Plot::Instance::GetContinentType() const {
    return m_kConstants.m_eContinentType;
}

// Linux XP2 RVA 0x242e6d0
inline GameCore::PlayerTypes Plot::Instance::GetImprovementOwner() const {
    return static_cast<GameCore::PlayerTypes>(m_kVariants.m_eImprovementOwner);
}

// Linux XP2 RVA 0x2bd3d10
inline bool Plot::Instance::HasFeatureBeenAdded() const {
    return m_kVariants.m_bFeatureAdded;
}

} // namespace GameCore::Map

// Linux XP2 RVA 0x213d220
inline int GameCore::Map::Plot::Instance::GetUnitCount() const {
    return m_kVariants.m_cUnitCount;
}

namespace GameCore::Map {

// Linux XP2 RVA 0x242d6a0
inline GameCore::RouteTypes Plot::Instance::GetRouteType() const {
    return static_cast<RouteTypes>(m_kVariants.m_eRouteType);
}

} // namespace GameCore::Map

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x26b0f80
inline bool Instance::IsRiverCrossing(GameCore::DirectionTypes eIndex) const {
    return eIndex != DirectionTypes::NO_DIRECTION && (m_kConstants.m_cRiverCrossing & (1u << static_cast<uint>(eIndex)));
}

} // namespace GameCore::Map::Plot

// Linux XP2 RVA 0x2002a50
inline const GameCore::Map::Region::Instance* GameCore::Map::Plot::Instance::GetRegion() const {
    return m_pkRegion;
}

// Linux XP2 RVA 0x2003560
inline const GameCore::Map::Area::Instance* GameCore::Map::Plot::Instance::GetArea() const {
    return m_pkArea;
}

// Linux XP2 RVA 0x2a3ddd0
inline GameCore::Map::Area::Instance * GameCore::Map::Plot::Instance::GetArea() {
    return m_pkArea;
}

namespace GameCore::Map {

// Linux XP2 RVA 0x28bdf40
inline const GameCore::Map::Landmass::Instance * Plot::Instance::GetLandmass() const {
    return m_pkLandmass;
}

} // namespace GameCore::Map

namespace GameCore::Map::Plot {

inline GameCore::Player::ComponentID Instance::GetImprovementID() const {
    return GameCore::Player::ComponentID(GetImprovementOwner(), GetIndex(),
        static_cast<GameCore::Player::ComponentID::Type>(0x46));
}

} // namespace GameCore::Map::Plot

namespace GameCore::Map {

inline bool Plot::Instance::IsAt(int x, int y) const {
    return m_kConstants.m_iX == x && m_kConstants.m_iY == y;
}

inline bool Plot::Instance::IsStartingPlot() const {
    return m_kVariants.m_bStartingPlot;
}

inline GameCore::DistrictTypes Plot::Instance::GetDistrictType() const {
    return GetCityAttributes().GetDistrictType();
}

inline bool Plot::Instance::IsUnit() const {
    return m_kVariants.m_cUnitCount > 0;
}

inline bool Plot::Instance::IsNEOfRiver() const {
    return m_kConstants.m_bNEOfRiver;
}

inline bool Plot::Instance::IsWOfRiver() const {
    return m_kConstants.m_bWOfRiver;
}

inline bool Plot::Instance::IsNWOfRiver() const {
    return m_kConstants.m_bNWOfRiver;
}

inline bool Plot::Instance::IsNEOfCliff() const {
    return m_kConstants.m_bNEOfCliff;
}

inline bool Plot::Instance::IsWOfCliff() const {
    return m_kConstants.m_bWOfCliff;
}

inline bool Plot::Instance::IsNWOfCliff() const {
    return m_kConstants.m_bNWOfCliff;
}

inline int Plot::Instance::GetRiverCrossingCount() const {
    return m_kConstants.m_iRiverCrossingCount;
}

inline GameCore::Map::Region::Instance * Plot::Instance::GetRegion() {
    return m_pkRegion;
}

inline GameCore::Map::Plot::PlotID Plot::Instance::GetComponentID() const {
    return PlotID(static_cast<PlayerTypes>(-1), GetIndex(), GameCore::Player::ComponentID::MAP_PLOT);
}

inline bool Plot::Instance::IsDistrict() const {
    return GetCityAttributes().GetDistrictType() != static_cast<DistrictTypes>(-1);
}

inline GameCore::PlayerTypes Plot::Instance::GetOwner() const {
    return GetCityAttributes().GetOwningCity().GetOwner();
}

inline bool Plot::Instance::IsOwned() const {
    return GetCityAttributes().GetOwningCity().GetOwner() != static_cast<PlayerTypes>(-1);
}

inline void Plot::Instance::SetFeatureHasBeenAdded(bool bNewValue) {
    m_kVariants.m_bFeatureAdded = bNewValue;
}

inline void Plot::Instance::SetFeatureAsVolatile(bool bNewValue) {
    m_kVariants.m_bIsFeatureVolatile = bNewValue;
}

inline void Plot::Instance::SetStartingPlot(bool bNewValue) {
    m_kVariants.m_bStartingPlot = bNewValue;
}

inline bool Plot::Instance::IsBeingWorked() const {
    return GetWorkerCount() > 0;
}

inline bool Plot::Instance::IsCity() const {
    return GetCityAttributes().IsCity();
}

inline bool Plot::Instance::IsRoute() const {
    return m_kVariants.m_eRouteType != -1;
}

inline bool Plot::Instance::IsRoutePillaged() const {
    return m_kVariants.m_bRoutePillaged;
}

inline bool Plot::Instance::IsRouteBridged() const {
    return m_kVariants.m_bRouteIsBridgey;
}

inline bool Plot::Instance::IsCliffCrossing(GameCore::DirectionTypes eIndex) const {
    return eIndex != DirectionTypes::NO_DIRECTION && (m_kConstants.m_cCliffCrossing & (1u << static_cast<uint>(eIndex)));
}

inline uint16 Plot::Instance::GetFeatureLayoutIndex() const {
    return m_kVariants.m_uiFeatureLayoutIndex;
}

inline void Plot::Instance::SetFeatureLayoutIndex(int iIndex) {
    m_kVariants.m_uiFeatureLayoutIndex = iIndex;
}

} // namespace GameCore::Map

namespace GameCore::Map::Plot {

inline bool Instance::IsFlatlands() const {
    return !IsWater() && !IsHills() && !IsMountain();
}

} // namespace GameCore::Map::Plot

namespace GameCore::Map {

inline GameCore::EraTypes Plot::Instance::GetRouteEra() const {
    return static_cast<GameCore::EraTypes>(m_kVariants.m_eRouteEra);
}

} // namespace GameCore::Map
