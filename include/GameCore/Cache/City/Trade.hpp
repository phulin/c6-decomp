#pragma once

#include "xp2/types.hpp"
#include "GameCore/CityTrade/Reflection/CityRouteInfo1.hpp"
#include <EASTL/vector.h>

namespace GameCore::Cache::City {

class Trade {
public:
    using RoutesVector = eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1>;

    class Values {
    public:
        // XP2 declaration 0x2718500
        ~Values();
        // XP2 declaration 0x2720bc0
        Values();
        // XP2 declaration 0x2721250
        Trade::Values & operator=(const Trade::Values &);
    private:
        GameCore::CityTrade::Reflection::Variants1 m_kVariants;  // 0x0
        RoutesVector m_kOutgoingRoutes;  // 0x80
        RoutesVector m_kIncomingRoutes;  // 0xa0
    };

    // XP2 declaration 0x271b250
    ~Trade();
    // XP2 declaration 0x2720c30
    Trade(GameCore::Cache::City::Instance * pkParent);
    // XP2 declaration 0x2720c40
    void Initialize(const GameCore::City::Trade * pkCityTrade, bool bInitailizeChildObjects);
    // XP2 declaration 0x2720c80
    // DWARF: static void Fill(const GameCore::City::Trade * pkCityTrade, GameCore::Cache::City::Trade::Values & kValues);
    static void Fill(const GameCore::City::Trade * pkCityTrade, Values & kValues);
    // XP2 declaration 0x2720de0
    void Update(const GameCore::City::Trade * pkCityTrade, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2720e10
    // DWARF: static void Check(const GameCore::City::Trade * pkCityTrade, const GameCore::Cache::City::Trade::Values & kValues);
    static void Check(const GameCore::City::Trade * pkCityTrade, const Values & kValues);
    // XP2 declaration 0x2720e60
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData);
    // XP2 declaration 0x2720ec0
    static void Fill(const GameCore::Trade::Route * pkRoute, GameCore::CityTrade::Reflection::CityRouteInfo1 & kValues);
    GameCore::Cache::City::Instance * GetCity() const;
    // XP2 declaration 0x2720fc0
    bool HasActiveTradingPost(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2720fe0
    bool HasInactiveTradingPost(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2721000
    // DWARF: void GetOutgoingRoutes(GameCore::Cache::City::Trade::RoutesVector & kRoutes) const;
    void GetOutgoingRoutes(RoutesVector & kRoutes) const;
    // XP2 declaration 0x2721020
    // DWARF: void GetIncomingRoutes(GameCore::Cache::City::Trade::RoutesVector & kRoutes) const;
    void GetIncomingRoutes(RoutesVector & kRoutes) const;
private:
    GameCore::Cache::City::Instance * m_pkParent;  // 0x0
    Values m_kValues;  // 0x8
};

} // namespace GameCore::Cache::City
