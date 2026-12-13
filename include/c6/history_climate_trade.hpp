#pragma once

#include "c6/history.hpp"

namespace c6::history {

struct CoastalFloodMitigated : Dispatcher {
    bool Initialize();
    void OnSignal(WorkerCityID, Id lowland) const;

#if 0 // XP2 scaffold
// GameCore::Game::History::CoastalFloodMitigated
public:
    // XP2 declaration 0x29f0c90
    CoastalFloodMitigated();
    // XP2 declaration 0x29ed690
    virtual ~CoastalFloodMitigated();  // virtual slot 0
#endif // XP2 scaffold
};

struct RiverFloodMitigated : Dispatcher {
    bool Initialize();
    void OnSignal(Id player, Id river, Id event) const;

#if 0 // XP2 scaffold
// GameCore::Game::History::RiverFloodMitigated
public:
    // XP2 declaration 0x29f31c0
    RiverFloodMitigated();
    // XP2 declaration 0x29ed8b0
    virtual ~RiverFloodMitigated();  // virtual slot 0
#endif // XP2 scaffold
};

struct RandomEventSeaLevelDispatcher : Dispatcher {
    bool Initialize();
    void OnSignal(Id event) const;

#if 0 // XP2 scaffold
// GameCore::Game::History::RandomEventSeaLevelDispatcher
public:
    // XP2 declaration 0x29f2bf0
    RandomEventSeaLevelDispatcher();
    // XP2 declaration 0x29ed870
    virtual ~RandomEventSeaLevelDispatcher();  // virtual slot 0
#endif // XP2 scaffold
};

struct CityPowerGeneratedFromResource : Dispatcher {
    bool Initialize();
    void OnSignal(const found_city::Record*, Id resource) const;

#if 0 // XP2 scaffold
// GameCore::Game::History::CityPowerGeneratedFromResource
public:
    // XP2 declaration 0x29f0450
    CityPowerGeneratedFromResource();
    // XP2 declaration 0x29ed630
    virtual ~CityPowerGeneratedFromResource();  // virtual slot 0
#endif // XP2 scaffold
};

struct TradingPostChangedDispatcher : Dispatcher {
    bool Initialize();
    void OnSignal(const found_city::Record&, Id player, bool constructed) const;

#if 0 // XP2 scaffold
// GameCore::Game::History::TradingPostChangedDispatcher
public:
    // XP2 declaration 0x29f39f0
    TradingPostChangedDispatcher();
    // XP2 declaration 0x29ed910
    virtual ~TradingPostChangedDispatcher();  // virtual slot 0
#endif // XP2 scaffold
};

struct RouteChangedDispatched : Dispatcher {
    Id railroad = -1;
    bool Initialize();
    void OnSignal(PlotCoord location, Id route, Id player) const;

#if 0 // XP2 scaffold
// GameCore::Game::History::RouteChangedDispatched
public:
    // XP2 declaration 0x29f3520
    RouteChangedDispatched();
    // XP2 declaration 0x29ed8d0
    virtual ~RouteChangedDispatched();  // virtual slot 0
#endif // XP2 scaffold
};

} // namespace c6::history
