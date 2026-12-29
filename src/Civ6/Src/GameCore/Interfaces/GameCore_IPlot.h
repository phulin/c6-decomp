#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }
namespace GameCore::Interfaces { class IFeatureLayout1; }
namespace GameCore::Interfaces { class IMapFeature1; }
namespace GameCore::Interfaces { class IMapImprovement1; }
namespace GameCore::Map::Plot::Reflection { struct CityAttributes1; }
namespace GameCore::Map::Plot::Reflection { struct Constants1; }
namespace GameCore::Map::Plot::Reflection { struct TerrainVis1; }
namespace GameCore::Map::Plot::Reflection { struct Variants1; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class DistrictID; }
namespace GameCore { struct PlotCoord; }
struct lua_State;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

class IPlot1 : public GameCore::Interfaces::ICvUnknown {
public:
    using PropertyMap = ::Data::TypedVariantKeyedContainer;
    // XP2 declaration 0x2c92990
    static ::Types::GUID GetInterfaceId();
    virtual GameCore::PlotCoord GetLocation() const = 0;
    virtual int GetIndex() const = 0;
    virtual GameCore::PlayerTypes GetOwner() const = 0;
    virtual GameCore::FixedPoint GetYield(GameCore::YieldTypes) const = 0;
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
    virtual bool IsRiverCrossing(GameCore::DirectionTypes) const = 0;
    virtual int GetRiverCrossingCount() const = 0;
    virtual GameCore::ContinentTypes GetContinentType() const = 0;
    virtual bool IsCity() const = 0;
    virtual bool IsDistrict() const = 0;
    virtual GameCore::Player::CityID GetCityID() const = 0;
    virtual GameCore::Player::DistrictID GetDistrictID() const = 0;
    virtual bool IsUnit() const = 0;
    virtual int GetUnitCount() const = 0;
    virtual void FillCache(GameCore::Map::Plot::Reflection::TerrainVis1 *) const = 0;
    virtual void FillCache(GameCore::Map::Plot::Reflection::Constants1 *) const = 0;
    virtual void FillCache(GameCore::Map::Plot::Reflection::Variants1 *, bool) const = 0;
    virtual void FillCache(GameCore::Map::Plot::Reflection::CityAttributes1 *, bool) const = 0;
    virtual const GameCore::Interfaces::IPlot1::PropertyMap & GetDynamicProperties() const = 0;
    virtual const GameCore::Interfaces::IPlot1::PropertyMap & GetDynamicProperties(GameCore::Map::Properties::Types) const = 0;
    virtual const GameCore::Interfaces::IPlot1::PropertyMap & GetCachedProperties() const = 0;
    virtual const GameCore::Interfaces::IPlot1::PropertyMap & GetCachedProperties(uint) const = 0;
    virtual void SetCachedProperties(uint, const GameCore::Interfaces::IPlot1::PropertyMap &) = 0;
    virtual void ClearCachedProperties(uint) = 0;
    virtual void Push(lua_State *) const = 0;
};

} // namespace GameCore::Interfaces
