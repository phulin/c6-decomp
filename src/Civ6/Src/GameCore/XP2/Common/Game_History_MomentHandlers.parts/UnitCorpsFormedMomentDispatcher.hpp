#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"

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
