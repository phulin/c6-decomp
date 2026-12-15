#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Game/History/Manager.hpp"

namespace Simulation { struct WorkerCityID; }

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29f0c90 0x29ed690
struct CoastalFloodMitigated : IHistoricMomentDispatcher {
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    bool Initialize() override;
    virtual void OnSignal(Simulation::WorkerCityID, Simulation::History::Id lowland) const;
};

// Linux XP2 RVA 0x29f31c0 0x29ed8b0
struct RiverFloodMitigated : IHistoricMomentDispatcher {
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    bool Initialize() override;
    virtual void OnSignal(Simulation::History::Id player, Simulation::History::Id river, Simulation::History::Id event) const;
};

// Linux XP2 RVA 0x29f2bf0 0x29ed870
struct RandomEventSeaLevelDispatcher : IHistoricMomentDispatcher {
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    bool Initialize() override;
    virtual void OnSignal(Simulation::History::Id event) const;
};

// Linux XP2 RVA 0x29f0450 0x29ed630
struct CityPowerGeneratedFromResource : IHistoricMomentDispatcher {
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    bool Initialize() override;
    virtual void OnSignal(const GameCore::City::Instance*, Simulation::History::Id resource) const;
};

// Linux XP2 RVA 0x29f39f0 0x29ed910
struct TradingPostChangedDispatcher : IHistoricMomentDispatcher {
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    bool Initialize() override;
    virtual void OnSignal(const GameCore::City::Instance&, Simulation::History::Id player, bool constructed) const;
};

// Linux XP2 RVA 0x29f3520 0x29ed8d0
struct RouteChangedDispatched : IHistoricMomentDispatcher {
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    Simulation::History::Id railroad = -1;
    bool Initialize() override;
    void OnSignal(Simulation::PlotCoord location, Simulation::History::Id route, Simulation::History::Id player) const;
};

} // namespace GameCore::Game::History
