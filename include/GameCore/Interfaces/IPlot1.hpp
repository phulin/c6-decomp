#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/api.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlot1 : public GameCore::Interfaces::ICvUnknown {
public:
    IPlot1();
    static ::Types::GUID GetInterfaceId();

    virtual GameCore::PlotCoord GetLocation() const = 0;
    virtual int GetIndex() const = 0;
    virtual GameCore::PlayerTypes GetOwner() const = 0;
    virtual GameCore::FixedPoint GetYield(GameCore::YieldTypes eYieldType) const = 0;
    virtual int GetAppeal() const = 0;
    virtual GameCore::FeatureTypes GetFeatureType() const = 0;
    virtual const GameCore::Interfaces::IMapFeature1 * GetFeature() const = 0;
    virtual const GameCore::Interfaces::IFeatureLayout1 * GetFeatureLayout() const = 0;
    virtual GameCore::ResourceTypes GetResourceType() const = 0;
    virtual GameCore::TerrainTypes GetTerrainType() const = 0;
    virtual const GameCore::Interfaces::IMapImprovement1 * GetImprovement() const = 0;
    virtual GameCore::ImprovementTypes GetImprovementType() const = 0;
    virtual GameCore::PlayerTypes GetImprovementOwner() const = 0;
    virtual bool IsWater() const = 0;
    virtual bool IsMountain() const = 0;
    virtual bool IsCanyon() const = 0;
    virtual bool IsImpassable() const = 0;
    virtual bool IsLake() const = 0;
    virtual bool IsRiver() const = 0;
    virtual bool IsNWOfCliff() const = 0;
    virtual bool IsWOfCliff() const = 0;
    virtual bool IsNEOfCliff() const = 0;
    virtual int GetWorkerCount() const = 0;
    virtual bool IsImprovementPillaged() const = 0;
    virtual bool HasSpecialImprovement() const = 0;
    virtual bool HasValidImprovement() const = 0;
    virtual bool IsForcedWorkedState() const = 0;
    virtual bool IsRoute() const = 0;
    virtual GameCore::RouteTypes GetRouteType() const = 0;
    virtual bool IsRoutePillaged() const = 0;
    virtual bool IsNEOfRiver() const = 0;
    virtual bool IsWOfRiver() const = 0;
    virtual bool IsNWOfRiver() const = 0;
    virtual GameCore::FlowDirectionTypes GetRiverEFlowDirection() const = 0;
    virtual GameCore::FlowDirectionTypes GetRiverSEFlowDirection() const = 0;
    virtual GameCore::FlowDirectionTypes GetRiverSWFlowDirection() const = 0;
    virtual bool IsRiverCrossing(GameCore::DirectionTypes eIndex) const = 0;
    virtual int GetRiverCrossingCount() const = 0;
    virtual GameCore::ContinentTypes GetContinentType() const = 0;
    virtual bool IsCity() const = 0;
    virtual bool IsDistrict() const = 0;
    virtual GameCore::Player::CityID GetCityID() const = 0;
    virtual GameCore::Player::DistrictID GetDistrictID() const = 0;
    virtual bool IsUnit() const = 0;
    virtual int GetUnitCount() const = 0;
    virtual void FillCache(GameCore::Map::Plot::Reflection::TerrainVis1 * pkData) const = 0;
    virtual void FillCache(GameCore::Map::Plot::Reflection::Constants1 * pkData) const = 0;
    virtual void FillCache(GameCore::Map::Plot::Reflection::Variants1 * pkData, bool bOnlyChanged) const = 0;
    virtual void FillCache(GameCore::Map::Plot::Reflection::CityAttributes1 * pkData, bool bOnlyChanged) const = 0;
    virtual const ::Data::TypedVariantKeyedContainer & GetDynamicProperties() const = 0;
    virtual const ::Data::TypedVariantKeyedContainer & GetDynamicProperties(GameCore::Map::Properties::Types eType) const = 0;
    virtual const ::Data::TypedVariantKeyedContainer & GetCachedProperties() const = 0;
    virtual const ::Data::TypedVariantKeyedContainer & GetCachedProperties(unsigned int hKey) const = 0;
    virtual void SetCachedProperties(unsigned int hKey, const ::Data::TypedVariantKeyedContainer & kMap) = 0;
    virtual void ClearCachedProperties(unsigned int hKey) = 0;
    virtual void Push(lua_State * L) const = 0;
};

} // namespace GameCore::Interfaces
