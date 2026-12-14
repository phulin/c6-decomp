#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Game::History {

struct CityPopulationChangedMomentDispatcher : IHistoricMomentDispatcher {
    bool Initialize();
    void OnSignal(const GameCore::City::Instance*, Simulation::History::Id delta) const;

public:
    // XP2 declaration 0x29ed610
    void Destruct();
    // XP2 declaration 0x29f01e0
    static void Construct();
};

struct CityTransferredMomentDispatcher : IHistoricMomentDispatcher {
    bool Initialize();
    void OnSignal(const GameCore::City::Instance*, Simulation::History::Id recipient, Simulation::History::Hash transfer) const;

public:
    // XP2 declaration 0x29ed650
    void Destruct();
    // XP2 declaration 0x29f07b0
    static void Construct();
};

struct DisloyalCityKeptMomentDispatcher : IHistoricMomentDispatcher {
    bool Initialize();
    void OnSignal(Simulation::History::Id player, const GameCore::City::Instance*) const;

public:
    // XP2 declaration 0x29ed6f0
    void Destruct();
    // XP2 declaration 0x29f1510
    static void Construct();
};

struct CityBuiltMomentDispatcher : IHistoricMomentDispatcher {
    bool Initialize();
    void VisitWonder(const GameCore::Map::IInstance::Plot*, Simulation::History::Id& feature) const;
    void VisitCity(const GameCore::Map::IInstance::Plot*, Simulation::History::Id owner, GameCore::Player::ComponentID& nearby) const;
    void VisitRiver(const GameCore::Map::IInstance::Plot*, Simulation::History::Id& river) const;
    void VisitVolcano(const GameCore::Map::IInstance::Plot*, Simulation::History::Id& volcano) const;
    void OnSignal(const GameCore::City::Instance*, bool transfer) const;

public:
    // XP2 declaration 0x29ed5d0
    void Destruct();
    // XP2 declaration 0x29ef810
    static void Construct();
};

} // namespace GameCore::Game::History
