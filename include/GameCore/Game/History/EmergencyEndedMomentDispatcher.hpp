#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29f18d0 0x29ed730
class EmergencyEndedMomentDispatcher : public IHistoricMomentDispatcher {
public:
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    bool Initialize() override;
    virtual void OnSignal(Simulation::History::Id target, Simulation::History::Id type, Simulation::History::Id start) const;
};

} // namespace GameCore::Game::History
