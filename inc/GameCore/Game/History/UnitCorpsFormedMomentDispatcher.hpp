#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"

namespace GameCore::Game::History {

class UnitCorpsFormedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed970
    virtual ~UnitCorpsFormedMomentDispatcher();
    // XP2 declaration 0x29e78d0
    virtual bool Initialize();
    // XP2 declaration 0x29e7940
    virtual void OnSignal(const GameCore::Unit::Instance * unit);
};

} // namespace GameCore::Game::History
