#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/api.hpp"
#include "GameCore/Interfaces/IPlot1.hpp"

namespace GameCore::Exports {

class Plot : public GameCore::Interfaces::IPlot1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    Plot(GameCore::Map::Plot::Instance * pkPlot);
    Plot(const GameCore::Cache::Map::Plot::Instance * pkPlot);
    ~Plot();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c92080
    GameCore::FixedPoint GetYield(GameCore::YieldTypes eYieldType) const override;
    // XP2 declaration 0x2c920c0
    GameCore::PlotCoord GetLocation() const override;
    // XP2 declaration 0x2c92110
    int GetIndex() const override;
    // XP2 declaration 0x2c92130
    GameCore::PlayerTypes GetOwner() const override;
    // XP2 declaration 0x2c92150
    int GetAppeal() const override;
    // XP2 declaration 0x2c92170
    GameCore::ResourceTypes GetResourceType() const override;
    // XP2 declaration 0x2c92190
    GameCore::FeatureTypes GetFeatureType() const override;
    // XP2 declaration 0x2c921b0
    GameCore::TerrainTypes GetTerrainType() const override;
    // XP2 declaration 0x2c921d0
    const GameCore::Interfaces::IFeatureLayout1 * GetFeatureLayout() const override;
    // XP2 declaration 0x2c92260
    const GameCore::Interfaces::IMapFeature1 * GetFeature() const override;
    // XP2 declaration 0x2c922e0
    const GameCore::Interfaces::IMapImprovement1 * GetImprovement() const override;
    // XP2 declaration 0x2c92360
    GameCore::ImprovementTypes GetImprovementType() const override;
    // XP2 declaration 0x2c92380
    GameCore::PlayerTypes GetImprovementOwner() const override;
    // XP2 declaration 0x2c923a0
    bool IsWater() const override;
    // XP2 declaration 0x2c923c0
    bool IsMountain() const override;
    // XP2 declaration 0x2c923e0
    bool IsCanyon() const override;
    // XP2 declaration 0x2c92400
    bool IsImpassable() const override;
    // XP2 declaration 0x2c92420
    bool IsLake() const override;
    // XP2 declaration 0x2c92440
    bool IsRiver() const override;
    // XP2 declaration 0x2c92460
    bool IsNWOfCliff() const override;
    // XP2 declaration 0x2c92480
    bool IsWOfCliff() const override;
    // XP2 declaration 0x2c924a0
    bool IsNEOfCliff() const override;
    // XP2 declaration 0x2c924c0
    int GetWorkerCount() const override;
    // XP2 declaration 0x2c924e0
    bool IsImprovementPillaged() const override;
    // XP2 declaration 0x2c92500
    bool HasSpecialImprovement() const override;
    // XP2 declaration 0x2c92520
    bool HasValidImprovement() const override;
    // XP2 declaration 0x2c925c0
    bool IsForcedWorkedState() const override;
    // XP2 declaration 0x2c925e0
    bool IsRoute() const override;
    // XP2 declaration 0x2c92600
    GameCore::RouteTypes GetRouteType() const override;
    // XP2 declaration 0x2c92620
    bool IsRoutePillaged() const override;
    // XP2 declaration 0x2c92640
    bool IsNEOfRiver() const override;
    // XP2 declaration 0x2c92660
    bool IsWOfRiver() const override;
    // XP2 declaration 0x2c92680
    bool IsNWOfRiver() const override;
    // XP2 declaration 0x2c926a0
    GameCore::FlowDirectionTypes GetRiverEFlowDirection() const override;
    // XP2 declaration 0x2c926c0
    GameCore::FlowDirectionTypes GetRiverSEFlowDirection() const override;
    // XP2 declaration 0x2c926e0
    GameCore::FlowDirectionTypes GetRiverSWFlowDirection() const override;
    // XP2 declaration 0x2c92700
    bool IsRiverCrossing(GameCore::DirectionTypes eIndex) const override;
    // XP2 declaration 0x2c92720
    int GetRiverCrossingCount() const override;
    // XP2 declaration 0x2c92740
    GameCore::ContinentTypes GetContinentType() const override;
    // XP2 declaration 0x2c92760
    bool IsCity() const override;
    // XP2 declaration 0x2c92780
    bool IsDistrict() const override;
    // XP2 declaration 0x2c927a0
    GameCore::Player::CityID GetCityID() const override;
    // XP2 declaration 0x2c927d0
    GameCore::Player::DistrictID GetDistrictID() const override;
    // XP2 declaration 0x2c92800
    bool IsUnit() const override;
    // XP2 declaration 0x2c92820
    int GetUnitCount() const override;
    // XP2 declaration 0x2c92840
    void FillCache(GameCore::Map::Plot::Reflection::TerrainVis1 * pkData) const override;
    // XP2 declaration 0x2c92860
    void FillCache(GameCore::Map::Plot::Reflection::Constants1 * pkData) const override;
    // XP2 declaration 0x2c92880
    void FillCache(GameCore::Map::Plot::Reflection::Variants1 * pkData, bool bOnlyChanged) const override;
    // XP2 declaration 0x2c928a0
    void FillCache(GameCore::Map::Plot::Reflection::CityAttributes1 * pkData, bool bOnlyChanged) const override;
    // XP2 declaration 0x2c928c0
    // DWARF: virtual void Push(lua_State * L) const;
    void Push(lua_State * L) const override;
    // XP2 declaration 0x2c928d0
    // DWARF: virtual const GameCore::Interfaces::IPlot1::PropertyMap & GetDynamicProperties() const;
    const ::Data::TypedVariantKeyedContainer & GetDynamicProperties() const override;
    // XP2 declaration 0x2c928f0
    // DWARF: virtual const GameCore::Interfaces::IPlot1::PropertyMap & GetDynamicProperties(GameCore::Map::Properties::Types eType) const;
    const ::Data::TypedVariantKeyedContainer & GetDynamicProperties(GameCore::Map::Properties::Types eType) const override;
    // XP2 declaration 0x2c92910
    // DWARF: virtual const GameCore::Interfaces::IPlot1::PropertyMap & GetCachedProperties() const;
    const ::Data::TypedVariantKeyedContainer & GetCachedProperties() const override;
    // XP2 declaration 0x2c92930
    // DWARF: virtual const GameCore::Interfaces::IPlot1::PropertyMap & GetCachedProperties(uint hKey) const;
    const ::Data::TypedVariantKeyedContainer & GetCachedProperties(unsigned int hKey) const override;
    // XP2 declaration 0x2c92950
    // DWARF: virtual void SetCachedProperties(uint hKey, const GameCore::Interfaces::IPlot1::PropertyMap & kMap);
    void SetCachedProperties(unsigned int hKey, const ::Data::TypedVariantKeyedContainer & kMap) override;
    // XP2 declaration 0x2c92960
    void ClearCachedProperties(unsigned int hKey) override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::Map::Plot::Instance * m_pkPlot;  // 0x8
    const GameCore::Cache::Map::Plot::Instance * m_pkCachePlot;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
