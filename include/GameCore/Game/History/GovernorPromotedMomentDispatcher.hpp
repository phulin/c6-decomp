#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Governor { struct Instance; }

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29f1f00 0x29ed7b0
class GovernorPromotedMomentDispatcher : public IHistoricMomentDispatcher {
public:
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    bool Initialize() override;
    virtual void OnSignal(const GameCore::Governor::Instance*, Simulation::History::Id promotion) const;
};

} // namespace GameCore::Game::History
