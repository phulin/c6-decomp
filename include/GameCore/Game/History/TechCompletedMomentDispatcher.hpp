#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29f3780 0x29ed8f0
class TechCompletedMomentDispatcher : public IHistoricMomentDispatcher {
public:
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    bool Initialize() override;
    virtual void OnSignal(Simulation::History::Id owner, Simulation::History::Id tech) const;
};

} // namespace GameCore::Game::History
