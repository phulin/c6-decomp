#pragma once

#include "XP2/Types.hpp"
#include <array>
#include "GameCore/CityTrade/Reflection/CityRouteInfo1.hpp"
#include <EASTL/vector.h>

namespace GameCore::CityTrade::Reflection {
struct Variants1 {
    std::array<bool, 64> m_bActiveTradingPosts;
    std::array<bool, 64> m_bInactiveTradingPosts;
};
}

namespace Simulation::Initialization { struct Initializer; }

namespace GameCore::Cache::City {

// Implicit special members.
// Linux XP2 RVA 0x271b250
class Trade {
public:
    using RoutesVector = eastl::vector<GameCore::CityTrade::Reflection::CityRouteInfo1>;

    // Implicit special members.
    // Linux XP2 RVA 0x2718500 0x2721250
    class Values {
    public:
        Values();
        GameCore::CityTrade::Reflection::Variants1 m_kVariants;  // 0x0
        RoutesVector m_kOutgoingRoutes;  // 0x80
        RoutesVector m_kIncomingRoutes;  // 0xa0
    };

    Trade(GameCore::Cache::City::Instance * pkParent);
    void Initialize(const GameCore::City::Trade* city, bool, GameCore::Trade::Manager& trade, const Simulation::Initialization::Initializer& players);
    // DWARF: static void Fill(const GameCore::City::Trade * pkCityTrade, GameCore::Cache::City::Trade::Values & kValues);
    static void Fill(const GameCore::City::Trade* city, Values& values, GameCore::Trade::Manager& trade, const Simulation::Initialization::Initializer& players);
    void Update(const GameCore::City::Trade* city, bool, bool syncCheck, GameCore::Trade::Manager& trade, const Simulation::Initialization::Initializer& players);
    // DWARF: static void Check(const GameCore::City::Trade * pkCityTrade, const GameCore::Cache::City::Trade::Values & kValues);
    static void Check(const GameCore::City::Trade* city, const Values&, GameCore::Trade::Manager& trade, const Simulation::Initialization::Initializer& players);
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData);
    static void Fill(const GameCore::Trade::Route* route, GameCore::CityTrade::Reflection::CityRouteInfo1& values, GameCore::Trade::Manager& trade);
    GameCore::Cache::City::Instance * GetCity() const;
    bool HasActiveTradingPost(GameCore::PlayerTypes ePlayer) const;
    bool HasInactiveTradingPost(GameCore::PlayerTypes ePlayer) const;
    // DWARF: void GetOutgoingRoutes(GameCore::Cache::City::Trade::RoutesVector & kRoutes) const;
    void GetOutgoingRoutes(RoutesVector & kRoutes) const;
    // DWARF: void GetIncomingRoutes(GameCore::Cache::City::Trade::RoutesVector & kRoutes) const;
    void GetIncomingRoutes(RoutesVector & kRoutes) const;
private:
    GameCore::Cache::City::Instance * m_pkParent;  // 0x0
    Values m_kValues;  // 0x8
};

} // namespace GameCore::Cache::City
