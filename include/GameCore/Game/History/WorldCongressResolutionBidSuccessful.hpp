#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29f4d30 0x29ed9d0
class WorldCongressResolutionBidSuccessful : public IHistoricMomentDispatcher {
public:
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    bool Initialize() override;
    virtual void OnSignal(GameCore::Congress::Manager&, const GameCore::Congress::Resolution&, Simulation::History::Id owner) const;
};

} // namespace GameCore::Game::History
