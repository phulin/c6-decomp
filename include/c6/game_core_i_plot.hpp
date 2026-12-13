#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IPlot1
namespace GameCore::Interfaces {
class IPlot1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c92970
    IPlot1();
private:
    using PropertyMap = Data::TypedVariantKeyedContainer;
public:
    // XP2 declaration 0x2c92990
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual GameCore::PlotCoord GetLocation() const = 0;  // virtual slot 2
    // No separate body
    virtual int GetIndex() const = 0;  // virtual slot 3
    // No separate body
    virtual GameCore::PlayerTypes GetOwner() const = 0;  // virtual slot 4
    // No separate body
    virtual GameCore::FixedPoint GetYield(GameCore::YieldTypes) const = 0;  // virtual slot 5
    // No separate body
    virtual int GetAppeal() const = 0;  // virtual slot 6
    // No separate body
    virtual GameCore::FeatureTypes GetFeatureType() const = 0;  // virtual slot 7
    // No separate body
    virtual const GameCore::Interfaces::IMapFeature1 * GetFeature() const = 0;  // virtual slot 8
    // No separate body
    virtual const GameCore::Interfaces::IFeatureLayout1 * GetFeatureLayout() const = 0;  // virtual slot 9
    // No separate body
    virtual GameCore::ResourceTypes GetResourceType() const = 0;  // virtual slot 10
    // No separate body
    virtual GameCore::TerrainTypes GetTerrainType() const = 0;  // virtual slot 11
    // No separate body
    virtual const GameCore::Interfaces::IMapImprovement1 * GetImprovement() const = 0;  // virtual slot 12
    // No separate body
    virtual GameCore::ImprovementTypes GetImprovementType() const = 0;  // virtual slot 13
    // No separate body
    virtual GameCore::PlayerTypes GetImprovementOwner() const = 0;  // virtual slot 14
    // No separate body
    virtual bool IsWater() const = 0;  // virtual slot 15
    // No separate body
    virtual bool IsMountain() const = 0;  // virtual slot 16
    // No separate body
    virtual bool IsCanyon() const = 0;  // virtual slot 17
    // No separate body
    virtual bool IsImpassable() const = 0;  // virtual slot 18
    // No separate body
    virtual bool IsLake() const = 0;  // virtual slot 19
    // No separate body
    virtual bool IsRiver() const = 0;  // virtual slot 20
    // No separate body
    virtual bool IsNWOfCliff() const = 0;  // virtual slot 21
    // No separate body
    virtual bool IsWOfCliff() const = 0;  // virtual slot 22
    // No separate body
    virtual bool IsNEOfCliff() const = 0;  // virtual slot 23
    // No separate body
    virtual int GetWorkerCount() const = 0;  // virtual slot 24
    // No separate body
    virtual bool IsImprovementPillaged() const = 0;  // virtual slot 25
    // No separate body
    virtual bool HasSpecialImprovement() const = 0;  // virtual slot 26
    // No separate body
    virtual bool HasValidImprovement() const = 0;  // virtual slot 27
    // No separate body
    virtual bool IsForcedWorkedState() const = 0;  // virtual slot 28
    // No separate body
    virtual bool IsRoute() const = 0;  // virtual slot 29
    // No separate body
    virtual GameCore::RouteTypes GetRouteType() const = 0;  // virtual slot 30
    // No separate body
    virtual bool IsRoutePillaged() const = 0;  // virtual slot 31
    // No separate body
    virtual bool IsNEOfRiver() const = 0;  // virtual slot 32
    // No separate body
    virtual bool IsWOfRiver() const = 0;  // virtual slot 33
    // No separate body
    virtual bool IsNWOfRiver() const = 0;  // virtual slot 34
    // No separate body
    virtual GameCore::FlowDirectionTypes GetRiverEFlowDirection() const = 0;  // virtual slot 35
    // No separate body
    virtual GameCore::FlowDirectionTypes GetRiverSEFlowDirection() const = 0;  // virtual slot 36
    // No separate body
    virtual GameCore::FlowDirectionTypes GetRiverSWFlowDirection() const = 0;  // virtual slot 37
    // No separate body
    virtual bool IsRiverCrossing(GameCore::DirectionTypes) const = 0;  // virtual slot 38
    // No separate body
    virtual int GetRiverCrossingCount() const = 0;  // virtual slot 39
    // No separate body
    virtual GameCore::ContinentTypes GetContinentType() const = 0;  // virtual slot 40
    // No separate body
    virtual bool IsCity() const = 0;  // virtual slot 41
    // No separate body
    virtual bool IsDistrict() const = 0;  // virtual slot 42
    // No separate body
    virtual GameCore::Player::CityID GetCityID() const = 0;  // virtual slot 43
    // No separate body
    virtual GameCore::Player::DistrictID GetDistrictID() const = 0;  // virtual slot 44
    // No separate body
    virtual bool IsUnit() const = 0;  // virtual slot 45
    // No separate body
    virtual int GetUnitCount() const = 0;  // virtual slot 46
    // No separate body
    virtual void FillCache(GameCore::Map::Plot::Reflection::TerrainVis1 *) const = 0;  // virtual slot 47
    // No separate body
    virtual void FillCache(GameCore::Map::Plot::Reflection::Constants1 *) const = 0;  // virtual slot 48
    // No separate body
    virtual void FillCache(GameCore::Map::Plot::Reflection::Variants1 *, bool) const = 0;  // virtual slot 49
    // No separate body
    virtual void FillCache(GameCore::Map::Plot::Reflection::CityAttributes1 *, bool) const = 0;  // virtual slot 50
    // No separate body
    virtual const GameCore::Interfaces::IPlot1::PropertyMap & GetDynamicProperties() const = 0;  // virtual slot 51
    // No separate body
    virtual const GameCore::Interfaces::IPlot1::PropertyMap & GetDynamicProperties(GameCore::Map::Properties::Types) const = 0;  // virtual slot 52
    // No separate body
    virtual const GameCore::Interfaces::IPlot1::PropertyMap & GetCachedProperties() const = 0;  // virtual slot 53
    // No separate body
    virtual const GameCore::Interfaces::IPlot1::PropertyMap & GetCachedProperties(uint) const = 0;  // virtual slot 54
    // No separate body
    virtual void SetCachedProperties(uint, const GameCore::Interfaces::IPlot1::PropertyMap &) = 0;  // virtual slot 55
    // No separate body
    virtual void ClearCachedProperties(uint) = 0;  // virtual slot 56
    // No separate body
    virtual void Push(lua_State *) const = 0;  // virtual slot 57
};
}
#endif // XP2 scaffold
