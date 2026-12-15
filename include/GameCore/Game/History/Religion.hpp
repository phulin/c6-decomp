#pragma once

#include "GameCore/Game/History/CityChangesReligionMomentDispatcher.hpp"
#include "GameCore/Game/History/GovernorAppointedMomentDispatcher.hpp"
#include "GameCore/Game/History/GovernorPromotedMomentDispatcher.hpp"
#include "GameCore/Game/History/InquisitionLaunchedMomentDispatcher.hpp"
#include "GameCore/Game/History/ReligionFoundedMomentDispatcher.hpp"
#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Governor { struct Instance; }
namespace GameCore::City { struct Religion; }

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29ef420 0x29ed590
struct BeliefAddedToReligionMomentDispatcher : IHistoricMomentDispatcher {
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    bool Initialize() override;
    virtual void OnSignal(Simulation::History::Id player, Simulation::History::Id religion, Simulation::History::Id belief) const;
};

} // namespace GameCore::Game::History
