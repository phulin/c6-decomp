#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29f01e0 0x29ed610
struct CityPopulationChangedMomentDispatcher : IHistoricMomentDispatcher {
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    bool Initialize() override;
    virtual void OnSignal(const GameCore::City::Instance*, Simulation::History::Id delta) const;
};

// Linux XP2 RVA 0x29f07b0 0x29ed650
struct CityTransferredMomentDispatcher : IHistoricMomentDispatcher {
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    bool Initialize() override;
    virtual void OnSignal(const GameCore::City::Instance*, Simulation::History::Id recipient, Simulation::History::Hash transfer) const;
};

// Linux XP2 RVA 0x29f1510 0x29ed6f0
struct DisloyalCityKeptMomentDispatcher : IHistoricMomentDispatcher {
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    bool Initialize() override;
    virtual void OnSignal(Simulation::History::Id player, const GameCore::City::Instance*) const;
};

// Linux XP2 RVA 0x29ef810 0x29ed5d0
struct CityBuiltMomentDispatcher : IHistoricMomentDispatcher {
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    bool Initialize() override;
    void VisitWonder(const GameCore::Map::IInstance::Plot*, Simulation::History::Id& feature) const;
    void VisitCity(const GameCore::Map::IInstance::Plot*, Simulation::History::Id owner, GameCore::Player::ComponentID& nearby) const;
    void VisitRiver(const GameCore::Map::IInstance::Plot*, Simulation::History::Id& river) const;
    void VisitVolcano(const GameCore::Map::IInstance::Plot*, Simulation::History::Id& volcano) const;
    virtual void OnSignal(const GameCore::City::Instance*, bool transfer) const;
};

} // namespace GameCore::Game::History
