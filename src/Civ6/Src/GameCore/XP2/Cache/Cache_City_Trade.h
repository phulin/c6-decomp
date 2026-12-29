#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City::EventStream { class Entry; }
namespace GameCore::Cache::City { class Instance; }
namespace GameCore::City { class Trade; }
namespace GameCore::Trade { class Route; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_CityTrade_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityTrade_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::City {

class Trade {
public:
    struct Values;
    using RoutesVector = eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1, eastl::allocator>;
    struct Values {
        GameCore::CityTrade::Reflection::Variants1 m_kVariants;
        GameCore::Cache::City::Trade::RoutesVector m_kOutgoingRoutes;
        GameCore::Cache::City::Trade::RoutesVector m_kIncomingRoutes;
        // XP2 declaration 0x2720bc0
        Values();
    };
protected:
    GameCore::Cache::City::Instance * m_pkParent;
    GameCore::Cache::City::Trade::Values m_kValues;
public:
    // XP2 declaration 0x2720c30
    Trade(GameCore::Cache::City::Instance * pkParent);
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
    // XP2 declaration 0x2720c80
    static void Fill(const GameCore::City::Trade * pkCityTrade, GameCore::Cache::City::Trade::Values & kValues);
    // XP2 declaration 0x2720e10
    static void Check(const GameCore::City::Trade * pkCityTrade, const GameCore::Cache::City::Trade::Values & kValues);
    // XP2 declaration 0x2720ec0
    static void Fill(const GameCore::Trade::Route * pkRoute, GameCore::CityTrade::Reflection::CityRouteInfo1 & kValues);
};

} // namespace GameCore::Cache::City
