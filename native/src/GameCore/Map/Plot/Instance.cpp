#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Rules/Appeal/Functions.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Rules/Yields/Functions.hpp"
#include "GameCore/Map/FeaturePlots.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Feature/Instance.hpp"
#include "GameCore/Map/FeatureLayout.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Improvement/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Landmass/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Reflection/CityAttributes1.hpp"
#include "GameCore/Map/Reflection/RiverInfo1.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/Route/Instance.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Rules/Yields/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x2bca6d0
const GameCore::Map::Improvement::Instance Instance::GetImprovement() const {
    return Improvement::Instance(const_cast<Instance*>(this));
}

// Linux XP2 RVA 0x2bcaa30
GameCore::Map::Improvement::Instance Instance::EditImprovement() {
    return Improvement::Instance(this);
}

// Linux XP2 RVA 0x2bcaa50
const GameCore::Map::Route::Instance Instance::GetRoute() const {
    return Route::Instance(const_cast<Instance*>(this));
}

// Linux XP2 RVA 0x2bcaa70
GameCore::Map::Route::Instance Instance::EditRoute() {
    return Route::Instance(this);
}

} // namespace GameCore::Map::Plot

// Linux XP2 RVA 0x2002a50
const GameCore::Map::Region::Instance* GameCore::Map::Plot::Instance::GetRegion() const {
    return m_pkRegion;
}

#include "GameCore/Map/Functions.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x20f31b0
int Plot::Instance::GetX() const {
    return m_kConstants.m_iX;
}

// Linux XP2 RVA 0x20f31c0
int Plot::Instance::GetY() const {
    return m_kConstants.m_iY;
}

// Linux XP2 RVA 0x2cc9d30
bool Plot::Instance::IsAt(int x, int y) const {
    return m_kConstants.m_iX == x && m_kConstants.m_iY == y;
}

// Linux XP2 RVA 0x2bca9a0
GameCore::TerrainClassTypes Plot::Instance::GetTerrainClassType() const {
    return Map::GetTerrainClassType(GetTerrainType());
}

// Linux XP2 RVA 0x1fe2430
GameCore::ImprovementTypes Plot::Instance::GetImprovementType() const {
    return static_cast<GameCore::ImprovementTypes>(m_kVariants.m_eImprovementType);
}

// Linux XP2 RVA 0x242e6d0
GameCore::PlayerTypes Plot::Instance::GetImprovementOwner() const {
    return static_cast<GameCore::PlayerTypes>(m_kVariants.m_eImprovementOwner);
}

// Linux XP2 RVA 0x2cc9eb0
bool Plot::Instance::IsStartingPlot() const {
    return m_kVariants.m_bStartingPlot;
}

// Linux XP2 RVA 0x1fe2440
bool Plot::Instance::IsImprovementPillaged() const {
    return m_kVariants.m_bImprovementPillaged;
}

// Linux XP2 RVA 0x21d5a10
GameCore::DistrictTypes Plot::Instance::GetDistrictType() const {
    return GetCityAttributes().GetDistrictType();
}

// Linux XP2 RVA 0x294af40
bool Plot::Instance::IsUnit() const {
    return m_kVariants.m_cUnitCount > 0;
}

// Linux XP2 RVA 0x2d66fb0
GameCore::EraTypes Plot::Instance::GetRouteEra() const {
    return static_cast<GameCore::EraTypes>(m_kVariants.m_eRouteEra);
}

// Linux XP2 RVA 0x20ded90
bool Plot::Instance::IsRiver() const {
    return m_kConstants.m_iRiverCrossingCount > 0;
}

// Linux XP2 RVA 0x2bcadf0
bool Plot::Instance::IsNEOfRiver() const {
    return m_kConstants.m_bNEOfRiver;
}

// Linux XP2 RVA 0x2bcae00
bool Plot::Instance::IsWOfRiver() const {
    return m_kConstants.m_bWOfRiver;
}

// Linux XP2 RVA 0x2bcae10
bool Plot::Instance::IsNWOfRiver() const {
    return m_kConstants.m_bNWOfRiver;
}

// Linux XP2 RVA 0x2bcae20
bool Plot::Instance::IsNEOfCliff() const {
    return m_kConstants.m_bNEOfCliff;
}

// Linux XP2 RVA 0x2bcae30
bool Plot::Instance::IsWOfCliff() const {
    return m_kConstants.m_bWOfCliff;
}

// Linux XP2 RVA 0x2bcae40
bool Plot::Instance::IsNWOfCliff() const {
    return m_kConstants.m_bNWOfCliff;
}

// Linux XP2 RVA 0x2c929e0
int Plot::Instance::GetRiverCrossingCount() const {
    return m_kConstants.m_iRiverCrossingCount;
}

// Linux XP2 RVA 0x2bc9e60
GameCore::FlowDirectionTypes Plot::Instance::GetRiverEFlowDirection() const {
    return static_cast<GameCore::FlowDirectionTypes>(m_kConstants.m_eRiverEFlowDirection);
}

// Linux XP2 RVA 0x2bc9e70
GameCore::FlowDirectionTypes Plot::Instance::GetRiverSEFlowDirection() const {
    return static_cast<GameCore::FlowDirectionTypes>(m_kConstants.m_eRiverSEFlowDirection);
}

// Linux XP2 RVA 0x2bc9e50
GameCore::FlowDirectionTypes Plot::Instance::GetRiverSWFlowDirection() const {
    return static_cast<GameCore::FlowDirectionTypes>(m_kConstants.m_eRiverSWFlowDirection);
}

// Linux XP2 RVA 0x2bca1e0
const GameCore::Map::Plot::Instance * Plot::Instance::GetNearestLandPlot() const {
    return GetNearestLandPlot(0);
}

// Linux XP2 RVA 0x2bca7b0
bool Plot::Instance::HasCityAttributes() const {
    return m_iCityAttributeIndex != 0;
}

// Linux XP2 RVA 0x2003560
const GameCore::Map::Area::Instance * Plot::Instance::GetArea() const {
    return m_pkArea;
}

// Linux XP2 RVA 0x2bc9820
GameCore::IDType Plot::Instance::GetAreaID() const {
    return GetArea()->GetID();
}

// Linux XP2 RVA 0x28bdf40
const GameCore::Map::Landmass::Instance * Plot::Instance::GetLandmass() const {
    return m_pkLandmass;
}

// Linux XP2 RVA 0x2bca9f0
const GameCore::Map::Feature::Instance Plot::Instance::GetFeature() const {
    return Feature::Instance(const_cast<Instance*>(this));
}

// Linux XP2 RVA 0x2bcaa10
GameCore::Map::Feature::Instance Plot::Instance::EditFeature() {
    return Feature::Instance(this);
}

// Linux XP2 RVA 0x2bc8c60
int Plot::Instance::GetSerializationVersion() {
    return 6;
}

// Linux XP2 RVA 0x2bcaad0
const GameCore::Map::IInstance & Plot::Instance::GetMap() const {
    return Map::GetInstance();
}

// Linux XP2 RVA 0x2bcaae0
GameCore::Map::IInstance & Plot::Instance::EditMap() {
    return Map::EditInstance();
}

// Linux XP2 RVA 0x2bca7e0
void Plot::Instance::InitializeCityAttributes() {
    m_iCityAttributeIndex = 0;
}

// Linux XP2 RVA 0x2a3ddd0
GameCore::Map::Area::Instance * Plot::Instance::GetArea() {
    return m_pkArea;
}

// Linux XP2 RVA 0x2d06400
GameCore::Map::Region::Instance * Plot::Instance::GetRegion() {
    return m_pkRegion;
}

// Linux XP2 RVA 0x2bc9d30
void Plot::Instance::ChangeRiverCrossingCount(int iChange) {
    m_kConstants.m_iRiverCrossingCount += iChange;
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2cc9890
GameCore::Map::Plot::PlotID Plot::Instance::GetComponentID() const {
    return PlotID(PlayerTypes{-1}, GetIndex(), GameCore::Player::ComponentID::MAP_PLOT);
}

// Linux XP2 RVA 0x1fe2230
GameCore::PlotCoord Plot::Instance::GetLocation() const {
    return PlotCoord(m_kConstants.m_iX, m_kConstants.m_iY);
}

// Linux XP2 RVA 0x2bc8d90
int Plot::Instance::GetIndex() const {
    return Context::Globals::GetMap()->GetPlotIndex(m_kConstants.m_iX, m_kConstants.m_iY);
}

// Linux XP2 RVA 0x2bca9b0
const GameCore::Map::FeatureLayout * Plot::Instance::GetFeatureLayout() const {
    return Map::GetInstance().GetFeaturePlots().GetLayoutIndex(GetFeatureLayoutIndex());
}

// Linux XP2 RVA 0x2bc9650
int Plot::Instance::GetYield(GameCore::YieldTypes eYield, GameCore::PlayerTypes eObservingPlayer, bool natureOnly) const {
    return Rules::Yields::Get().GetYield(this, eYield, eObservingPlayer, natureOnly);
}

// Linux XP2 RVA 0x2bc9690
int Plot::Instance::GetYield(GameCore::YieldTypes eYield) const {
    return GetYield(eYield, Context::Globals::GetLocalObserver(), false);
}

// Linux XP2 RVA 0x2bc96c0
int Plot::Instance::GetAppeal() const {
    if (GetOwner() != PlayerTypes{-1}) return m_kVariants.m_iPlotAppeal;
    return Rules::Appeal::Get().GetAppeal(this);
}

// Linux XP2 RVA 0x28bdf20
bool Plot::Instance::IsDistrict() const {
    return GetCityAttributes().GetDistrictType() != DistrictTypes{-1};
}

// Linux XP2 RVA 0x2bca1c0
const GameCore::Map::Area::Instance * Plot::Instance::GetNearestLandArea() const {
    const auto* plot = GetNearestLandPlot();
    return plot ? plot->GetArea() : nullptr;
}

// Linux XP2 RVA 0x2bc9d40
void Plot::Instance::UpdateRiverCrossing() {
    for (int i = 0; i < 6; ++i) UpdateRiverCrossing(DirectionTypes{i});
}

// Linux XP2 RVA 0x2bca190
void Plot::Instance::UpdateCliffCrossing() {
    for (int i = 0; i < 6; ++i) UpdateCliffCrossing(DirectionTypes{i});
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2bc8c70
Plot::Instance::Instance() : m_pkArea(nullptr), m_pkLandmass(nullptr), m_pkRegion(nullptr), m_pkProperties(nullptr) { Initialize(PlotCoord::INVALID_COORD, PlotCoord::INVALID_COORD); }

// Linux XP2 RVA 0x2bc8d70
bool Plot::Instance::IsKindOf(uint uiType) const {
    return uiType == 0;
}

// Linux XP2 RVA 0x2bc8d80
bool Plot::Instance::IsFinalKindOf(uint uiType) const {
    return uiType == 0;
}

// Linux XP2 RVA 0x2bc8cb0
void Plot::Instance::Initialize(int iX, int iY) {
    m_pkArea = nullptr;
    m_pkLandmass = nullptr;
    m_pkRegion = nullptr;
    m_pkProperties = nullptr;
    m_kConstants.m_iX = iX;
    m_kConstants.m_iY = iY;
    m_iCityAttributeIndex = 0;
    m_kConstants.m_eTerrainType = -1;
    m_kVariants.m_eFeatureType = -1;
    m_kVariants.m_uiFeatureLayoutIndex = 0;
    m_kVariants.m_eResourceType = -1;
    m_kVariants.m_iResourceNum = 0;
    m_kConstants.m_eContinentType = ContinentTypes{-1};
    m_kConstants.m_eRiverEFlowDirection = -1;
    m_kConstants.m_eRiverSEFlowDirection = -1;
    m_kConstants.m_eRiverSWFlowDirection = -1;
    m_kConstants.m_iRiverCrossingCount = 0;
    m_kVariants.m_cUnitCount = 0;
    m_kVariants.m_eRouteEra = -1;
    m_kVariants.m_eImprovementType = -1;
    m_kVariants.m_eImprovementOwner = -1;
    m_kVariants.m_eRouteType = -1;
    m_kConstants.m_cRiverCrossing = 0;
    m_kConstants.m_cCliffCrossing = 0;
    m_kConstants.m_bHills = false;
    m_kConstants.m_bRoughFeature = false;
    m_kConstants.m_bIsAdjacentToLand = false;
    m_kConstants.m_bIsImpassable = false;
    m_kConstants.m_bNEOfRiver = false;
    m_kConstants.m_bWOfRiver = false;
    m_kConstants.m_bNWOfRiver = false;
    m_kConstants.m_bNEOfCliff = false;
    m_kConstants.m_bWOfCliff = false;
    m_kConstants.m_bNWOfCliff = false;
    // The native mask preserves the valid-found-location flag.
    m_kVariants.m_bImprovementPillaged = false;
    m_kVariants.m_bRoutePillaged = false;
    m_kVariants.m_bRouteIsBridgey = false;
    m_kVariants.m_bStartingPlot = false;
    m_kVariants.m_bFeatureAdded = false;
    m_kVariants.m_bIsFeatureVolatile = false;
    m_kVariants.m_iPlotAppeal = 0;
}

// Linux XP2 RVA 0x1fe23d0
GameCore::PlayerTypes Plot::Instance::GetOwner() const {
    return GetCityAttributes().GetOwningCity().GetOwner();
}

// Linux XP2 RVA 0x213d1f0
bool Plot::Instance::IsOwned() const {
    return GetCityAttributes().GetOwningCity().GetOwner() != PlayerTypes{-1};
}

// Linux XP2 RVA 0x20e35a0
GameCore::TerrainTypes Plot::Instance::GetTerrainType() const {
    return static_cast<TerrainTypes>(m_kConstants.m_eTerrainType);
}

// Linux XP2 RVA 0x1fe2410
GameCore::FeatureTypes Plot::Instance::GetFeatureType() const {
    return static_cast<FeatureTypes>(m_kVariants.m_eFeatureType);
}

// Linux XP2 RVA 0x20f3320
GameCore::ContinentTypes Plot::Instance::GetContinentType() const {
    return m_kConstants.m_eContinentType;
}

// Linux XP2 RVA 0x1fcd1a0
GameCore::ResourceTypes Plot::Instance::GetResourceType() const {
    return static_cast<ResourceTypes>(m_kVariants.m_eResourceType);
}

// Linux XP2 RVA 0x212a1c0
int Plot::Instance::GetResourceCount() const {
    return m_kVariants.m_iResourceNum;
}

// Linux XP2 RVA 0x2bc96f0
int Plot::Instance::GetCachedAppeal() const {
    return m_kVariants.m_iPlotAppeal;
}

// Linux XP2 RVA 0x2bc9700
void Plot::Instance::SetAppeal(int iAppeal) {
    m_kVariants.m_iPlotAppeal = iAppeal;
}

// Linux XP2 RVA 0x2bc9c00
bool Plot::Instance::IsCanyon() const {
    return false;
}

// Linux XP2 RVA 0x1fe24c0
bool Plot::Instance::IsImpassable() const {
    return m_kConstants.m_bIsImpassable;
}

// Linux XP2 RVA 0x2bc9ad0
bool Plot::Instance::IsAllowImpassableMovement() const {
    return false;
}

// Linux XP2 RVA 0x2bd3d10
bool Plot::Instance::HasFeatureBeenAdded() const {
    return m_kVariants.m_bFeatureAdded;
}

// Linux XP2 RVA 0x2da6680
void Plot::Instance::SetFeatureHasBeenAdded(bool bNewValue) {
    m_kVariants.m_bFeatureAdded = bNewValue;
}

// Linux XP2 RVA 0x2dd90f0
void Plot::Instance::SetFeatureAsVolatile(bool bNewValue) {
    m_kVariants.m_bIsFeatureVolatile = bNewValue;
}

// Linux XP2 RVA 0x2bc9ae0
bool Plot::Instance::IsLake() const {
    return m_pkLandmass && m_pkLandmass->IsLake();
}

// Linux XP2 RVA 0x2d13480
void Plot::Instance::SetStartingPlot(bool bNewValue) {
    m_kVariants.m_bStartingPlot = bNewValue;
}

// Linux XP2 RVA 0x1fe2400
bool Plot::Instance::IsBeingWorked() const {
    return GetWorkerCount() > 0;
}

// Linux XP2 RVA 0x2bca500
bool Plot::Instance::HasSpecialImprovement() const {
    return false;
}

// Linux XP2 RVA 0x1fe25b0
bool Plot::Instance::IsCity() const {
    return GetCityAttributes().IsCity();
}

// Linux XP2 RVA 0x213d220
int Plot::Instance::GetUnitCount() const {
    return m_kVariants.m_cUnitCount;
}

// Linux XP2 RVA 0x20e3570
bool Plot::Instance::IsRoute() const {
    return m_kVariants.m_eRouteType != -1;
}

// Linux XP2 RVA 0x242d6a0
GameCore::RouteTypes Plot::Instance::GetRouteType() const {
    return static_cast<RouteTypes>(m_kVariants.m_eRouteType);
}

// Linux XP2 RVA 0x2bcea10
bool Plot::Instance::IsRoutePillaged() const {
    return m_kVariants.m_bRoutePillaged;
}

// Linux XP2 RVA 0x2beef70
bool Plot::Instance::IsRouteBridged() const {
    return m_kVariants.m_bRouteIsBridgey;
}

// Linux XP2 RVA 0x26b0f80
bool Plot::Instance::IsRiverCrossing(GameCore::DirectionTypes eIndex) const {
    return eIndex != DirectionTypes::NO_DIRECTION && (m_kConstants.m_cRiverCrossing & (1u << static_cast<uint>(eIndex)));
}

// Linux XP2 RVA 0x2424370
bool Plot::Instance::IsCliffCrossing(GameCore::DirectionTypes eIndex) const {
    return eIndex != DirectionTypes::NO_DIRECTION && (m_kConstants.m_cCliffCrossing & (1u << static_cast<uint>(eIndex)));
}

// Linux XP2 RVA 0x2bca780
const GameCore::Map::Plot::CityAttributes & Plot::Instance::GetCityAttributes() const {
    return CityPlots::GetAttributes(m_iCityAttributeIndex);
}

// Linux XP2 RVA 0x2bca790
GameCore::Map::Plot::CityAttributes & Plot::Instance::EditCityAttributes() {
    if (!m_iCityAttributeIndex) m_iCityAttributeIndex = CityPlots::AllocateAttributes();
    return CityPlots::EditAttributes(m_iCityAttributeIndex);
}

// Linux XP2 RVA 0x2bca7c0
void Plot::Instance::ClearCityAttributes() {
    CityPlots::DeallocateAttributes(m_iCityAttributeIndex);
    m_iCityAttributeIndex = 0;
}

// Linux XP2 RVA 0x2bca600
void Plot::Instance::SetResourceCount(int iAmount) {
    m_kVariants.m_iResourceNum = iAmount;
}

// Linux XP2 RVA 0x2bca610
void Plot::Instance::ChangeResourceCount(int iChange) {
    SetResourceCount(GetResourceCount() + iChange);
}

// Linux XP2 RVA 0x2a43030
uint16 Plot::Instance::GetFeatureLayoutIndex() const {
    return m_kVariants.m_uiFeatureLayoutIndex;
}

// Linux XP2 RVA 0x2a43070
void Plot::Instance::SetFeatureLayoutIndex(int iIndex) {
    m_kVariants.m_uiFeatureLayoutIndex = iIndex;
}

} // namespace GameCore::Map

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x2bca020
void Instance::GetRiverInfo(GameCore::Map::Reflection::RiverInfo1 * pkDest) const {
    if (!pkDest) return;
    pkDest->m_eRiverEFlowDirection = m_kConstants.m_eRiverEFlowDirection;
    pkDest->m_eRiverSEFlowDirection = m_kConstants.m_eRiverSEFlowDirection;
    pkDest->m_eRiverSWFlowDirection = m_kConstants.m_eRiverSWFlowDirection;
    pkDest->m_eRiverWFlowDirection = -1;
    pkDest->m_eRiverNWFlowDirection = -1;
    pkDest->m_eRiverNEFlowDirection = -1;
    pkDest->m_iRiverCrossingCount = m_kConstants.m_iRiverCrossingCount;
    pkDest->m_cRiverCrossing = m_kConstants.m_cRiverCrossing;
    pkDest->m_bWOfRiver = m_kConstants.m_bWOfRiver;
    pkDest->m_bNWOfRiver = m_kConstants.m_bNWOfRiver;
    pkDest->m_bNEOfRiver = m_kConstants.m_bNEOfRiver;
    pkDest->m_bEOfRiver = false;
    pkDest->m_bSEOfRiver = false;
    pkDest->m_bSWOfRiver = false;
}

// Linux XP2 RVA 0x2bc9830
bool Instance::IsAdjacentToArea(int iAreaID) const {
    const auto* map = Context::Globals::GetMap();
    for (int d = 0; d < 6; ++d) {
        const auto* plot = map->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, DirectionTypes{d});
        if (plot && plot->GetArea()->GetID() == iAreaID) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bca350
bool Instance::IsAdjacentOwned() const {
    const auto* map = Context::Globals::GetMap();
    for (int d = 0; d < 6; ++d) {
        const auto* plot = map->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, DirectionTypes{d});
        if (plot && plot->GetOwner() != PlayerTypes{-1}) return true;
    }
    return false;
}

} // namespace GameCore::Map::Plot

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x2bc9b00
bool Instance::IsFreshWater() const {
    if (IsWater() || IsImpassable() || IsMountain()) return false;
    if (IsRiver()) return true;
    const auto* map = Context::Globals::GetMap();
    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            const auto* plot = map->GetPlotFromDeltaWithRangeCheck(GetLocation(), dx, dy, 1);
            if (!plot) continue;
            if (plot->IsLake()) return true;
            const auto feature = plot->GetFeatureType();
            if (feature != FeatureTypes::NO_FEATURE &&
                Definitions::GetFeatureDefinitions().At(static_cast<uint>(feature))->IsAddsFreshWater())
                return true;
        }
    }
    return false;
}

} // namespace GameCore::Map::Plot
