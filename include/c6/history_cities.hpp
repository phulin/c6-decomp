#pragma once

#include "c6/history.hpp"

namespace c6::history {

struct CityPopulationChangedMomentDispatcher : Dispatcher {
    bool Initialize();
    void OnSignal(const found_city::Record*, Id delta) const;

#if 0 // XP2 scaffold
// GameCore::Game::History::CityPopulationChangedMomentDispatcher
public:
    // XP2 declaration 0x29f01e0
    CityPopulationChangedMomentDispatcher();
    // XP2 declaration 0x29ed610
    virtual ~CityPopulationChangedMomentDispatcher();  // virtual slot 0
#endif // XP2 scaffold
};

struct CityTransferredMomentDispatcher : Dispatcher {
    bool Initialize();
    void OnSignal(const found_city::Record*, Id recipient, Hash transfer) const;

#if 0 // XP2 scaffold
// GameCore::Game::History::CityTransferredMomentDispatcher
public:
    // XP2 declaration 0x29f07b0
    CityTransferredMomentDispatcher();
    // XP2 declaration 0x29ed650
    virtual ~CityTransferredMomentDispatcher();  // virtual slot 0
#endif // XP2 scaffold
};

struct DisloyalCityKeptMomentDispatcher : Dispatcher {
    bool Initialize();
    void OnSignal(Id player, const found_city::Record*) const;

#if 0 // XP2 scaffold
// GameCore::Game::History::DisloyalCityKeptMomentDispatcher
public:
    // XP2 declaration 0x29f1510
    DisloyalCityKeptMomentDispatcher();
    // XP2 declaration 0x29ed6f0
    virtual ~DisloyalCityKeptMomentDispatcher();  // virtual slot 0
#endif // XP2 scaffold
};

struct CityBuiltMomentDispatcher : Dispatcher {
    bool Initialize();
    void VisitWonder(const Map::Plot*, Id& feature) const;
    void VisitCity(const Map::Plot*, Id owner, NotificationTarget& nearby) const;
    void VisitRiver(const Map::Plot*, Id& river) const;
    void VisitVolcano(const Map::Plot*, Id& volcano) const;
    void OnSignal(const found_city::Record*, bool transfer) const;

#if 0 // XP2 scaffold
// GameCore::Game::History::CityBuiltMomentDispatcher
public:
    // XP2 declaration 0x29ef810
    CityBuiltMomentDispatcher();
    // XP2 declaration 0x29ed5d0
    virtual ~CityBuiltMomentDispatcher();  // virtual slot 0
#endif // XP2 scaffold
};

} // namespace c6::history
