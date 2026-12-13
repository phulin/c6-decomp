#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::City::Trade
namespace GameCore::Cache::City {
class Trade {
public:
    // XP2 declaration 0x271b250
    ~Trade();
    // XP2 declaration 0x2720c30
    Trade(GameCore::Cache::City::Instance * pkParent);
private:
    using RoutesVector = eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>;
public:
    // XP2 declaration 0x2720c40
    void Initialize(const GameCore::City::Trade * pkCityTrade, bool bInitailizeChildObjects);
    // XP2 declaration 0x2720de0
    void Update(const GameCore::City::Trade * pkCityTrade, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2720e60
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData);
    // XP2 declaration 0x2720fb0
    GameCore::Cache::City::Instance * GetCity() const;
    // XP2 declaration 0x2720fc0
    bool HasActiveTradingPost(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2720fe0
    bool HasInactiveTradingPost(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2721000
    void GetOutgoingRoutes(GameCore::Cache::City::Trade::RoutesVector & kRoutes) const;
    // XP2 declaration 0x2721020
    void GetIncomingRoutes(GameCore::Cache::City::Trade::RoutesVector & kRoutes) const;
private:
    struct Values;
public:
    // XP2 declaration 0x2720c80
    static void Fill(const GameCore::City::Trade * pkCityTrade, GameCore::Cache::City::Trade::Values & kValues);
    // XP2 declaration 0x2720e10
    static void Check(const GameCore::City::Trade * pkCityTrade, const GameCore::Cache::City::Trade::Values & kValues);
    // XP2 declaration 0x2720ec0
    static void Fill(const GameCore::Trade::Route * pkRoute, GameCore::CityTrade::Reflection::CityRouteInfo1 & kValues);
protected:
    GameCore::Cache::City::Instance * m_pkParent;  // offset 0x0
    GameCore::Cache::City::Trade::Values m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::Trade::Values
namespace GameCore::Cache::City {
struct Trade::Values {
public:
    // XP2 declaration 0x2718500
    ~Values();
    // XP2 declaration 0x2721250
    GameCore::Cache::City::Trade::Values & operator=(const GameCore::Cache::City::Trade::Values &);
    GameCore::CityTrade::Reflection::Variants1 m_kVariants;  // offset 0x0
    GameCore::Cache::City::Trade::RoutesVector m_kOutgoingRoutes;  // offset 0x80
    GameCore::Cache::City::Trade::RoutesVector m_kIncomingRoutes;  // offset 0xa0
    // XP2 declaration 0x2720bc0
    Values();
};
}
#endif // XP2 scaffold
