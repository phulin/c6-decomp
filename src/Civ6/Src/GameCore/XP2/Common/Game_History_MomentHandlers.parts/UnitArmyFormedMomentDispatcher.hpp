#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"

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
