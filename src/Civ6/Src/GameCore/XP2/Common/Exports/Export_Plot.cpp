#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlot.h"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_MapFeature.h"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_FeatureLayout.h"
#include "Civ6/Src/GameCore/Core/Common/Improvement_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Exports/Export_MapImprovement.h"
#include "Civ6/Src/GameCore/Core/Common/Improvement_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Reconstruction/inc/GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlot.h"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Plot.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IFeatureLayout.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapFeature.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapImprovement.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IFeatureLayout.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlot.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Plot.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c91f80
Plot::Plot(GameCore::Map::Plot::Instance * pkPlot)
    : m_pkPlot(pkPlot), m_pkCachePlot(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c91fc0
Plot::Plot(const GameCore::Cache::Map::Plot::Instance * pkPlot)
    : m_pkPlot(nullptr), m_pkCachePlot(pkPlot), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c92070
void Plot::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c91f60
void Plot::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c91f70
void * Plot::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c92010
void * Plot::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlot1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlot1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c928a0
void Plot::FillCache(GameCore::Map::Plot::Reflection::CityAttributes1 * pkData, bool bOnlyChanged) const {
    if (m_pkPlot) {
        GameCore::Cache::Map::Plot::Instance::Fill(m_pkPlot, pkData, false);
        return;
    }
    m_pkCachePlot->Fill(pkData, false);
}

// Linux XP2 RVA 0x2c92880
void Plot::FillCache(GameCore::Map::Plot::Reflection::Variants1 * pkData, bool bOnlyChanged) const {
    if (m_pkPlot) {
        GameCore::Cache::Map::Plot::Instance::Fill(m_pkPlot, pkData, false);
        return;
    }
    m_pkCachePlot->Fill(pkData, false);
}

// Linux XP2 RVA 0x2c92840
void Plot::FillCache(GameCore::Map::Plot::Reflection::TerrainVis1 * pkData) const {
    if (m_pkPlot) {
        GameCore::Cache::Map::Plot::Instance::Fill(m_pkPlot, pkData);
        return;
    }
    m_pkCachePlot->Fill(pkData);
}

// Linux XP2 RVA 0x2c92860
void Plot::FillCache(GameCore::Map::Plot::Reflection::Constants1 * pkData) const {
    if (m_pkPlot) {
        GameCore::Cache::Map::Plot::Instance::Fill(m_pkPlot, pkData);
        return;
    }
    m_pkCachePlot->Fill(pkData);
}

// Linux XP2 RVA 0x2c92150
int Plot::GetAppeal() const {
    if (m_pkPlot) return m_pkPlot->GetAppeal();
    return m_pkCachePlot->GetAppeal();
}

// Linux XP2 RVA 0x2c92740
GameCore::ContinentTypes Plot::GetContinentType() const {
    if (m_pkPlot) return m_pkPlot->GetContinentType();
    return m_pkCachePlot->GetContinentType();
}

// Linux XP2 RVA 0x2c92190
GameCore::FeatureTypes Plot::GetFeatureType() const {
    if (m_pkPlot) return m_pkPlot->GetFeatureType();
    return m_pkCachePlot->GetFeatureType();
}

// Linux XP2 RVA 0x2c92380
GameCore::PlayerTypes Plot::GetImprovementOwner() const {
    if (m_pkPlot) return m_pkPlot->GetImprovementOwner();
    return m_pkCachePlot->GetImprovementOwner();
}

// Linux XP2 RVA 0x2c92360
GameCore::ImprovementTypes Plot::GetImprovementType() const {
    if (m_pkPlot) return m_pkPlot->GetImprovementType();
    return m_pkCachePlot->GetImprovementType();
}

// Linux XP2 RVA 0x2c92110
int Plot::GetIndex() const {
    if (m_pkPlot) return m_pkPlot->GetIndex();
    return m_pkCachePlot->GetIndex();
}

// Linux XP2 RVA 0x2c92170
GameCore::ResourceTypes Plot::GetResourceType() const {
    if (m_pkPlot) return m_pkPlot->GetResourceType();
    return m_pkCachePlot->GetResourceType();
}

// Linux XP2 RVA 0x2c92720
int Plot::GetRiverCrossingCount() const {
    if (m_pkPlot) return m_pkPlot->GetRiverCrossingCount();
    return m_pkCachePlot->GetRiverCrossingCount();
}

// Linux XP2 RVA 0x2c926a0
GameCore::FlowDirectionTypes Plot::GetRiverEFlowDirection() const {
    if (m_pkPlot) return m_pkPlot->GetRiverEFlowDirection();
    return m_pkCachePlot->GetRiverEFlowDirection();
}

// Linux XP2 RVA 0x2c926c0
GameCore::FlowDirectionTypes Plot::GetRiverSEFlowDirection() const {
    if (m_pkPlot) return m_pkPlot->GetRiverSEFlowDirection();
    return m_pkCachePlot->GetRiverSEFlowDirection();
}

// Linux XP2 RVA 0x2c926e0
GameCore::FlowDirectionTypes Plot::GetRiverSWFlowDirection() const {
    if (m_pkPlot) return m_pkPlot->GetRiverSWFlowDirection();
    return m_pkCachePlot->GetRiverSWFlowDirection();
}

// Linux XP2 RVA 0x2c92600
GameCore::RouteTypes Plot::GetRouteType() const {
    if (m_pkPlot) return m_pkPlot->GetRouteType();
    return m_pkCachePlot->GetRouteType();
}

// Linux XP2 RVA 0x2c921b0
GameCore::TerrainTypes Plot::GetTerrainType() const {
    if (m_pkPlot) return m_pkPlot->GetTerrainType();
    return m_pkCachePlot->GetTerrainType();
}

// Linux XP2 RVA 0x2c92820
int Plot::GetUnitCount() const {
    if (m_pkPlot) return m_pkPlot->GetUnitCount();
    return m_pkCachePlot->GetUnitCount();
}

// Linux XP2 RVA 0x2c924c0
int Plot::GetWorkerCount() const {
    if (m_pkPlot) return m_pkPlot->GetWorkerCount();
    return m_pkCachePlot->GetWorkerCount();
}

// Linux XP2 RVA 0x2c923e0
bool Plot::IsCanyon() const {
    if (m_pkPlot) return m_pkPlot->IsCanyon();
    return m_pkCachePlot->IsCanyon();
}

// Linux XP2 RVA 0x2c92500
bool Plot::HasSpecialImprovement() const {
    if (m_pkPlot) return m_pkPlot->HasSpecialImprovement();
    return m_pkCachePlot->HasSpecialImprovement();
}

// Linux XP2 RVA 0x2c92760
bool Plot::IsCity() const {
    if (m_pkPlot) return m_pkPlot->IsCity();
    return m_pkCachePlot->IsCity();
}

// Linux XP2 RVA 0x2c92780
bool Plot::IsDistrict() const {
    if (m_pkPlot) return m_pkPlot->IsDistrict();
    return m_pkCachePlot->IsDistrict();
}

// Linux XP2 RVA 0x2c92400
bool Plot::IsImpassable() const {
    if (m_pkPlot) return m_pkPlot->IsImpassable();
    return m_pkCachePlot->IsImpassable();
}

// Linux XP2 RVA 0x2c924e0
bool Plot::IsImprovementPillaged() const {
    if (m_pkPlot) return m_pkPlot->IsImprovementPillaged();
    return m_pkCachePlot->IsImprovementPillaged();
}

// Linux XP2 RVA 0x2c92420
bool Plot::IsLake() const {
    if (m_pkPlot) return m_pkPlot->IsLake();
    return m_pkCachePlot->IsLake();
}

// Linux XP2 RVA 0x2c923c0
bool Plot::IsMountain() const {
    if (m_pkPlot) return m_pkPlot->IsMountain();
    return m_pkCachePlot->IsMountain();
}

// Linux XP2 RVA 0x2c924a0
bool Plot::IsNEOfCliff() const {
    if (m_pkPlot) return m_pkPlot->IsNEOfCliff();
    return m_pkCachePlot->IsNEOfCliff();
}

// Linux XP2 RVA 0x2c92640
bool Plot::IsNEOfRiver() const {
    if (m_pkPlot) return m_pkPlot->IsNEOfRiver();
    return m_pkCachePlot->IsNEOfRiver();
}

// Linux XP2 RVA 0x2c92460
bool Plot::IsNWOfCliff() const {
    if (m_pkPlot) return m_pkPlot->IsNWOfCliff();
    return m_pkCachePlot->IsNWOfCliff();
}

// Linux XP2 RVA 0x2c92680
bool Plot::IsNWOfRiver() const {
    if (m_pkPlot) return m_pkPlot->IsNWOfRiver();
    return m_pkCachePlot->IsNWOfRiver();
}

// Linux XP2 RVA 0x2c92440
bool Plot::IsRiver() const {
    if (m_pkPlot) return m_pkPlot->IsRiver();
    return m_pkCachePlot->IsRiver();
}

// Linux XP2 RVA 0x2c925e0
bool Plot::IsRoute() const {
    if (m_pkPlot) return m_pkPlot->IsRoute();
    return m_pkCachePlot->IsRoute();
}

// Linux XP2 RVA 0x2c92620
bool Plot::IsRoutePillaged() const {
    if (m_pkPlot) return m_pkPlot->IsRoutePillaged();
    return m_pkCachePlot->IsRoutePillaged();
}

// Linux XP2 RVA 0x2c92800
bool Plot::IsUnit() const {
    if (m_pkPlot) return m_pkPlot->IsUnit();
    return m_pkCachePlot->IsUnit();
}

// Linux XP2 RVA 0x2c92480
bool Plot::IsWOfCliff() const {
    if (m_pkPlot) return m_pkPlot->IsWOfCliff();
    return m_pkCachePlot->IsWOfCliff();
}

// Linux XP2 RVA 0x2c92660
bool Plot::IsWOfRiver() const {
    if (m_pkPlot) return m_pkPlot->IsWOfRiver();
    return m_pkCachePlot->IsWOfRiver();
}

// Linux XP2 RVA 0x2c923a0
bool Plot::IsWater() const {
    if (m_pkPlot) return m_pkPlot->IsWater();
    return m_pkCachePlot->IsWater();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c920c0
GameCore::PlotCoord Plot::GetLocation() const {
    return GameCore::PlotCoord((m_pkPlot ? m_pkPlot->GetX() : m_pkCachePlot->GetX()), (m_pkPlot ? m_pkPlot : m_pkCachePlot)->GetY());
}

// Linux XP2 RVA 0x2c92130
GameCore::PlayerTypes Plot::GetOwner() const {
    if (m_pkPlot) return m_pkPlot->GetOwner();
    return m_pkCachePlot->GetOwner();
}

// Linux XP2 RVA 0x2c92080
GameCore::FixedPoint Plot::GetYield(GameCore::YieldTypes eYieldType) const {
    return FixedPointT<8u>((m_pkPlot ? m_pkPlot->GetYield(eYieldType, static_cast<GameCore::PlayerTypes>(-1), false) : m_pkCachePlot->GetYield(eYieldType)));
}

// Linux XP2 RVA 0x2c92520
bool Plot::HasValidImprovement() const {
    if ((m_pkPlot ? m_pkPlot->GetImprovementType() : m_pkCachePlot->GetImprovementType()) != static_cast<GameCore::ImprovementTypes>(-1) && !((m_pkPlot ? m_pkPlot->IsImprovementPillaged() : m_pkCachePlot->IsImprovementPillaged()))) {
        auto& improvementDefinitions = GameCore::Definitions::GetImprovementDefinitions();
        auto* value = improvementDefinitions.Find(static_cast<unsigned int>((m_pkPlot ? m_pkPlot->GetImprovementType() : m_pkCachePlot->GetImprovementType())));
        if (value) return (!value->IsBarbarianCamp()) & ((m_pkPlot ? m_pkPlot->GetCityAttributes().GetDistrictType() : m_pkCachePlot->GetDistrictType()) == static_cast<GameCore::DistrictTypes>(-1));
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2c92700
bool Plot::IsRiverCrossing(GameCore::DirectionTypes eIndex) const {
    if (m_pkPlot) return m_pkPlot->IsRiverCrossing(eIndex);
    return m_pkCachePlot->IsRiverCrossing(eIndex);
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c921d0
const GameCore::Interfaces::IFeatureLayout1 * Plot::GetFeatureLayout() const {
    if (m_pkPlot) {
        auto* featureLayout = m_pkPlot->GetFeatureLayout();
        if (featureLayout) return new GameCore::Exports::FeatureLayout(const_cast<GameCore::Map::FeatureLayout *>(featureLayout));
        return nullptr;
    }
    if (m_pkCachePlot) {
        auto* featureLayout2 = m_pkCachePlot->GetFeatureLayout();
        if (featureLayout2) return new GameCore::Exports::FeatureLayout(const_cast<GameCore::Map::FeatureLayout *>(featureLayout2));
        return nullptr;
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c925c0
bool Plot::IsForcedWorkedState() const {
    if (m_pkPlot) return m_pkPlot->IsForcedWorkedState();
    return m_pkCachePlot->IsForcedWorkedState();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c92960
void Plot::ClearCachedProperties(uint hKey) {
    if (m_pkCachePlot) const_cast<GameCore::Cache::Map::Plot::Instance *>(m_pkCachePlot)->ClearCachedProperties(hKey);
}

// Linux XP2 RVA 0x2c92950
void Plot::SetCachedProperties(uint hKey, const GameCore::Interfaces::IPlot1::PropertyMap & kMap) {
    if (m_pkCachePlot) const_cast<GameCore::Cache::Map::Plot::Instance *>(m_pkCachePlot)->SetCachedProperties(hKey, kMap);
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

const GameCore::Interfaces::IMapFeature1 * Plot::GetFeature() const {
    if (m_pkPlot) return new GameCore::Exports::MapFeature(m_pkPlot->EditFeature());
    return new GameCore::Exports::MapFeature(GameCore::Map::Feature::Instance((GameCore::Map::Plot::Instance *)(m_pkCachePlot)));
}

const GameCore::Interfaces::IMapImprovement1 * Plot::GetImprovement() const {
    if (m_pkPlot) return new GameCore::Exports::MapImprovement(m_pkPlot->EditImprovement());
    return new GameCore::Exports::MapImprovement(GameCore::Map::Improvement::Instance((GameCore::Map::Plot::Instance *)(m_pkCachePlot)));
}

void Plot::Push(lua_State * L) const {
    GameCore::Lua::IMapPlot::Push(L, const_cast<GameCore::Cache::Map::Plot::Instance *>(m_pkCachePlot));
}

} // namespace GameCore::Exports
