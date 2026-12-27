#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"

namespace GameCore::Game::History {

class UnitArmyFormedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed950
    virtual ~UnitArmyFormedMomentDispatcher();
    // XP2 declaration 0x29e7740
    virtual bool Initialize();
    // XP2 declaration 0x29e77b0
    virtual void OnSignal(const GameCore::Unit::Instance * unit);
};

} // namespace GameCore::Game::History
