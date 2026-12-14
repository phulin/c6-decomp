#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Game::History {

struct CoastalFloodMitigated : IHistoricMomentDispatcher {
    bool Initialize();
    void OnSignal(Simulation::WorkerCityID, Simulation::History::Id lowland) const;

public:
    // XP2 declaration 0x29ed690
    void Destruct();
    // XP2 declaration 0x29f0c90
    static void Construct();
};

struct RiverFloodMitigated : IHistoricMomentDispatcher {
    bool Initialize();
    void OnSignal(Simulation::History::Id player, Simulation::History::Id river, Simulation::History::Id event) const;

public:
    // XP2 declaration 0x29ed8b0
    void Destruct();
    // XP2 declaration 0x29f31c0
    static void Construct();
};

struct RandomEventSeaLevelDispatcher : IHistoricMomentDispatcher {
    bool Initialize();
    void OnSignal(Simulation::History::Id event) const;

public:
    // XP2 declaration 0x29ed870
    void Destruct();
    // XP2 declaration 0x29f2bf0
    static void Construct();
};

struct CityPowerGeneratedFromResource : IHistoricMomentDispatcher {
    bool Initialize();
    void OnSignal(const GameCore::City::Instance*, Simulation::History::Id resource) const;

public:
    // XP2 declaration 0x29ed630
    void Destruct();
    // XP2 declaration 0x29f0450
    static void Construct();
};

struct TradingPostChangedDispatcher : IHistoricMomentDispatcher {
    bool Initialize();
    void OnSignal(const GameCore::City::Instance&, Simulation::History::Id player, bool constructed) const;

public:
    // XP2 declaration 0x29ed910
    void Destruct();
    // XP2 declaration 0x29f39f0
    static void Construct();
};

struct RouteChangedDispatched : IHistoricMomentDispatcher {
    Simulation::History::Id railroad = -1;
    bool Initialize();
    void OnSignal(Simulation::PlotCoord location, Simulation::History::Id route, Simulation::History::Id player) const;

public:
    // XP2 declaration 0x29ed8d0
    void Destruct();
    // XP2 declaration 0x29f3520
    static void Construct();
};

} // namespace GameCore::Game::History
