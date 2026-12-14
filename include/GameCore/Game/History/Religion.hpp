#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Governor { struct Instance; }
namespace GameCore::City { struct Religion; }

namespace GameCore::Game::History {

struct BeliefAddedToReligionMomentDispatcher : IHistoricMomentDispatcher {
    bool InitializeBeliefAdded();
    void OnBeliefAdded(Simulation::History::Id player, Simulation::History::Id religion, Simulation::History::Id belief) const;
    bool InitializeInquisitionLaunched();
    void OnInquisitionLaunched(Simulation::History::Id player, Simulation::History::Id religion) const;
    bool InitializeReligionFounded();
    void OnReligionFounded(Simulation::History::Id player, Simulation::History::Id religion) const;
    bool InitializeCityChangesReligion();
    void OnCityChangesReligion(const GameCore::City::Religion*, Simulation::History::Id previous, Simulation::History::Id current) const;
    bool InitializeGovernorAppointed();
    void OnGovernorAppointed(const GameCore::Governor::Instance*) const;
    bool InitializeGovernorPromoted();
    void OnGovernorPromoted(const GameCore::Governor::Instance*, Simulation::History::Id promotion) const;

public:
    // XP2 declaration 0x29ed590
    void Destruct();
    // XP2 declaration 0x29ef420
    static void Construct();
};

} // namespace GameCore::Game::History
