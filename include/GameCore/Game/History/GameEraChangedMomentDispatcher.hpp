#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29f1b40 0x29ed750
class GameEraChangedMomentDispatcher : public IHistoricMomentDispatcher {
public:
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    bool Initialize() override;
    virtual void OnSignal(Simulation::History::Id old, Simulation::History::Id era) const;
};

} // namespace GameCore::Game::History
