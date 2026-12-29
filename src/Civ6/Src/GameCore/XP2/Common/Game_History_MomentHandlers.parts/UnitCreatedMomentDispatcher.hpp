#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"

namespace GameCore::Game::History {

class UnitCreatedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed990
    virtual ~UnitCreatedMomentDispatcher();
    // XP2 declaration 0x29e7a60
    virtual bool Initialize();
    // XP2 declaration 0x29e7ad0
    virtual void OnSignal(const GameCore::Unit::Instance * pkUnit, const GameCore::City::Instance * pkCity);
};

} // namespace GameCore::Game::History
