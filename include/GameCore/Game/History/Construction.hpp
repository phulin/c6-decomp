#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Game/History/Manager.hpp"

namespace GameCore { struct ImprovementInitializationParameters; }

namespace GameCore::Game::History {

struct ResourceMonopolyGained : IHistoricMomentDispatcher {
    bool Initialize();
    void OnSignal(Simulation::History::Id player, Simulation::History::Id resource) const;

public:
    // XP2 declaration 0x29ed550
    void Destruct();
    // XP2 declaration 0x29eeb70
    static void Construct();
};

struct NationalParkCreatedDispatcher : IHistoricMomentDispatcher {
    bool Initialize();
    void OnSignal(Simulation::History::Id player, Simulation::PlotCoord) const;

public:
    // XP2 declaration 0x29ed830
    void Destruct();
    // XP2 declaration 0x29f27b0
    static void Construct();
};

struct ProjectCompletedMomentDispatcher : IHistoricMomentDispatcher {
    std::array<Simulation::History::Id, 6> projects{};
    bool Initialize();
    void OnProjectCompleted(const GameCore::City::Instance*, Simulation::History::Id project) const;

public:
    // XP2 declaration 0x29ed850
    void Destruct();
    // XP2 declaration 0x29f2a80
    static void Construct();
};

struct DistrictConstructedMomentDispatcher : IHistoricMomentDispatcher {
    std::array<Simulation::History::Id, 8> districts{};
    bool Initialize();
    void OnDistrictConstructed(const Simulation::DistrictWork*, bool constructed) const;

public:
    // XP2 declaration 0x29ed710
    void Destruct();
    // XP2 declaration 0x29f1780
    static void Construct();
};

struct ImprovementConstructedMomentDispatcher : IHistoricMomentDispatcher {
    std::array<Simulation::History::Id, 8> improvements{};
    bool Initialize();
    void OnImprovementConstructed(const GameCore::Map::IInstance::Plot*, const GameCore::ImprovementInitializationParameters&) const;

public:
    // XP2 declaration 0x29ed7f0
    void Destruct();
    // XP2 declaration 0x29f23e0
    static void Construct();
};

} // namespace GameCore::Game::History
