#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Game/History/Manager.hpp"

namespace GameCore { struct ImprovementInitializationParameters; }

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29eeb70 0x29ed550
struct ResourceMonopolyGained : IHistoricMomentDispatcher {
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    bool Initialize() override;
    virtual void OnSignal(Simulation::History::Id player, Simulation::History::Id resource) const;
};

// Linux XP2 RVA 0x29f27b0 0x29ed830
struct NationalParkCreatedDispatcher : IHistoricMomentDispatcher {
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    bool Initialize() override;
    virtual void OnSignal(Simulation::History::Id player, Simulation::PlotCoord) const;
};

// Linux XP2 RVA 0x29f2a80 0x29ed850
struct ProjectCompletedMomentDispatcher : IHistoricMomentDispatcher {
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    std::array<Simulation::History::Id, 6> projects{};
    bool Initialize() override;
    void OnProjectCompleted(const GameCore::City::Instance*, Simulation::History::Id project) const;
};

// Linux XP2 RVA 0x29f1780 0x29ed710
struct DistrictConstructedMomentDispatcher : IHistoricMomentDispatcher {
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    std::array<Simulation::History::Id, 8> districts{};
    bool Initialize() override;
    void OnDistrictConstructed(const Simulation::DistrictWork*, bool constructed) const;
};

// Linux XP2 RVA 0x29f23e0 0x29ed7f0
struct ImprovementConstructedMomentDispatcher : IHistoricMomentDispatcher {
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    std::array<Simulation::History::Id, 8> improvements{};
    bool Initialize() override;
    void OnImprovementConstructed(const GameCore::Map::IInstance::Plot*, const GameCore::ImprovementInitializationParameters&) const;
};

} // namespace GameCore::Game::History
