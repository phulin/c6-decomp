#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29ee420 0x29ed4d0
class HeroCreated : public IHistoricMomentDispatcher {
public:
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    bool Initialize() override;
    virtual void OnSignal(GameCore::Unit::Instance*, Simulation::History::Id hero) const;
};

} // namespace GameCore::Game::History
