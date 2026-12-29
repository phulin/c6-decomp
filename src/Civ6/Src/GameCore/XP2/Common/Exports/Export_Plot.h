#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Map::Plot { class Instance; }
namespace GameCore::Interfaces { class IFeatureLayout1; }
namespace GameCore::Interfaces { class IMapFeature1; }
namespace GameCore::Interfaces { class IMapImprovement1; }
namespace GameCore::Map::Plot { class Instance; }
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlot.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class Plot : public GameCore::Interfaces::IPlot1 {
protected:
    GameCore::Map::Plot::Instance * m_pkPlot;
    const GameCore::Cache::Map::Plot::Instance * m_pkCachePlot;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c91f80
    Plot(GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2c91fc0
    Plot(const GameCore::Cache::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2c92000
    ~Plot();
    // XP2 declaration 0x2c92010
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c920c0
    virtual GameCore::PlotCoord GetLocation() const;
    // XP2 declaration 0x2c92110
    virtual int GetIndex() const;
    // XP2 declaration 0x2c92130
    virtual GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x2c92080
    virtual GameCore::FixedPoint GetYield(GameCore::YieldTypes eYieldType) const;
    // XP2 declaration 0x2c92150
    virtual int GetAppeal() const;
    // XP2 declaration 0x2c92170
    virtual GameCore::ResourceTypes GetResourceType() const;
    // XP2 declaration 0x2c92190
    virtual GameCore::FeatureTypes GetFeatureType() const;
    // XP2 declaration 0x2c921b0
    virtual GameCore::TerrainTypes GetTerrainType() const;
    // XP2 declaration 0x2c921d0
    virtual const GameCore::Interfaces::IFeatureLayout1 * GetFeatureLayout() const;
    // XP2 declaration 0x2c92260
    virtual const GameCore::Interfaces::IMapFeature1 * GetFeature() const;
    // XP2 declaration 0x2c922e0
    virtual const GameCore::Interfaces::IMapImprovement1 * GetImprovement() const;
    // XP2 declaration 0x2c92360
    virtual GameCore::ImprovementTypes GetImprovementType() const;
    // XP2 declaration 0x2c92380
    virtual GameCore::PlayerTypes GetImprovementOwner() const;
    // XP2 declaration 0x2c923a0
    virtual bool IsWater() const;
    // XP2 declaration 0x2c923c0
    virtual bool IsMountain() const;
    // XP2 declaration 0x2c923e0
    virtual bool IsCanyon() const;
    // XP2 declaration 0x2c92400
    virtual bool IsImpassable() const;
    // XP2 declaration 0x2c92420
    virtual bool IsLake() const;
    // XP2 declaration 0x2c92440
    virtual bool IsRiver() const;
    // XP2 declaration 0x2c92460
    virtual bool IsNWOfCliff() const;
    // XP2 declaration 0x2c92480
    virtual bool IsWOfCliff() const;
    // XP2 declaration 0x2c924a0
    virtual bool IsNEOfCliff() const;
    // XP2 declaration 0x2c924c0
    virtual int GetWorkerCount() const;
    // XP2 declaration 0x2c924e0
    virtual bool IsImprovementPillaged() const;
    // XP2 declaration 0x2c92500
    virtual bool HasSpecialImprovement() const;
    // XP2 declaration 0x2c92520
    virtual bool HasValidImprovement() const;
    // XP2 declaration 0x2c925c0
    virtual bool IsForcedWorkedState() const;
    // XP2 declaration 0x2c925e0
    virtual bool IsRoute() const;
    // XP2 declaration 0x2c92600
    virtual GameCore::RouteTypes GetRouteType() const;
    // XP2 declaration 0x2c92620
    virtual bool IsRoutePillaged() const;
    // XP2 declaration 0x2c92640
    virtual bool IsNEOfRiver() const;
    // XP2 declaration 0x2c92660
    virtual bool IsWOfRiver() const;
    // XP2 declaration 0x2c92680
    virtual bool IsNWOfRiver() const;
    // XP2 declaration 0x2c926a0
    virtual GameCore::FlowDirectionTypes GetRiverEFlowDirection() const;
    // XP2 declaration 0x2c926c0
    virtual GameCore::FlowDirectionTypes GetRiverSEFlowDirection() const;
    // XP2 declaration 0x2c926e0
    virtual GameCore::FlowDirectionTypes GetRiverSWFlowDirection() const;
    // XP2 declaration 0x2c92700
    virtual bool IsRiverCrossing(GameCore::DirectionTypes eIndex) const;
    // XP2 declaration 0x2c92720
    virtual int GetRiverCrossingCount() const;
    // XP2 declaration 0x2c92740
    virtual GameCore::ContinentTypes GetContinentType() const;
    // XP2 declaration 0x2c92760
    virtual bool IsCity() const;
    // XP2 declaration 0x2c92780
    virtual bool IsDistrict() const;
    // XP2 declaration 0x2c927a0
    virtual GameCore::Player::CityID GetCityID() const;
    // XP2 declaration 0x2c927d0
    virtual GameCore::Player::DistrictID GetDistrictID() const;
    // XP2 declaration 0x2c92800
    virtual bool IsUnit() const;
    // XP2 declaration 0x2c92820
    virtual int GetUnitCount() const;
    // XP2 declaration 0x2c92840
    virtual void FillCache(GameCore::Map::Plot::Reflection::TerrainVis1 * pkData) const;
    // XP2 declaration 0x2c92860
    virtual void FillCache(GameCore::Map::Plot::Reflection::Constants1 * pkData) const;
    // XP2 declaration 0x2c92880
    virtual void FillCache(GameCore::Map::Plot::Reflection::Variants1 * pkData, bool bOnlyChanged) const;
    // XP2 declaration 0x2c928a0
    virtual void FillCache(GameCore::Map::Plot::Reflection::CityAttributes1 * pkData, bool bOnlyChanged) const;
    // XP2 declaration 0x2c928d0
    virtual const GameCore::Interfaces::IPlot1::PropertyMap & GetDynamicProperties() const;
    // XP2 declaration 0x2c928f0
    virtual const GameCore::Interfaces::IPlot1::PropertyMap & GetDynamicProperties(GameCore::Map::Properties::Types eType) const;
    // XP2 declaration 0x2c92910
    virtual const GameCore::Interfaces::IPlot1::PropertyMap & GetCachedProperties() const;
    // XP2 declaration 0x2c92930
    virtual const GameCore::Interfaces::IPlot1::PropertyMap & GetCachedProperties(uint hKey) const;
    // XP2 declaration 0x2c92950
    virtual void SetCachedProperties(uint hKey, const GameCore::Interfaces::IPlot1::PropertyMap & kMap);
    // XP2 declaration 0x2c92960
    virtual void ClearCachedProperties(uint hKey);
    // XP2 declaration 0x2c928c0
    virtual void Push(lua_State * L) const;
protected:
    // XP2 declaration 0x2c92070
    virtual void Destroy();
    // XP2 declaration 0x2c929b0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c929c0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c91f60
    static void operator delete(void * p);
    // XP2 declaration 0x2c91f70
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports
