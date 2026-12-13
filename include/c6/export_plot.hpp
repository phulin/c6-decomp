#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::Plot
namespace GameCore::Exports {
class Plot : public GameCore::Interfaces::IPlot1 {
public:
    // XP2 declaration 0x2c91f80
    Plot(GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2c91fc0
    Plot(const GameCore::Cache::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2c92000
    ~Plot();
    // XP2 declaration 0x2c92010
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c920c0
    virtual GameCore::PlotCoord GetLocation() const;  // virtual slot 2
    // XP2 declaration 0x2c92110
    virtual int GetIndex() const;  // virtual slot 3
    // XP2 declaration 0x2c92130
    virtual GameCore::PlayerTypes GetOwner() const;  // virtual slot 4
    // XP2 declaration 0x2c92080
    virtual GameCore::FixedPoint GetYield(GameCore::YieldTypes eYieldType) const;  // virtual slot 5
    // XP2 declaration 0x2c92150
    virtual int GetAppeal() const;  // virtual slot 6
    // XP2 declaration 0x2c92170
    virtual GameCore::ResourceTypes GetResourceType() const;  // virtual slot 10
    // XP2 declaration 0x2c92190
    virtual GameCore::FeatureTypes GetFeatureType() const;  // virtual slot 7
    // XP2 declaration 0x2c921b0
    virtual GameCore::TerrainTypes GetTerrainType() const;  // virtual slot 11
    // XP2 declaration 0x2c921d0
    virtual const GameCore::Interfaces::IFeatureLayout1 * GetFeatureLayout() const;  // virtual slot 9
    // XP2 declaration 0x2c92260
    virtual const GameCore::Interfaces::IMapFeature1 * GetFeature() const;  // virtual slot 8
    // XP2 declaration 0x2c922e0
    virtual const GameCore::Interfaces::IMapImprovement1 * GetImprovement() const;  // virtual slot 12
    // XP2 declaration 0x2c92360
    virtual GameCore::ImprovementTypes GetImprovementType() const;  // virtual slot 13
    // XP2 declaration 0x2c92380
    virtual GameCore::PlayerTypes GetImprovementOwner() const;  // virtual slot 14
    // XP2 declaration 0x2c923a0
    virtual bool IsWater() const;  // virtual slot 15
    // XP2 declaration 0x2c923c0
    virtual bool IsMountain() const;  // virtual slot 16
    // XP2 declaration 0x2c923e0
    virtual bool IsCanyon() const;  // virtual slot 17
    // XP2 declaration 0x2c92400
    virtual bool IsImpassable() const;  // virtual slot 18
    // XP2 declaration 0x2c92420
    virtual bool IsLake() const;  // virtual slot 19
    // XP2 declaration 0x2c92440
    virtual bool IsRiver() const;  // virtual slot 20
    // XP2 declaration 0x2c92460
    virtual bool IsNWOfCliff() const;  // virtual slot 21
    // XP2 declaration 0x2c92480
    virtual bool IsWOfCliff() const;  // virtual slot 22
    // XP2 declaration 0x2c924a0
    virtual bool IsNEOfCliff() const;  // virtual slot 23
    // XP2 declaration 0x2c924c0
    virtual int GetWorkerCount() const;  // virtual slot 24
    // XP2 declaration 0x2c924e0
    virtual bool IsImprovementPillaged() const;  // virtual slot 25
    // XP2 declaration 0x2c92500
    virtual bool HasSpecialImprovement() const;  // virtual slot 26
    // XP2 declaration 0x2c92520
    virtual bool HasValidImprovement() const;  // virtual slot 27
    // XP2 declaration 0x2c925c0
    virtual bool IsForcedWorkedState() const;  // virtual slot 28
    // XP2 declaration 0x2c925e0
    virtual bool IsRoute() const;  // virtual slot 29
    // XP2 declaration 0x2c92600
    virtual GameCore::RouteTypes GetRouteType() const;  // virtual slot 30
    // XP2 declaration 0x2c92620
    virtual bool IsRoutePillaged() const;  // virtual slot 31
    // XP2 declaration 0x2c92640
    virtual bool IsNEOfRiver() const;  // virtual slot 32
    // XP2 declaration 0x2c92660
    virtual bool IsWOfRiver() const;  // virtual slot 33
    // XP2 declaration 0x2c92680
    virtual bool IsNWOfRiver() const;  // virtual slot 34
    // XP2 declaration 0x2c926a0
    virtual GameCore::FlowDirectionTypes GetRiverEFlowDirection() const;  // virtual slot 35
    // XP2 declaration 0x2c926c0
    virtual GameCore::FlowDirectionTypes GetRiverSEFlowDirection() const;  // virtual slot 36
    // XP2 declaration 0x2c926e0
    virtual GameCore::FlowDirectionTypes GetRiverSWFlowDirection() const;  // virtual slot 37
    // XP2 declaration 0x2c92700
    virtual bool IsRiverCrossing(GameCore::DirectionTypes eIndex) const;  // virtual slot 38
    // XP2 declaration 0x2c92720
    virtual int GetRiverCrossingCount() const;  // virtual slot 39
    // XP2 declaration 0x2c92740
    virtual GameCore::ContinentTypes GetContinentType() const;  // virtual slot 40
    // XP2 declaration 0x2c92760
    virtual bool IsCity() const;  // virtual slot 41
    // XP2 declaration 0x2c92780
    virtual bool IsDistrict() const;  // virtual slot 42
    // XP2 declaration 0x2c927a0
    virtual GameCore::Player::CityID GetCityID() const;  // virtual slot 43
    // XP2 declaration 0x2c927d0
    virtual GameCore::Player::DistrictID GetDistrictID() const;  // virtual slot 44
    // XP2 declaration 0x2c92800
    virtual bool IsUnit() const;  // virtual slot 45
    // XP2 declaration 0x2c92820
    virtual int GetUnitCount() const;  // virtual slot 46
    // XP2 declaration 0x2c92840
    virtual void FillCache(GameCore::Map::Plot::Reflection::TerrainVis1 * pkData) const;  // virtual slot 47
    // XP2 declaration 0x2c92860
    virtual void FillCache(GameCore::Map::Plot::Reflection::Constants1 * pkData) const;  // virtual slot 48
    // XP2 declaration 0x2c92880
    virtual void FillCache(GameCore::Map::Plot::Reflection::Variants1 * pkData, bool bOnlyChanged) const;  // virtual slot 49
    // XP2 declaration 0x2c928a0
    virtual void FillCache(GameCore::Map::Plot::Reflection::CityAttributes1 * pkData, bool bOnlyChanged) const;  // virtual slot 50
    // XP2 declaration 0x2c928d0
    virtual const GameCore::Interfaces::IPlot1::PropertyMap & GetDynamicProperties() const;  // virtual slot 51
    // XP2 declaration 0x2c928f0
    virtual const GameCore::Interfaces::IPlot1::PropertyMap & GetDynamicProperties(GameCore::Map::Properties::Types eType) const;  // virtual slot 52
    // XP2 declaration 0x2c92910
    virtual const GameCore::Interfaces::IPlot1::PropertyMap & GetCachedProperties() const;  // virtual slot 53
    // XP2 declaration 0x2c92930
    virtual const GameCore::Interfaces::IPlot1::PropertyMap & GetCachedProperties(uint hKey) const;  // virtual slot 54
    // XP2 declaration 0x2c92950
    virtual void SetCachedProperties(uint hKey, const GameCore::Interfaces::IPlot1::PropertyMap & kMap);  // virtual slot 55
    // XP2 declaration 0x2c92960
    virtual void ClearCachedProperties(uint hKey);  // virtual slot 56
    // XP2 declaration 0x2c928c0
    virtual void Push(lua_State * L) const;  // virtual slot 57
protected:
    GameCore::Map::Plot::Instance * m_pkPlot;  // offset 0x8
    const GameCore::Cache::Map::Plot::Instance * m_pkCachePlot;  // offset 0x10
    // XP2 declaration 0x2c92070
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c929b0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c929c0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c91f60
    static void operator delete(void * p);
    // XP2 declaration 0x2c91f70
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
