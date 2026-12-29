#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Governor { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::History {

class GovernorPromotedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed7b0
    virtual ~GovernorPromotedMomentDispatcher() = default;
    // XP2 declaration 0x29e6100
    virtual bool Initialize();
    // XP2 declaration 0x29e6170
    virtual void OnSignal(const GameCore::Governor::Instance * guvna, GameCore::GovernorPromotionTypes ePromotion);
};

} // namespace GameCore::Game::History
